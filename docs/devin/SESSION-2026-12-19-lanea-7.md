# Devin Session 2026-12-19 (Lane A1, phase-6 timeout + frame-depth)

Worktree `ogp4-devin`, branch `devin/lanea1-timeout-frame-01`, started from `origin/main` after PR #114.
PRs #115 and #116 were merged into the branch before submission. This pass took checkpoint item 23 of
`docs/SESSION-2026-12-19-desktop-p7.md` and the stack-derived-pointer line shared by items 24-25. The other
layouts, bounds, heap models and COM needs inside items 24-25 were not attempted. No ledger authority was used.

## Item 23: the phase-6 timeouts are the full-set compile, not emulation

The seven phase-6 rows that hit the lead's 900 s cap do not reproduce as slow original-side verification when
their archived candidates are run with a copied ledger:

- `0x00416981`: PASS, 200/200 cases, 9.294 s here;
- `0x00419070`: PASS, 9.282 s; `0x0041ae6c`: PASS, 9.603 s; `0x00443393`: PASS, 11.816 s;
  `0x00444517`: PASS, 9.529 s; `0x0049eeb0`: PASS, 10.582 s;
- `0x0041b0ed` is a separate candidate problem, not an original-emulation wall: lint/build/shape pass and emu
  fails because the reconstruction spends its instruction budget at `0x600020a9`.

The difference is the accept path. `work try --accept` first verifies the candidate but then performs the
whole-set link. After the adopted-header merge, the old object-cache key contained a hash of every project
header, so one header adoption invalidated all 6,676 then-current source objects (6,812 after PR #116). A
serial-compile measurement built 933 objects in 239.7 s; at that rate the cold full set is about 28 minutes
before linking, so the in-order 900 s batch cap was consumed by compilation. This also explains why plain
`verify` of the same candidate finishes in seconds: it compiles only the runtime plus candidate.

`gp4re/msvc.py` now keys an object by the source bytes, compiler flags and the transitive closure of project
headers it can actually include. Quoted includes are resolved relative to the including file first, then the
project include root; angle includes resolve in the project include root. System headers are not copied into
the key, but an unparseable or dynamic include line conservatively falls back to the old all-project-header
fingerprint. Missing include candidates are represented in the fingerprint, so adding a newly visible header
still invalidates the right objects. The scanner is dependency-neutral for unrelated header edits: changing an
unused header no longer invalidates an object, while changing a transitively used header does.

Because a header adoption can still cold-compile thousands of objects, missing objects now compile in parallel
with at most four compiler processes per build invocation (the machine-budget compromise for a 6-core/16 GB
host shared with lane B).
Cross-process claims use a best-effort lock file per content key, while publication remains the existing atomic
hard-link/no-replace scheme. A concurrent loser waits for the winner's object instead of replacing it; a slow,
crashed or timed-out compile can only cause a duplicate compile, never a partial object name.

Real compile spot check: 40 previously uncached real sources compiled in 2.31 s with four workers (the link then
failed only because the other runtime objects were intentionally absent). A repeat of the first 40-source build
after its objects were cached took 0.23 s. The first post-merge full-set compile is still necessarily large, but
this moves the expected compile phase from the roughly 28-minute serial path toward fitting within the 900 s cap.

## Items 24-25: frame-depth-neutral stack-pointer memory comparison

The motivating failure is preserved in `build/scratch/004ff550/last-try.txt` in the main checkout. The Opus k23
candidate's final try failed only on an 8-byte chunk at `0x00a69878`: the second dword was `0x0e1feed0` for the
original and `0x0e1feecc` for the reconstruction. Both are aligned emulator-stack addresses four bytes apart.
The callee `0x004ff640` stores an address in its own frame through `0x004ff550`; that absolute address is not a
game-visible semantic value, because a correct reconstruction may reach the same original callee with a slightly
different compiled outer frame depth.

`compare_pages` now canonicalises only a very narrow pair shape before the normal byte comparison: both aligned
dwords must already be inside the emulator stack range, both must be aligned, and their absolute values may differ
by at most one page. One-sided pointers, misaligned values, non-stack values and pointers farther apart still
compare byte-exactly. Canonicalisation is local to the four bytes of that pointer pair; the rest of the page,
including adjacent dwords, is not hidden. The scan runs only after the cheaper exact-page equality check fails,
so identical pages do not pay for it. The mode is opt-in and is enabled only for original-versus-reconstruction
memory comparisons (generated-input differential and capture replay); hidden-input comparisons of two runs
of the same original code stay byte-exact because they have no legitimate frame-depth difference.

This is deliberately a memory comparison rule, not a licence to reimplement callees: rule 6 still requires the
reconstruction to call the original callee. Since the callee machine code is identical, a stack address it stores
is an artifact of frame depth rather than evidence about its inputs or control flow.

Validation of the motivating case: the archived `build/scratch/004ff550/cand.cpp` was copied into this worktree
without source edits. Before the rule its recorded blocker was the four-byte stack-address difference above. With
the rule, `verify 0x004ff550` passes all gates at 200/200 cases in 10.151 s, with coverage 5/5 blocks and 3/4
branch directions. The verdict still carries the existing warning about 20 unvaried bytes (`0x00835846+16`,
`0x00b2dd0c+4`), so this is evidence that the frame-depth oracle blocker is gone, not a claim that lane C's input
strengthening work is finished. `0x004ff590` was not independently verified here because no archived candidate was
present in the main checkout's scratch directory.

## Validation

Using the main checkout's Python venv (`../opengrandprix4/.venv/Scripts/python.exe`):

- `python -m unittest tests.test_msvc_cache tests.test_emu_soundness tests.test_dep_fingerprint
  tests.test_gate_soundness tests.test_memory_exempt tests.test_pipeline tests.test_capture
  tests.test_capture_epilogue_flags -v`: **114 run, 111 pass, 3 skips, no failures** (50.629 s after merging
  PR #116). New coverage includes exact pointer-pair canonicalisation, rejection of one-sided/misaligned/far-apart
  pointers, rejection in the default byte-exact mode, a synthetic callee that stores a frame pointer and passes
  across a four-byte outer-frame difference, a negative control where omitting that store still fails, precise
  transitive include invalidation, parallel compilation, and cross-compile object sharing.
- The three skips are the heavy capture replay classes. Their whole-set test build reached a source/type mismatch:
  `src/gp4/c/005a/005a7f80.cpp` uses `CAAudioDriverDX8EAX::unk_010`, while the adopted header names the field
  `object_010`. This mismatch is present on `origin/main` after PR #116 too (a full build reaches it in 10.2 s
  once the object cache is warm), so it is not a regression from this branch; it is part of the remaining
  phase-6 adoption cleanup outside this pass.
- That attempted whole-set build doubled as a cold-cache stress test: 6,552 object files were newly written
  over about 380 s in the dense compile window with four `cl` processes, before the type mismatch above prevented
  linking. This is a realistic full-set compile workload and fits inside the lead's 900 s per-try cap.
- `python -m compileall -q gp4re tests`: pass.
- `git diff --check`: pass.
- Real oracle probes as above: the six non-`0041b0ed` phase-6 candidates PASS in 9.282-11.816 s each, and the
  archived `0x004ff550` candidate PASSes 200/200 in 10.151 s.

## For the lead

- The phase-6 timeout rows can be re-run as a no-model batch after this merges. Treat `0x0041b0ed` separately:
  its current archived candidate is a reconstruction timeout at `0x600020a9`, not evidence for the compile-cache
  problem. `0x005ac700` remains the distinct genuine 300 s emu-wall case named in the checkpoint table.
- `0x004ff550` is worth a lead-controlled retry from `build/scratch/004ff550/cand.cpp`/`v10.cpp` after the merge.
  The frame-depth blocker is gone in a 200-case verify, but the existing unvaried-input warning above should be
  read before accepting or strengthening.
- Review the one-page/aligned pair heuristic before merging. It is intentionally narrow, but it is still a
  heuristic: two legitimate integer dwords that both happen to lie in the emulator stack range and differ by no
  more than one page would be canonicalised. The lower-risk alternatives (a smaller maximum frame delta, or
  threading entry-ESP context into `compare_pages`) cost either future false mismatches or a wider interface.
- No register-output canonicalisation was added. The evidenced blocker was memory at `0x00a69878`; adding it to
  register comparisons without a real case would broaden the oracle untestably.
- The heavy capture replay classes could not link their whole-set test build because `005a7f80.cpp` still uses
  `CAAudioDriverDX8EAX::unk_010` while the adopted header names it `object_010`. This is a current-main
  full-build blocker after PR #116 as well. `src/` is outside lane A's fence, so I did not patch it by hand; please
  route it through the phase-6/source-adoption path.
- This PR changes `gp4re/emu.py`, `gp4re/capture.py` and `gp4re/msvc.py`, so the existing broad gate-fingerprint
  rule applies to the next regress until D14 lands.

## Next

- Item 20 (wide regs caller-owned argument frames) and the remaining non-oracle parts of items 24-25 are open.
- Item 22's ReadFile failing-call mode remains open.
- D14 remains important independently: this cache fix reduces compile time, not the number of functions whose
  verification fingerprint changes.
