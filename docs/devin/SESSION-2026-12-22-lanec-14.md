# Lane C batch 14 (2026-12-22) - item 25 CRT control-word constant for `0x0048aa70`

Worktree `ogp4-devinc`, branch `devin/lanec-item25-14`.
Lane C scope only: one evidence entry in `specs/constants.json` and this note. No accepted source under
`src/` was edited, no lane A gate/schema file was changed, and no command touched the live ledger. Probing
and the differential try used the scratch ledger home `build/scratch/verifyhome13` and the install's
`GP4.exe` read-only. Scratch candidates, scans and JSON under `build/scratch/0048aa70/` are evidence, not PR
content.

## For the lead

1. The item-25 strengthen row for `0x0048aa70` is closed. Its only unvaried input was the four bytes at
   `0x009edc60..0x009edc63`; those bytes are an image constant, not game input. No input spec, layout,
   `GP4_IMPL` substitution or source re-acceptance is needed.
2. With the constants entry present, the existing accepted source passes the differential try unchanged:
   lint pass, build pass, shape pass tier A (`globals_jaccard=1.0`), emu pass, **200/200 valid, 0 invalid,
   ni_checked=8, fs_ok, no warnings and no unvaried inputs**. Coverage is 17/17 blocks and 21/22 branch
   directions. Result evidence: `build/scratch/0048aa70/try-constant.json` in the lane C scratch tree.
3. The single missing branch direction, `0x48aab3:taken`, is dead control flow. The loop is entered only
   after `cmp ecx, 1; ja`, so the unsigned table count is at least 2. `0x48aaa4` then decrements it, making
   `ecx` at least 1; the immediately following `test ecx, ecx; je 0x48aacc` therefore cannot be taken.
   Because all 17 blocks are already covered, no waiver or spec change is requested.

## 1. Constant evidence

`0x0048aa70` calls the excluded CRT floor implementation at `0x005db88c`. That implementation starts with:

```asm
005db898 push esi                        ; esi = 0xffff
005db899 push dword ptr [0x009edc60]
005db89f call 0x005e1886                 ; x87 control-word setter
```

The image dword at `0x009edc60` is `0x0000173f` (bytes `3f 17 00 00`). This is the CRT's floor rounding-mode
control word source; the adjacent dword at `0x009edc64` is the analogous source for the ceil implementation
and is deliberately outside this exact-width entry.

A byte-reference scan of every executable-section byte reference to `0x009edc60..0x009edc63`, followed by
function-aware Capstone decoding of the owner instruction, found:

```text
byte references: 1
confirmed write operands: 0
non-write references: 1
```

The sole reference is the floor read/push at `0x005db899` shown above. Scratch evidence:
`build/scratch/0048aa70/write-scan.txt`.

## 2. Validation

Original-only probe after adding the constants entry
(`build/scratch/0048aa70/probe-constant200.json`):

```text
200/200 valid, 0 invalid, fs_ok
coverage: 17/17 blocks, 21/22 branch directions
missing branch directions: 0x48aab3:taken
warnings: none
unvaried inputs: none
```

Differential try of the unchanged accepted source
(`build/scratch/0048aa70/try-constant.json`):

```text
lint pass, build pass, shape pass tier A (globals_jaccard=1.0)
emu pass: 200/200, 0 invalid, ni_checked=8, fs_ok
warnings: none
unvaried inputs: none
coverage: 17/17 blocks, 21/22 branch directions
```

Regression suite:

```text
PYTHONPATH="tests;." python -m unittest tests.test_emu_soundness -v
63 tests, OK
```

The constants entry is exact width: `0x009edc60` inclusive through `0x009edc64` exclusive. It does not cover
the neighbouring ceil control word, ctype tables or any other CRT state.
