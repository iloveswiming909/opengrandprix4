# Lane A2 session 2026-12-22-5: item 23 phase-6 judgement rows, plus item bookkeeping

Worktree `ogp4-devin2`, branch `devin/lanea2-phase6-judgement-01` from current `origin/main`.
No ledger authority was used, no accepted source under `src/` was hand-edited, and no game/install
file was touched.

## Item 23: the 17 lint-failure files

The dry run that began this session explained the blocker: the 17 files had 55 mechanical rows,
but those rows only renamed implementations or substituted already-clean `GP4_FIELD` uses. The
per-file `Unknown_<addr>` structs, signedness/pointer/float puns and the remaining field accesses
lived instead in `docs/types/phase6-judgement.tsv`, which `tools/phase6_apply.py` did not read.
That judgement file is not unreviewed output: laptop session 37 generated it and the desktop had
already applied its header-correction rows; the compile-compare harness reports object identity.

What landed:

- `tools/phase6_merge_judgement.py` merges selected judgement rows into
  `docs/types/phase6-substitutions.tsv`.
  - Header-correction rows stay out because `phase6_apply` patches candidate cpp files, not headers.
  - A judgement row supersedes a mechanical row at the same file/line (mostly the implementation
    rename lines whose final text also changes the object type).
  - The judgement `risk` text is appended to `evidence`, so the merged TSV keeps the reason each
    pun is considered behaviour-preserving.
  - The merge is idempotent and defaults to a dry run unless `--write` is passed.
- The 17 item-23 files were merged with `--write`: **238 judgement source rows**, 16 same-line
  substitution rows superseded, one header-only row skipped. The resulting TSV has 445 rows.
- The generated substitutions intentionally use the judgement's explicit same-width forms:
  `static_cast<code-type>(member)` for signedness reads, and a `reinterpret_cast` lvalue for
  pointer/float puns. They are ugly by design only where the adopted header's C type is more
  specific than the original access; the compile evidence is object identity, not style.

Validation:

- `python tools/laptop_phase6_judge_verify.py --only <the 17 addresses>`: **17/17 compile
  object-identical** on the current tree.
- `python tools/phase6_apply.py --out build/phase6-item23-test2 --only <the 17 addresses>`:
  **17 files, 277 rows, 17 candidates, 0 failed, 0 already applied**.
- The generated candidates are newline-normalized identical to the compile-verified patched files
  produced by `laptop_phase6_judge_verify.py`.
- A copied `state/backups/gp4re.20261211-194157.rulings.sqlite`, overlaid only with the committed
  `progress/symbols.txt` / `progress/functions.tsv` data, ran `readability.check` over all 17
  generated candidates: **0 failures**. Notably `0x005b3b80` resolves through the
  `CAAudioDriverDX8EAX` vtable cluster rather than an adoption-list row.
- Automated regression: `tests.test_phase6_merge_judgement` builds the 17 candidates and checks
  them against a minimal in-memory ledger, so future breakage does not need the backup copy.
- `python -m unittest tests.test_phase6_apply tests.test_phase6_merge_judgement -v`: **29/29 OK**.
- `python -m compileall -q gp4re tools tests`: pass.
- `git diff --check`: pass.

The remaining visible `GP4_FIELD(void*, self, ...)` uses in generated `0x005bd540` are not
readability failures under the current rule (`void*` has no entry in the rule's width table), and
`Unknown_005b96d0_Entry` / `_Font` are separate nested node records rather than the function's own
adopted `FontManager` object. They were not broadened in this pass.

## Item 23's timeout half

No new timeout theory is claimed here. Lane A1 session 2026-12-19-7 already showed six of the
seven phase-6 timeout rows pass original-side verification in seconds and diagnosed the batch cost
as the cold whole-set compile; its compile-cache/parallel-build work landed. `0x0041b0ed` was a
reconstruction-side timeout, and item 40 separately landed the capture-replay heap bound. The lead
still needs the named rows re-run through the normal no-model route at a checkpoint, so ITEMS.tsv
says `landed?` with `timeout re-runs pending` rather than claiming the accepts are complete.

## Items 8, 11 and 30 bookkeeping

- Item 8 is now honestly `landed?`. The exact-count, grouped parallel-array and nested heap-list
  forms for the first four addresses landed in #147; the scan/grow `vec` field needed by
  `0x0044ef50` / `0x00450b20` landed in #126; lane C's two layouts and original-side probes landed
  in #176. The functions themselves remain deferred until the lead requeues/re-verifies them,
  which the `closed_by` text says.
- Item 11 is **not closed**. #109 did land the vertex/index lock sizing, flattened `ID3DXMesh` /
  `GetAttributeTable` model, wall-timeout protection and fopen/fake-file regression mechanism, so
  the row now says `partly landed`. But lane A's own note says parser target `0x004d8020` still
  needs target-specific input layout/coverage work, and all three row addresses are still deferred
  in `progress/ledger.txt`. Closing it as landed would overclaim.
- Item 30 was already `landed?` with merged PR #173; no edit was needed.

## For the lead

1. Regenerate the 17 candidates through the normal no-model route; do not hand-edit `src/`:

   ```sh
   python tools/phase6_apply.py --out build/phase6/candidates --only 0x00448e40,0x00448fd0,0x005a7b40,0x005a7e50,0x005b3b80,0x005b7d80,0x005b9640,0x005b96d0,0x005bd350,0x005bd540,0x005cad60,0x005cae50,0x005cb080,0x005cb150,0x005cb440,0x005cb940,0x005cb970
   ```

   The candidates still must pass `work try` / the lead's batch verifier; object identity here is
   compile evidence for the substitution mechanics, not a substitute for the behavioural gates.
2. The timeout rows named in item 23 remain a lead re-run item, as does item 40's capture-side
   follow-up. Treat `0x0041b0ed` separately as the reconstruction timeout already documented.
3. Item 8's six deferrals can be requeue candidates when convenient; item 11 should stay open for
   `0x004d8020` layout/coverage rather than be treated as a model gap.
4. This PR touches `tools/`, tests, `docs/types/` and `docs/ITEMS.tsv`, but no `gp4re/` gate
   module. It does not itself move regress fingerprints.

## Next

No further lane-A2 phase-6 generator work is needed for these 17 files. The larger judgement TSV
still covers many other files; merge more of it only after the same per-set object-identity check,
preferably in small batches like this one.
