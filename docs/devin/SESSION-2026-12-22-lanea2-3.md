# Lane A session 3 (A2): item 30 - adoption-time link check

Worktree `ogp4-devin2`, branch `devin/lanea2-adoption-linkcheck-01` from `origin/main`.

## Item 30

`docs/ITEMS.tsv` item 30 / p8 s1, s6: "header adoption check: rebuild every accepted source that
includes an adopted header (or a full link) at adoption time". Evidence: `docs/SESSION-2026-12-20-desktop-p8.md`
section 1 - the checkpoint-9c adoption renamed `unk_010` to `object_010`, `src/gp4/c/005a/005a7f80.cpp`
still wrote the old name, and every commit-time full link failed, costing lane B two passing accepts
(dv111/dv117 on 0x0046ece0, dv112 on 0x004edc30) before the lead fixed the source by hand.

## What landed

`tools/adopt_types.py`:

- after the adopted headers and ADOPTED.md are written, the tool now rebuilds and links the **whole
  accepted set** (`gp4re.msvc.build_recon(files=None, out_name="adopt-link")` - the same call shape
  regress and the commit-time link use). A renamed or retyped field in any accepted source fails the
  adoption run with exit 1, the failing file and the compiler log in the output, before anything merges.
- the full-link choice over include-tracking: the object cache keys on each source's transitive include
  material (`msvc._IncludeDeps`), so the full link recompiles exactly the sources that include the
  adopted header either way - the simpler implementation is also the complete one, and it catches
  header interactions a per-file rebuild would miss.
- `--skip-link-check` opts out; when no header was adopted in the run nothing is built.
- the tool now returns a process exit code (`sys.exit(main())`): 1 on link-check failure, 0 otherwise.
  Adoption refusals (a header check_types did not pass) keep their old behaviour and are not failures.

`tests/test_adopt_types_link.py` (new): the check runs exactly once after a successful adoption with
`files=None` (the whole set); a failing build exits 1; `--skip-link-check` never builds; a refused
header means no build. `gp4re.msvc.build_recon` is faked, so these run anywhere.

## Validation

- `python -m unittest tests.test_adopt_types_link`: 4/4 OK.
- `python tools/adopt_types.py --help`: the new flag documents itself.
- No gate module is touched (tools/, not gp4re/): no fingerprint invalidation, no regress impact.

## For the lead

1. The check costs one link plus the recompiles the adoption actually invalidates; on a warm
   object cache that is seconds, on a cold cache (fresh checkout) it is one full build - still
   cheaper than the two accepts lane B lost on 20 Dec.
2. Adoption is a lead/owner operation run in the main checkout; nothing in lane B or the
   workers invokes adopt_types, so there is no interaction with the running driver.
3. ITEMS.tsv row 30 is updated in this branch to `landed?` with this PR's number.

## Next

- Lane A2 open items left: 23 (phase 6 TSV lint failures + timeout rows), 11 (COM models),
  8 (heap model rest). Item 42 (#171) and 31 (#172) await review/merge.
