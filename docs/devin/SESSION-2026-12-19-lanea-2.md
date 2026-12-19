# Devin Session 2026-12-19 (Lane A, second pass)

Worktree `ogp4-devin`, branch `devin/ckpt9-gate-stubs-01` from `origin/main` after PR #99/#100. This pass took three small next-checkpoint items from `docs/SESSION-2026-12-18-desktop-p6.md`: 10 (caller-stack diagnostics), 12 (`GetVersion`) and 16 (lease length). No ledger authority was used.

## Lane A items

| Item | Work | Tests |
|---|---|---|
| 10, gate diagnostics | `caller_stack_difference` in `gp4re/emu.py`, shared by generated-case emulation and capture replay. A caller-owned-stack mismatch now prints the first differing runs with absolute addresses plus original/reconstruction bytes (up to three runs, eight bytes of context each), instead of only `caller-owned stack memory differs`. Confirmed the texture-lock model ceiling is `MAX_LOCK = 0x100000`, above the requested `0x10000` u16 bytes. | `test_live_caller_argument_write_is_compared`, `test_caller_stack_difference_reports_addresses_and_bytes`; `test_com_d3d_lock` |
| 12, `GetVersion` | Modelled `kernel32.dll!GetVersion` as the same fixed Windows XP OS already used by `GetVersionExA`: `0x0a280105` (5.1.2600, NT bit clear), zero arguments, deterministic empty call arguments in the import log. Tests that used `GetVersion` as a convenient *unmodelled* import now use still-unmodelled `GetCommandLineA`. | direct value test plus dispatch test covering eax/eip/esp/ecx/edx and the log; capture/T1r rule tests updated |
| 16, lease length | `work claim` now honours `[queue] lease_hours` instead of the hard-coded two hours. The project setting is six hours, covering the observed five-hour usage-limit stop plus restart margin; a genuinely dead claim can still be released. | in-memory ledger test patches the queue setting to three hours and checks `lease_until` |

## Validation

Using the main checkout's Python venv (`../opengrandprix4/.venv/Scripts/python.exe`):

- `tests.test_emu_soundness tests.test_stubs_module tests.test_fence tests.test_try_brief tests.test_com_d3d_lock`: 68/68 OK.
- `tests.test_capture.FormatRoundTripTests tests.test_capture.MalformedFileTests tests.test_capture.T1rRule tests.test_ckpt8_rules`: 41/41 OK.
- `tests.test_stubs_wallclock tests.test_pipeline`: 21/21 OK.
- Modified Python files compile (`py_compile`).
- The full replay-heavy `tests.test_capture` discovery was not used as the validation gate; it requires the real GP4/MSVC/analysis integration environment and runs far beyond this focused change set.

## For the lead

- `0x00507a20` can be re-verified without `emu=skip:win32 GetVersion` once this PR lands.
- The lease policy change is a proposal for review: six hours was chosen because the wave-j usage stop lasted about five hours. `AGENTS.md` still describes claims as leased for two hours and needs the lead's wording if the policy is adopted.
- Item 10's requested byte diagnostics are now available for `0x004a92c0` (`v9.cpp` resume) and for `call_regs_cdecl`/`0x5dc114` investigations under item 14.

## Next

- Item 8 heap-owned spec pointers (`HeapReAlloc`/`HeapFree` of spec-supplied blocks).
- Item 9 stable stack addresses for `0x0046b080`.
- Item 11 COM models: vertex-buffer lock sizes/hang guard, `ID3DXMesh::GetAttributeTable`, and the fopen-wrapper fake-file model.
- Item 14 `call_regs_cdecl` CRT-free stack-effect mismatch.
