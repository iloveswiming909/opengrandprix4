# Devin Session 2026-12-19 (Lane A1, fourth pass)

Worktree `ogp4-devin`, branch `devin/regs-stack-args-01` from `origin/main` after PR #110. This pass took lane-A1 item 20 from `docs/SESSION-2026-12-19-desktop-p7.md`: `regs` functions with more than six stack arguments, using `0x004aaae0` (52 dword arguments) as the motivating case. No ledger authority was used. The unrelated untracked lane-B leftovers in the worktree (`docs/devin/SESSION-2026-12-19-laneb.md`, `nul`, `src/gp4/c/0045/00457710.cpp`) are deliberately not part of this PR.

## Item 20: wide `regs` stack arguments

The investigation found that the spec parser, emulator argument pushing and hook adapter already scale beyond six `argN` dwords. The missing piece was a reliable way for reconstruction C++ to read and intentionally write the *entry-frame* argument slots:

- `&argN` is not reliable: MSVC may copy or reuse named parameters, and with many/wide by-value arguments it freely reuses incoming caller-owned slots as compiler scratch.
- `&r + ...` is not an entry-ESP anchor: the adapter copies/moves the `Regs` block inside its own reserved frame before calling the reconstruction.
- writing all output slots from a fully declared `(gp4::Regs*, arg0, ...)` signature can corrupt inputs or race compiler-generated scratch writes.

This PR adds a small supported idiom:

1. Declare the registered entry function as `void __cdecl Name(gp4::Regs* r)` even when the spec has `argN` inputs. The adapter still pushes the same physical layout: `arg0..argN`, then the `Regs` pointer.
2. In that entry frame, read inputs with `GP4_REGS_ARG(n, type)` or read contiguous by-value objects through `GP4_REGS_ARG_SLOT(first)`. Copy/forward them to a `static __declspec(noinline)` body as needed.
3. In the same entry frame, write caller-owned output slots with `GP4_WRITE_REGS_ARG(n, type, value)` (or direct `GP4_REGS_ARG` assignment).

The macros are anchored by the naked runtime routine `gp4_frame_base()`. They are valid only in the `GP4_IMPL` entry frame; the production and hook builds already keep frame pointers with `/Oy-`, and the native test now uses the same flag. Since the entry function does not declare the wide arguments as parameters, MSVC does not treat the original caller-owned slots as its own parameter scratch.

`work show`/`work claim --context` now prints this idiom when a function's prior evidence mentions caller-owned argument slots, so lane-B workers do not need a lead-owned prompt edit to discover it.

## Regression coverage

`tests/native/test_adapter.cpp` now has an 11-dword-argument probe (>6) with a wide eight-dword middle object. The original and the hook-adapted reconstruction are both called with the same raw stack layout; the test compares the result, stack discipline and every caller-owned slot. The reconstruction uses the supported entry-frame/no-inline-body idiom and makes input-dependent writes to arg0, arg8 and arg10.

A non-committed probe adaptation of lane B's `0x004aaae0` candidate used the same idiom for the real 52-argument spec. It passed:

- lint: pass
- build: pass
- shape: pass, tier A
- emu: pass, 200/200 generated cases, 0 invalid
- coverage: 25/25 blocks and 24/24 branch directions
- hidden-input checks: 6

The pass still reports the pre-existing unvaried-static-data warning (`0x009e8588`, `0x009e8668`, `0x009e8754`, `0x009ee164`, `0x00b47c40`, `0x00b47e70`); that is layout/strengthening work, not a defect in this harness change.

## Validation

Using the main checkout's Python venv (`../opengrandprix4/.venv/Scripts/python.exe`):

- `python -m unittest tests.test_pipeline -v`: **11/11 OK** (including the native adapter test).
- `python -m compileall -q gp4re tests`: pass.
- `git diff --check`: pass.
- `python -m gp4re verify 0x004aaae0 --file build/probe-candidates/004aaae0-frameargs.cpp --json`: overall pass as detailed above. The probe candidate remains in ignored `build/` output and is not part of the PR.

## For the lead

- `0x004aaae0` is worth requeuing after this PR lands. The probe evidence says the harness blocker is removed; a worker still needs to recreate the production candidate honestly from the packet and pass `work try --accept`.
- The probe adaptation kept lane B's recovered semantics but moved the wide arguments behind the entry-frame idiom. Its slot values are final-state writes (arg0 = corner-1 z, arg50 = loop counter ending at 8, arg51 = corner-7 z), which is sufficient for the oracle because no callee observes those caller-owned slots during the call.
- `prompts/modules/regs.md` still describes the older noinline `&param` idiom. That remains useful for small cases, but the lead may want to replace or qualify it with the entry-frame idiom for many/wide arguments. The dynamic packet note is a stopgap because `prompts/` is lead-owned.
