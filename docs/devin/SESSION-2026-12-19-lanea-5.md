# Devin Session 2026-12-19 (Lane A, laptop adoption pass)

Worktree `ogp4-devin2`, branch `devin/laptop-adoption-01` from `origin/main` at `427082ed`. This pass
answered the laptop's sessions 32-37 carry items so they can go back to the laptop in one PR: the type-header
re-adoption, the L11 `header-correct` rows, the `layout_gen` D3D8 blocker, and the ledger-proven lane-B accept
left uncommitted in `ogp4-devin`. No ledger authority was used and no worker was launched.

## Work

| Item | Result |
|---|---|
| Sessions 32-36 re-adoption | 18 newly adopted headers plus 10 refreshed adopted headers; `include/gp4/types/ADOPTED.md` updated. The four files the laptop marked "not a change" were not re-adopted. |
| `layout_gen` D3D8 blocker (lead p7 item 18) | `gp4re/layout_gen.py` now parses simple value structs in `include/gp4/com.h` and `include/gp4/d3d8.h`, including multi-declarator members and nested value types, and infers 32-bit MSVC offsets. Interfaces are skipped. Missing exact sizes are omitted rather than written as JSON null. The 25 adopted-type layouts were regenerated. |
| L11 phase-6 `header-correct` rows | Implemented in the adopted headers as anonymous-union compatibility views, plus plain fields for true padding gaps (`Class_005f0548::unk_1e8`, `Class_005fa2f8::unk_174/unk_175`). Indexed aliases have their full evidenced extents. `Class_005faa50`'s +0x74 table view is declared in base `Class_005fa6b0` and inherited. |
| Lane-B leftover | Copied ledger-accepted `src/gp4/c/0045/00457710.cpp` (dv050) and `docs/devin/SESSION-2026-12-19-laneb.md` into this branch. The accidental zero-byte `nul` in `ogp4-devin` was not copied. |
| Laptop answers | Appended the sessions 32-37 answer section to `docs/laptop/REQUESTS.md`. |

## Judgement details

- `CarDynamicData::unk_09a` is `int16_t`. The one declaration row that said `uint16_t` was corrected in
  `docs/types/phase6-judgement.tsv`: the widening reads are signed, and the one unsigned use is bit-identical
  through the normal conversion.
- `Class_005f0548::unk_1c0` is an extra alias overlapping `blocks_1b8[2]`. The original judgement rows were
  semantically correct, but the array-element spelling made MSVC emit commuted base/index forms in two effective
  addresses. The two rows now use the direct alias and the objects are byte-identical.
- `Class_005f0f64`'s adopted comment now says explicitly that `0x004cac70` is F1AudioDataReceiver's constructor,
  not a method of `Class_005f0f64`. The old wording made `check_types` scan it as a class method and falsely
  report the receiver's child pointer store as a `GPAudio` straddle.
- `Class_005fa374`'s `+0xc` dword zeroing write in `0x005bcc50` was read by hand: it clears `field_0c`,
  `field_0d` and the two pad bytes after the list is destroyed. Under the owner's straddle rule it is a
  multi-field access; the field comment now records that. `check_types` still prints it because it has no
  multi-field waiver mechanism.

## Validation

Using `../opengrandprix4/.venv/Scripts/python.exe` and the MSVC x86 toolchain:

- All 94 adopted type headers compile together with the reconstruction flags.
- `tools/check_types.py --source adopted` over the 28 re-adopted/refreshed headers: **28/28 PASS, 0 straddles**.
- `tests.test_layout_gen`: **7/7 OK** (`python -m unittest tests.test_layout_gen -v`).
- `python -m gp4re.layout_gen gen --check`: **0 layouts differ**.
- The 30 files blocked only on the L11 header rows: **30/30 compile object-identical** with
  `tools/laptop_phase6_judge_verify.py`.
- Wider judgement run over all 130 files: **129/130 identical**. The exception is `0x004d2980`; MSVC emits the
  same independent initialisation stores in a different order inside one scheduling window. No opcode, immediate,
  offset or semantic difference was found. It is not one of the 30 header-correct files.
- `src/gp4/c/0045/00457710.cpp` compiles with the reconstruction flags.
- `python -m compileall -q gp4re tests`: pass.
- `git diff --check`: pass (only the checkout's normal LF-to-CRLF warnings).

## For the lead

- `specs/layouts/type_Class_005f04b8.json` and `type_CReflectedScene.json` intentionally changed versus the old
  lead-wrapper output: embedded D3D8 value structs now inline as real typed fields instead of generic byte fill.
  Three layouts later changed again only because the phase-6 true padding fields became known
  (`type_Class_005f0524.json`, `type_Class_005f0548.json`, `type_Class_005fa2f8.json`).
- `0x004d2980` is the one full-judgement compile-compare exception described above. I did not add a large set of
  overlapping scalar aliases or raw offset accesses merely to control MSVC instruction scheduling; the project
  dropped byte matching as a goal, and the difference is scheduling only.
- `src/gp4/c/005d/005d2af0.cpp` in the main checkout is an untracked draft for a function still `todo` in the
  ledger. It was not copied here.
- The zero-byte `nul` in `ogp4-devin` remains there; I did not delete another session's untracked file, but it is
  not in this PR.
- The regression command is blocked by the worker guard in this session even when only asking for help, so no
  regression run was attempted. Lane-B workers may still be active; no heavy verify was launched beyond the
  compile compares.
- `docs/devin/SESSION-2026-12-19-laneb.md` carries lane-B provisional names and open strengthen items; it is
  committed here so they are not lost.

## Next

- Open this as the single laptop-related PR from `devin/laptop-adoption-01`.
- Then create the lane-C worktree and start the strengthen requests from lead p7 item 21 / the lane-B notes:
  the 16 unvaried bytes at `0x009ee120+4`, `0x00b47c20+4`, `0x00b47c40+8`; `0x004545e0` `0x454730:taken`;
  `0x004d9350` globals; `0x00494690`; `0x00524568` idiv domain; `0x004ae2c0`.
