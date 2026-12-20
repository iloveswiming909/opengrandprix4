# Devin Session 2026-12-20 (Lane A, item 13: the 0x005b5a60 loop bound)

Worktree `ogp4-devin`, branch `devin/loopbound-5b5a60-01` from `origin/main` after PR #121. Item 13 of
`docs/SESSION-2026-12-18-desktop-p6.md`: "0x005b5a60: bound its list/loop so it runs at T1 without the
skip (300 s wall)". No ledger authority was used; every measurement is `work probe`/`verify` only.
No gp4re change was needed - the cost was entirely the input domain, so this PR is the evidence and the
exact spec edit for the lead's no-model re-accept.

## Why the accept rotted

0x005b5a60 was accepted-runtime under `emu=skip:win32 EnterCriticalSection` when the critical-section
APIs were not yet modelled: every case ended external at the first EnterCriticalSection inside the first
destructor callee 0x005b5b60, the skip explained the stop, and the scan loop never ran. The CRT-support
stubs (PR #109) then modelled Initialize/Enter/Leave/DeleteCriticalSection, so emulation now continues
past them into the report loop - and hits the real cost.

The loop `for i in 0..0x200: if byte[0x00b3d32c+i] == 1: sprintf(buf, "Image still loaded: %d\n", i)`
is fixed-count, but the spec drew `0x00b3d32c*512/1:u8{=0,1}`: about 256 ones per case, so about 256
emulated CRT sprintf calls per run. Measured cost: about 10 ms per sprintf, i.e. 2.5 s per case, or
over 1000 s for 200 cases x 2 runs. That is the v2 attempt's 300 s wall, and it also makes today's
skip-probe fail (the probe runs without the skip), so the function cannot even keep its
accepted-runtime verdict under a re-verify.

## Measurements (work probe, original only)

| spec for 0x00b3d32c | result |
|---|---|
| accepted spec (`*512/1:u8{=0,1}`, skip present) | 0 valid / 8 cases, every case hits the 4M-instruction cap inside CRT sprintf (`0x005e016b`-`0x005e0873`) |
| all 512 bytes pinned `u8{=0}`, no skip | 737/737 valid in 29 s of coverage search - about 40 ms per case: the destructor chains (0x005b5b60 node chain, +0x26d0/+0x54/+0x18/+0x14 teardowns) are cheap; sprintf was the whole cost. Coverage 4/5 (the sprintf block never runs) |
| byte 0 pinned `u8{=1}`, rest zero, no skip | 4/4 valid, full coverage 5/5 blocks 4/4 directions, about 50 ms marginal per case |

## The fix: narrow the leak-report table, drop the skip

One-line spec edit in the accepted source's GP4_IMPL:

```
sed -i 's/0x00b3d32c\*512\/1:u8{=0,1}/0x00b3d32c*4\/1:u8{=0,1}, 0x00b3d330*508\/1:u8{=0}/; s/; emu=skip:win32 EnterCriticalSection//' src/gp4/c/005b/005b5a60.cpp
```

Only the first four image-table bytes vary; the other 508 are pinned zero. This is realistic input, not
a cheat: the table marks images still loaded at shutdown and the sprintf is a leak report - a clean
shutdown unloads nearly everything, so a table with at most a few entries set is the normal case.
Both branch directions of 0x5b5a9c are covered across cases (about 2 ones per case on average), and
each case costs about as much as the all-zero measurement.

Evidence, full gate run of the copied candidate with exactly this edit (`verify`, worktree, 19.1 s total):

- lint PASS, build PASS, shape PASS tier A (J=1.0);
- **emu PASS 200/200 valid cases, coverage 5/5 blocks and 4/4 branch directions, no skip** - a full T1
  verdict, not pass-pending-runtime;
- the pre-existing unvaried-input warning (42 bytes: format-string text bytes and static tables) is
  unchanged from the accepted verdict.

## Sibling evidence: the other EnterCriticalSection skips

The same skip string appears on three more accepted-runtime functions. With critical sections modelled,
two of them pass full T1 with the skip simply deleted (verify of the untouched accepted source minus
the `; emu=skip:win32 EnterCriticalSection` suffix):

- `0x0046b280`: PASS 200/200, 8/8 blocks, 8/8 directions;
- `0x0046b310`: PASS 200/200, 3/3 blocks, 4/4 directions;
- `0x005d42c0` (`...+LeaveCriticalSection`): the skip is no longer needed for cost - emulation reaches
  the gate without timeouts - but coverage still misses `0x5d42e8:taken`. That is the known
  cursor/NUL input plus the accepted candidate's non-advancing cursor (lanea session 2026-12-19,
  "For the lead"): lane C strengthening plus the candidate fix, not a skip problem.

No other emu=skip reason is affected: PeekMessageA, TextOutA, GetPrivateProfileStringA,
WaitForSingleObject, GetFullPathNameA, timeEndPeriod remain unmodelled.

## For the lead

- Re-accept `0x005b5a60` as a no-model batch: apply the sed line above (or copy the edited GP4_IMPL
  spec) and `work try --accept`. Evidence here is a full T1 PASS in 19.1 s.
- `0x0046b280` and `0x0046b310`: same route - delete only the `; emu=skip:win32 EnterCriticalSection`
  suffix and re-accept; both verify PASS at T1 as-is.
- `0x005d42c0` stays on the lane-C strengthening path already documented; its skip can go once the
  cursor input and candidate fix land.
- The four scratch candidates used for these runs are untracked (`build/scratch/<addr>/cand.cpp` in
  the worktree) and identical to the accepted sources except for the spec edits above.

## Next

- Item 13 closes with the lead's re-accepts; the p6/p7 strengthen lists and the remaining item-24/25
  layout work are lane C.
- Open lane-A oracle items are exhausted in this pass; D7 (lifter evaluation) is the large item left.
