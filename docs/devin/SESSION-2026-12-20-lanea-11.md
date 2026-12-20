# Devin Session 2026-12-20 (Lane A1, item 9: 0x0046b080 stack addresses)

Worktree `ogp4-devin`, branch `devin/lanea1-stack-exempt-01` from current `origin/main` after PR #134.
This is the p8 checkpoint's item 9 check. No ledger authority was used.

## Item 9: #117 covers the 0x0046b080 frame-address records

0x0046b080 stores `esp` in the write-only allocation-tag records at `0x00a03a28 + k*0x110 + 0x100`.
PR #109 had therefore added a strided `specs/memory_exempt.json` range for those fields. PR #117 later added
frame-depth-neutral comparison of aligned emulator-stack pointer pairs. The p8 question was whether the newer,
narrower rule covers this concrete function.

Empirical answer: yes. With the strided exemption removed, the archived experimental candidate
`build/scratch/0046b080/cand.cpp` still verifies:

- lint PASS, build PASS, shape PASS tier A;
- **emu PASS 60/60 valid cases**, coverage 3/3 blocks and 2/2 branch directions;
- the comparison spy saw 33 differing record dwords canonicalised, all exactly the expected shape: original
  `0x0e1febe4`, reconstruction `0x0e1febd8`, delta -12, at record `+0x100` addresses including `0x00a03b28`,
  `0x00a03c38`, `0x00a03d48` and through the later records reached by the generated cases;
- no other byte in those pages was hidden by the canonicalisation: the rule only zeroes the aligned stack-pointer
  pair itself.

The strided memory exemption is therefore removed. This is a small oracle-soundness improvement: a reconstruction
that writes a non-stack or misaligned value to one of these record fields now still fails byte comparison, while
only the legitimate frame-depth representation difference is canonicalised. The strided exemption machinery stays
in place and tested for future evidence-scoped uses.

The remaining verdict warning is unrelated input-strengthening debt: 9 unvaried static bytes at `0x009f05f8+4`,
`0x009f0643+1`, `0x009f0665+1`, `0x009f0685+1`, `0x009f06c1+1` and `0x009f06c7+1`.

## Validation

Using the main checkout's Python venv with `PYTHONPATH="tests;."` and the install's `GP4.exe` read-only:

- instrumented `verify.run(0x0046b080, cand.cpp, cases=60)` without the exemption: overall PASS, emu 60/60,
  with the 33 canonicalised frame-pointer pairs recorded above (`build/item9-canonicalisation-evidence.json` in
  scratch);
- `tests.test_memory_exempt tests.test_emu_soundness`: **61/61 OK**;
- `python -m compileall -q gp4re tests` and `git diff --check`: pass.

## For the lead

- Item 9 can close: #117 covers the concrete 0x0046b080 case, and this PR removes the now-redundant broader
  memory exemption.
- `0x0046b080` remains ready for a worker retry under the spec in `SESSION-2026-12-19-lanea-3.md`; this PR does
  not claim or accept it. Its unvaried-static-byte warning is input/layout evidence for lane C or a constants
  ruling, not a stack-comparison blocker.

## Next

- Item 26 (case-budget mode for fixed-size sweep-heavy functions) and item 35 (correlated nested input
  primitives) are the substantial remaining A1 items.
