# Lane A session 2 (A2): item 31 - tail-call lint hint for arg-slot delegations

Worktree `ogp4-devin2`, branch `devin/lanea2-tailcall-hint-01` from `origin/main`.

## Item 31

`docs/ITEMS.tsv` item 31 / p8 s5, s6: "0x00446240: retry with a regs-adapter entry forwarding to
the noinline body of `build/scratch/00446240/v10.cpp`, or a lint/try hint that flags
`return Helper(...)` tail calls in arg-slot cases". This session implements the lint/try hint
half (the retry half is a worker/lead retry with the live ledger, not lane-A2 engineering).

## Evidence behind the hint

`docs/SESSION-2026-12-20-desktop-p8.md` section 5: 0x00446240's verify fails only on caller-owned
stack at entry esp+4 (the arg0 slot) - the original keeps 0x20000000, the candidate writes a float.
v10.cpp moves the body into a noinline helper, but `FUN_00446240` is still
`return Body_00446240(out, a, b);`, which MSVC can compile to a tail-call `jmp`; the body then runs
in the entry frame and its 0xcc bytes of locals/spills can reuse the original caller-owned incoming
arg slots (include/gp4/gp4.h documents the same hazard for the GP4_REGS_ARG macros).

## What landed

`gp4re/verify.py`:

- `tail_call_hints(addr, txt)`: flags the GP4_IMPL entry when its whole body is one
  `return Helper(...)` that forwards exactly its own parameter names (any order/subset - the
  incoming slots are reusable in every such shape) and the signature has at least one stack
  argument (cdecl/stdcall: all parameters; fastcall: past ecx/edx).
- Not flagged, with regression tests pinning each: computed or cast arguments
  (`src/gp4/c/004b/004b2e60.cpp`, accepted - 8 outgoing args cannot reuse 5 incoming slots, so no
  jmp is possible), `GP4_IAT` import thunks (`src/gp4/c/0044/00446a40.cpp` - the original is that
  same thunk), `GP4_GLOBAL` macro bodies (`src/gp4/c/0050/00504c30.cpp` - not a call at all),
  `gp4::cdecl_<addr>` forwarders, register-only fastcall entries, zero-parameter entries.
- The hint text names the failure mode and the two fixes: a `__cdecl(gp4::Regs*)` entry copying
  inputs through GP4_REGS_ARG and forwarding to the noinline body, or making the call non-tail.
- Wired into `verify.run` as non-fatal `warnings` on the lint gate, which `work try` already prints
  as `warning:` lines for any gate - no output-format change.

Ground truth: the detector fires exactly once on the real
`build/scratch/00446240/v10.cpp` ("the entry FUN_00446240 is a single 'return
Body_00446240(...)' delegation with 3 stack argument(s)...") and on zero of the ~accepted
sources under `src/gp4/`.

## Validation

- `python -m unittest tests.test_tail_call_hint`: 16/16 OK (new file; v10 shape positive,
  false-positive shapes negative, `_match_brace` string/comment handling).
- corpus scan: 0 of the accepted sources are flagged.
- `python -m unittest discover tests`: see the pull request body.

## For the lead

1. `gp4re/verify.py` is a gate module: merging this changes `_gate_version`, so the next
   `regress --changed` re-verifies every function once. That is the design for gate changes,
   but it is worth timing the merge like the other lane-A ones.
2. The item-31 retry half is now actionable by any worker: v11.cpp only needs the v10 body
   behind a `gp4::Regs*` entry as the hint text says (gp4.h's GP4_REGS_ARG comment block has
   the exact pattern). It is requeued in the lane-B sense already (report says "requeued");
   whoever picks it up now has the hint in the lint output if the shape recurs.
3. ITEMS.tsv row 31 is updated in this branch to `landed?` with this PR's number.

## Next

- Lane A2 item 30 (adoption-time build check) remains, then item 23/8/11 as bandwidth allows.
