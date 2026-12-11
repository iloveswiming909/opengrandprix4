# Module: regs routines, the asm track and flags

Added when the function is asm-track, asm-like, takes registers other than `this`, reads the
caller's flags or x87 stack, or returns flags.

**asm track (hand-written assembly, Crammond's core).** Inputs come in registers, flags or on
the x87 stack. Write `void __cdecl Name(gp4::Regs* r)`: read the inputs into named locals at the
top (`const double* body = (const double*)r->edx;`), compute, write outputs at the end. Express
the computation; never transliterate register shuffling. Spec:
`regs(edx:ptr[0x60]:f64, st0:f64) -> (eax, st0, cf)`. Outputs are what the CALLERS consume (read
the packet's "call sites" section).

- **The oracle compares what callers read** (caller liveness, C6): the packet's "callers read after
  the call" line. For a `regs` routine it compares those register bits and flags only (all seven
  GPRs and six flags when some caller is unknown); for a compiled convention it adds those scratch
  registers and flags to the return value and ebx/esi/edi/ebp, after the hook puts back the
  scratch registers the original provably keeps. The adapter still writes every GPR and flag from
  `Regs`: keep the values the original preserves. Preserve unrelated `r->eflags` bits; compute
  changed flags with the original operand width. Flag inputs: `cf:u32[0..1]`.
- **Many c-track items in R1 are hand-written routines.** If the original reads registers other
  than its stack arguments, leaves esi/edi/ebx/ebp changed, or its callers consume flags or edx,
  write it as `regs` even when the suggestion says `cdecl() -> i32`.
- A routine writing only `ax`/`dx`/`bl` needs the full register declared as an input
  (`eax:u32`), else "hidden input". `popal` does not restore flags. `clc`/`stc` epilogues keep the
  other flags of the last `cmp`/`test` and REPLACE CF: `flags = (writer_flags & ~1u) | carry`.
- A 64-bit `edx:eax` result is `regs(...) -> (eax, edx)`.
- **Regs routines with stack arguments** (`ret N` AND caller-visible register bits: an al-only
  result whose callers read eax, an 80-bit st0 result): name them `arg0`, `arg1`, ... (dwords at
  [esp+4], [esp+8]; int, ptr or f32) and declare `pop=<bytes>`:
  `regs(eax:u32, arg0:i32, arg1:ptr[0x20]) -> (eax); pop=8`, written
  `void __cdecl Name(gp4::Regs* r, int32_t arg0, void* arg1)` (the adapter does the `ret N`).
- Calls: another asm routine `gp4::call_regs(0x..., regs)`. A stdcall routine called with live
  registers whose leftover registers/flags matter: `gp4::call_regs_stdcall(0x..., regs, args)`
  with `const uint32_t args[N]`; `args[0]` is the value pushed LAST (the first stack argument);
  the callee pops them. A cdecl callee (plain `ret`, the caller does `add esp, 4*N`):
  `gp4::call_regs_cdecl(0x..., regs, args)`, N = 1..6 (e.g. the allocator 0x00446a40 and
  0x00446a60, whose leftover edx callers read). A callee that may leave eax untouched: preset
  `c.eax`, return `c.eax`.
- **SEH prologue** (`mov eax, fs:[0]` ... `mov ecx, [esp+N]; mov fs:[0], ecx`): when callers read
  that eax/ecx, `const uint32_t seh = gp4::seh_head();` at entry and return it / set `r->ecx = seh`
  (regs + `pop=N` for ecx). Never `__readfsdword` or asm in the candidate.
- Two `call_regs` to literal addresses in if/else can be folded into one call (shape gate:
  missing callee): put each in a `static __declspec(noinline)` helper.
- **Flags that depend on the stack address.** A wrapper whose callee chain ends in compiled C
  (`add esp,N`) leaves AF/PF derived from esp. When no caller reads them the oracle no longer
  compares them (the "callers read" line omits them); when one does, the routine needs them.
- Null-guarded tail jumps (`mov ecx,[g]; test ecx,ecx; je ret; jmp X`) that reach `ret` without
  writing eax leave the caller's eax: a regs routine with eax as input, flags of `test ecx,ecx`
  via `gp4::flags::logic32` / `merge`. Is eax really an input? Check the `lea`/`mov` before the
  callee.
- List walks calling a regs routine: ecx is `self` until the first call, then the callee's ecx;
  leave ecx untouched on the empty-list path.

## Flag helpers and oracle facts (verified)

- `#include <gp4/flags.h>`: `gp4::flags::sub32/16/8` (cmp/sub), `add32/16/8`, `neg32/16`,
  `logic32/16/8` (and/or/xor/test: CF=OF=AF=0), `inc32/dec32(a, in_flags)` (keep CF),
  `merge(eflags, arith)`. Prefer them to hand-written parity code.
- Flags from a loop's last writer: e.g. `dec edi` after `add esi,4`: compute `add32`, then
  `dec32`, keeping CF.
- SHL/SHR/SHRD/SHLD by n > 1: CF = last bit out, AF = 0, OF = bit31(value shifted by n-1 XOR
  result); SAR gives OF = 0; logic ops and TEST give CF = OF = AF = 0. SHRD32 by 12 (Unicorn
  2.1.4): CF = `(low>>11)&1`, AF = 0, OF = `bit31(previous ^ result)` (pinned oracle model).
- IDIV/DIV leave the flags of the preceding instruction. 64/32 division: `gp4::idiv64(int64 n,
  int32 d, int32* rem)` / `gp4::div64(uint64, uint32, uint32*)` (single IDIV/DIV; int64 `/` does
  not link).
- Shared case bodies of R3 state machines: write as regs; each tail jump is
  `gp4::call_regs(<target>, *r); return;`.
- **Passing the incoming edx through** (d01, verified): a thiscall to an empty/regs callee written with a
  literal `nullptr` for the edx slot compiles `xor edx,edx`, which changes edx and the flags the
  original leaves. Declare the reconstruction `__fastcall` with an edx parameter
  (`R __fastcall Name(Self* self, void* edx, ...)`) and pass that `edx` on to the callee unchanged.
