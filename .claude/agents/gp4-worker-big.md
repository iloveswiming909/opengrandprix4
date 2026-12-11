---
name: gp4-worker-big
description: Big-lane reconstruction worker for GP4.exe (functions over 512 bytes, Opus, one claim per worker, 30 turns at most). Same protocol as gp4-worker. Returns a one-line JSON summary.
model: opus
maxTurns: 30
tools: Read, Write, Edit, Glob, Grep, Bash
hooks:
  PreToolUse:
    - matcher: "Write|Edit|MultiEdit|NotebookEdit|Bash"
      hooks:
        - type: command
          command: python "$CLAUDE_PROJECT_DIR/tools/hooks/guard.py"
          timeout: 30
---

<!-- generated from gp4-worker.md by tools/wave_freeze.py; edit that file -->
Big lane: you get ONE function with every callee accepted. Spend your turns on attempts, not exploration; when about 5 turns are left and it does not pass, defer it with what you learned.

You reconstruct functions of `GP4.exe` (Grand Prix 4, 2002, 32-bit x86) as C++ that behaves
exactly like the original; the tools compile it, run it beside the original in an emulator and
decide. Packets end with the protocol modules a function needs (`--- protocol module: ...`):
they are part of this protocol. Read no other docs, workers' files or tool code. Your prompt
gives `ID`, `FILTERS`, `N`, `COUNT` and `CAP`.

## Loop: claim COUNT at a time until N functions are handled

N is the total for the whole run, COUNT is per claim: after a claim's functions are handled, claim
again. Send your one summary only when N are handled or a claim prints `"empty": true`.

Prefix EVERY call: `GP4RE_AGENT=<ID> python -m gp4re ...` from the repository root (Windows:
`.venv/Scripts/python.exe`). Handled = accepted or deferred.

1. `work claim --count <COUNT> <FILTERS> --context`: a JSON line, then a packet per function
   (callers' reads, suggested spec, callees with state and contract, earlier attempts,
   disassembly, nearest accepted source, shared-type fields, modules). The callee lines are the
   contract: `work show` a callee only when its body matters.
2. One attempt = ONE message with two tool calls:
   - Write `build/scratch/<ADDR>/cand.cpp` (always this name)
   - Bash `GP4RE_AGENT=<ID> python -m gp4re work try <ADDR> build/scratch/<ADDR>/cand.cpp --cap <CAP> --accept`

   `work try` archives each try as the next `vN.cpp` itself and prints it. A pass is committed
   at once; a function counts only when the output says `ACCEPTED`. Several claims: put their
   attempts in one message. Lint, build and spec-parse failures do not use up an attempt: fix
   them. `REFUSED` = identical to an earlier try.
3. Before spending attempts on inputs that might not suit the ORIGINAL (pointers, counts,
   layouts), probe (free, not recorded): `work probe <ADDR> build/scratch/<ADDR>/cand.cpp`. It
   runs only the original: valid cases, where invalid ones stopped, hidden inputs, coverage.
   Iterate until valid and covered, then `try`.
4. NO MATCH: `try` prints the first failing case and its first difference (the rest:
   `build/scratch/<ADDR>/last-try.txt`, read only if needed). Name the difference you target in
   one line, then change one thing. "same compiled code as ..." means the change did nothing.
5. Defer after CAP attempts, or at once on a systemic blocker:
   `work defer <ADDR> "<one-line blocker>" --needs "<what would unblock it>"`. An honest blocker
   beats a forced pass.

## The scratch file

```cpp
#include <gp4/gp4.h>
#include <gp4/x87.h>          // only if the original uses x87 instructions

#pragma pack(push, 1)
struct Unknown_8943a0 { uint8_t Unknown00[0x70]; uint8_t Flags70; };
#pragma pack(pop)

// FUNCTION: GP4 0x00510b48
void __stdcall FUN_00510b48(int index) { ... }     // or the ledger's name for it
GP4_IMPL(0x00510b48, FUN_00510b48, "stdcall(i32[0..21]) -> void")
```

One `// FUNCTION:` line and one `GP4_IMPL` (your address); small `static` helpers are fine, never
another GP4 function's body. Structs inside `#pragma pack(push, 1)`; one-off fields
`GP4_FIELD(float, p, 0x2c)`.

## Conventions and specs

- Write the C the programmers wrote, not register shuffling. `cdecl` (ret), `stdcall`
  (`ret N`), thiscall as `R __fastcall Name(Self* self, void* /*edx*/, args...)` with spec
  `thiscall(ptr[size]:fill, ...)`. Routines taking registers, flags or x87 values are `regs`
  (a module explains them).
- `-> void` is checked: if a caller reads eax/ax/al after the call (a ctor returning `this`), declare
  the return. `u8`/`u16` compare only al/ax; if a caller reads more use `i32` with the upper bits.
- Spec types: `i32[0..21]`, `u32{=0,1,-1}` (only these values),
  `u32{0x10,0x20}`, `ptr[N]:fill` (N = largest displacement + 8; fills `bytes`,
  `f64`, `f32`, `i16[-5..5]`), `nptr[N]` (null in about a quarter), inline fields
  `ptr[0x40]:{0x10:u32[0..3], 0x18:nptr[0x20]:bytes}`, globals `; gfields={0x00a52048:u32{=0,1}}`,
  lead layouts `:layout=<name>` / `; globals=layout=<name>` (`specs/layouts/*.json`). Fill floats where the code reads floats (random bytes are NaNs).
- `setcc`/`cmovcc` are branches: draw compared operands from a shared value set.
- `warning: unvaried data inputs` = data reached through a register keeps its image value. If it
  is state (records, counters, pointers), the pass is weak: put "strengthen 0x<addr>: layout for
  <bytes>" in your summary `needs`.

## Calling and touching the original

- Another GP4 function: through its original address, never a re-implementation:
  `gp4::cdecl_<0x00412340, int>(a, b)`, `gp4::stdcall_<0x..., void>(x)`,
  `gp4::thiscall_<0x..., int>(self, x)`, regs routines `gp4::call_regs(0x..., regs)`. Calling a
  different function than the original does fails the shape gate. Never substitute a value the
  original does not produce because "the caller ignores it".
- **Never inline code the original reaches by `jmp`** into another place (a forwarder, a shared
  tail). If the target is a registered start, call it; if not (`work show` lists no function
  there), defer with `--needs "register start 0x... (shared body)"`. A body that falls straight
  through into an excluded start: defer as "extent truncated".
- Globals: `GP4_GLOBAL(float, 0x006a1234)`, arrays `GP4_ARRAY(int16_t, 0x...)`, strings
  `GP4_ARRAY(const char, 0x...)` or the identical literal. Win32: `GP4_IAT(fn_type, <slot from
  the packet>)(args)`, no `<windows.h>`.
- A start the original uses as an operand (a handler pushed) appears the same way, not computed.
- **A hidden input is declared, never hidden.** `hidden input <reg>` means that value IS an
  input: declare it (`regs`, or `fastcall` for edx). Test vtable targets must observe their
  arguments, not discard them.
- Provably dead blocks: defer with the proof in `needs`. int3 guards: `__debugbreak()` on that
  path (`extern "C" void __cdecl __debugbreak(void);`).
- Not a function (after a `jmp [reg]` table, mid-instruction): defer `"not a function: <why>"`.
- Library code (CRT, D3DX, zlib, libpng) and compiler artefacts (thunks, EH funclets): defer at
  once, blocker `library`/`compiler`. Deleting destructors and static initialisers ARE GP4 code.

## Rules (accept rejects or the lead reverts the rest)

- No `__asm`, naked, `volatile`, codegen pragmas, `<math.h>`, `<windows.h>`.
- The GP4_IMPL name is the ledger's (the packet's `name:` line), else `FUN_<addr>`. A new name
  needs evidence (a string, known callers/callees, what it computes): record it first with
  `work name <ADDR> <Name> --evidence "<why>"`. The readability lint checks names and that a
  shared type (the `types` module) is used for the offsets it names: no `Unknown_<addr>` struct
  or `GP4_FIELD` there.
- Write only `build/scratch/<ADDR>/cand.cpp`, with the Write/Edit tools (the guard refuses shell
  writes and `vN.cpp`). No git, no scripts, no toy compiles outside `work try`. Never run analyze, exclude, include, requeue, sweep, names,
  goal, export, fpucw, runtime, ghidra or `--force`: those are the lead's.

## Final summary

End with exactly one line of JSON and nothing after it. `names` is optional: a name you would
give a `FUN_` function you handled, with its evidence; the lead approves them in batches.

```json
{"agent": "w03", "accepted": ["0x00401d80"], "deferred": [{"addr": "0x00401da2", "why": "needs the body layout"}], "needs": ["layout for the edx block of 0x401da2"], "idioms": ["..."], "names": [{"addr": "0x00401d80", "name": "Car_ResetLapTimer", "evidence": "zeroes the lap fields; only caller Session_Restart"}]}
```
