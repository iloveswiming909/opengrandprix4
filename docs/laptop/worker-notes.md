# Laptop worker notes (R5)

Read this after `prompts/worker.md`. It adds R5 idioms that laptop workers verified, and two
house rules. `prompts/worker.md` is the desktop's and stays the protocol. Where this file adds
to it, follow both.

## House rules

- **Never overwrite a scratch file.** Before every Write, list `build/scratch/<addr>/` (`ls`) and
  use the next number above the highest existing one (twin and earlier-worker files count). If `build/scratch/<addr>/` already has `v1.cpp`, `v2.cpp`,
  ... (from the twin script or an earlier worker), write the next free number. Earlier attempts
  are evidence for later tiers.
- **A deferral needs a real reason.** If you defer one of the requeued old deferrals (they had
  no recorded reason), say exactly what blocks it and what is needed (`--needs`).

## Specs

- **No `f32` value sets yet.** The spec parser rejects value sets on `f32` fields (and a negative
  hex literal in an `i32` set). Use an `i32` fill whose values are the float's bit patterns
  (`0`, `1065353216` = 1.0f, `-1082130432` = -1.0f, `1073741824` = 2.0f), and say so in a comment
  next to `GP4_IMPL`. If a slip like this cost you an attempt, mention it in your final JSON
  `notes`.
- **sprintf callers.** Functions that call the sprintf at `0x005db088` as `(buf, fmt, arg)` take
  the output buffer as a stack argument: give it `ptr[0x100]:bytes`, not `i32`, or every case
  faults.
- **Constructors and other `return this` methods** return `this` in `eax`: declare `-> u32` and
  `return self` (`-> ptr` is not a valid return type).
- **Null-guarded tail jumps** (`mov ecx,[g]; test ecx,ecx; je ret; jmp X`) that reach `ret`
  without writing `eax` leave the caller's `eax`: write them as a `regs` routine with `eax` as an
  input, and set the flags of `test ecx,ecx` with `gp4::flags::logic32` / `merge`. A cdecl
  `-> i32` version fails with "hidden input eax".
- **Virtual calls in tests:** put already-accepted stubs into the vtable slot through the spec
  (`ptr[..]:{off:u32{=addr}}`): `0x005a82a0` (`ret 8`), `0x0046b3c0` (`ret 4`), `0x005cb680`
  (no arguments), `0x005a8350` (`ret 0xc`). Never point a slot at an unrelated routine that reads its arguments.
- **x87 float compares** (`0x005cb3a0`..`0x005cb420`: `fld [this+0x20]; fcomp [esp+4]; fnstsw`):
  `gp4::x87::fcom(gp4::x87::ext_f32(a), gp4::x87::ext_f32(b))`, then test the status bits as the
  original does.

- **Flags after a virtual call to a stub:** a call through `0x0046b3c0` (`ret 4`) leaves AF/PF
  that depend on the stack address, so a `regs` spec that declares flags fails. A
  `thiscall -> void` version passes.
- **List walks calling a regs routine** (`0x005c5410`): `ecx` is `self` until the first call, then
  the callee's `ecx`. Leave `ecx` untouched on the empty-list path.
- **Index tables:** the callee of `0x005b6520` reads the table at `0x00b3d52c`: gfields
  `nptr[0x40]:{0x30:i32{=0xb,0,1}}` passed.

- **Skipping a Win32/Bink import in the emulator:** `emu=skip:win32` takes the decorated
  import name, e.g. `_BinkGoto@12`.
- **Jumps through vtable slot +8** (`0x005d27a0`: `mov eax,[ecx]; jmp [eax+8]`): give each
  record's vptr a table whose slot +8 is the stub `0x005cb680`.

- **Offset-0 pointer fields:** in a `ptr[N]:{...}` fill, write a pointer field at offset 0 as
  `{0*4/4:nptr[..]...}`. The plain `{0:ptr[..]}` form never produced a non-null pointer.
- **Vtable stub arity must match** the slot's `ret n` (e.g. `0x005a82a0` for `ret 8`, not
  `0x00448f80`, which is `ret 0x14`).
- **Wrappers over todo callees:** give the callee's short path in the layout, so only the
  wrapper's blocks need coverage (`{0x11c:ptr[..]:{0x1c:u32{=0}}}` for 0x005d8d90/0x005d8d60).
- **regs routine calling a stdcall target** while keeping eax/edx: `gp4::call_regs_stdcall`
  (0x005c09f0).
- **CRT fread wrappers (0x005dc5a9):** they need a FILE-like record per handle, e.g.
  `gfields={0x00b476f8*8/4:ptr[0x60]:{0:ptr[0x40]:bytes, 4:i32{=0,2,8}, 8:ptr[0x40]:bytes,
  0xc:u32{=0x1,0x9}, 0x10:i32{=0,1,2}, 0x18:i32{=0x1000}, 0x20:nptr[0x20]:bytes}};
  emu=skip:win32 EnterCriticalSection+LeaveCriticalSection`.
- **D3D device global:** `globals=layout=d3ddev_00b2e808; comfail=off` lets 0x005cd4d0 run.

- **`call_regs_stdcall` argument order:** `args[0]` is the value pushed last, i.e. the FIRST
  stack argument (0x005b4af0 v2 had it reversed).
- **Callee that may leave `eax` untouched** (0x005cd180): call it with `gp4::call_regs_stdcall`
  and return `c.eax`. `thiscall_<..., int32_t>` returned the adapter's address there.
- **cdecl 2-argument wrappers around a stdcall callee whose callers read eax:**
  `regs(eax:u32, arg0:i32, arg1:i32) -> (eax, ecx, edx, cf, pf, af, zf, sf, of); pop=0`. One file
  served 0x005b4af0/4b10/4b30/4b50/4b70 with only the callee address and node type changed.
- **Tail jump whose only caller ignores eax/flags** (0x005c3e90 into 0x5cd4d0): a plain
  `thiscall -> i32` with a `__fastcall` function pointer for the vtable slot passes where the
  regs version fails on flags.

- **Scalar deleting destructors over todo bodies** (0x005a83c0-style): stub-vtable specs pass;
  object pointer `nptr[0x10]:{0:ptr[0x40]:{0:u32{=0x0046b3c0}}}`, count u16 at +0x36 and pointer
  array at +0x18.
- **Callee that may reach a large body:** restrict the table object's state in gfields so only
  the callee's short path runs (0x005b4e90: state `{=0,1,2}` instead of `0xb`).
- **`al` loaded from a stack argument plus a thiscall tail** (0x005ceeb0, 0x005c9c70): regs
  routines with `eax` and `ecx` as inputs.

## Calls

- Tail jumps to accepted starts are `gp4::thiscall_<addr, R>(...)` (or `call_regs` when the
  target is a regs routine). Excluded adjustor thunks (`add ecx,n; jmp`) are still called by
  address, through `gp4::call_regs`.
- **Never inline the body a tail jump reaches**, even a short one. If the target is not a
  registered start (`work show` lists no function there), defer with `--needs "register start
  0x..."`; the lead registers it and requeues you (0x005d4400 was re-done for this).
- Known blocker, don't spend attempts on it: a function whose body falls straight through into
  an excluded start (its last instruction is not `ret`/`jmp`). Defer with "extent truncated" and
  move on (the desktop owns the fix).

## Tooling

- The guard hook refuses Bash commands whose heredocs contain text like `[0x..` or `src/`. Write
  scratch files with the Write tool instead.
