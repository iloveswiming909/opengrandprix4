# Lane C batch 18 (2026-12-22) - item 25 dead null teardown branch in `0x004a1e40`

Worktree `ogp4-devinc`, branch `devin/lanec-item25-18`, based on `origin/main` `40544991` (after #187).
Lane C scope only: this note. No accepted source under `src/` was edited, no spec/layout/schema file was
changed, and no command touched the live ledger. Probing and the differential try used the scratch ledger
home `build/scratch/verifyhome15` and the install's `GP4.exe` read-only. Scratch evidence is under
`build/scratch/004a1e40/`, not PR content.

## For the lead

1. The item-25 strengthen row for `0x004a1e40` can be closed without a spec substitution. The existing spec
   already covers every block and every memory-safe reachable branch direction.
2. The unchanged accepted source passes a fresh differential try: lint pass, build pass, shape pass tier A
   (`globals_jaccard=1.0`), emu pass, **200/200 valid, 0 invalid, ni_checked=9, fs_ok, no warnings and no
   unvaried inputs**. Coverage is **15/15 blocks and 17/18 branch directions**
   (`code_sha a9ed71d2e1a370b7`).
3. The one missing direction, `0x004a1eb0:taken`, is dead in the valid input domain. It is the branch that
   would observe `DAT_00a58b20 == 0`, but the function has already dereferenced that same global at entry:

   ```asm
   004a1e40  mov eax, dword ptr [0xa58b20]
   004a1e4d  mov edi, dword ptr [eax + 4]
   ...
   004a1ea9  mov eax, dword ptr [0xa58b20]
   004a1eae  test eax, eax
   004a1eb0  je 0x4a1f16
   ```

   A null initial value faults at `0x004a1e4d`; it cannot reach the later test. The existing non-null
   `ptr[0x10]` input at `0x00a58b20` is therefore the correct domain, not an overconstraint.
4. No callee on the path invalidates that invariant. A byte-reference scan of the image found 18 references
   to `0x00a58b20` (`build/scratch/004a1e40/xref-scan.txt`). The only writes are the initialiser store at
   `0x004a19df` and this teardown function's own store at `0x004a1f0c`, after the branch. Neither release
   callee `0x00451220` nor `0x0044f350` references the global directly, and neither receives its address.
   `0x004a1d70` reads it but does not write it. The Ghidra pseudocode of the two release callees confirms
   their writes are confined to the handle table / release-list entries they receive
   (`build/scratch/004a1e40/show-00451220.txt`, `show-0044f350.txt`). A non-null value at entry therefore
   remains non-null until the branch.

## Validation

Original-only probe (`build/scratch/004a1e40/probe-base.json`):

```text
200/200 valid, 0 invalid, fs_ok
coverage: 15/15 blocks, 17/18 branch directions
missing: only 0x4a1eb0:taken
warnings: none
unvaried inputs: none
```

Differential try of the unchanged accepted source (`build/scratch/004a1e40/try-base.json`):

```text
lint pass, build pass, shape pass tier A (globals_jaccard=1.0)
emu pass: 200/200, 0 invalid, ni_checked=9, fs_ok
warnings: none
unvaried inputs: none
coverage: 15/15 blocks, 17/18 branch directions
```

Repository regression (`build/scratch/004a1e40/unittests.txt`):

```text
PYTHONPATH="tests;." python -m unittest tests.test_input_layouts tests.test_struct_fill -v
26 tests, OK
```

## Next

The remaining item-25 strengthen row is the `0x00487750/0x004877e0/0x0048b1f0` record-list set.
