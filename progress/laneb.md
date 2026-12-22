# Lane B measures

Copied from `tools/laneb_driver.py --report` (`build/laneb/report.md`) at each checkpoint. Accept rate counts
only workers that returned a summary; "no summary" is mostly launches that hit a rate limit at once.

## 2026-12-22 (checkpoint p9; driver.jsonl, 759 workers, dv081 to oc854)

Pool: OpenCode held the lease (`state/laneb-pool.json`) from 00:56 to the driver's exit at 11:32; Devin was out
00:24-01:02 on its rate limit. No pool holds it while the driver is stopped.

| Model | Workers | Accepted | Deferred | No summary | Worker-hours | Accepts per worker-hour | Accept rate |
|---|---|---|---|---|---|---|---|
| swe (Devin) | 652 | 51 | 24 | 574 | 61.5 | 0.8 | 68% |
| opencode/muse-ember-1.1-free | 19 | 15 | 0 | 2 | 2.2 | 6.8 | 100% |
| opencode/deepseek-v4.1-flash-free | 25 | 14 | 2 | 5 | 8.2 | 1.7 | 88% |
| opencode/subq-savant-1.4-free | 15 | 12 | 0 | 2 | 2.4 | 5.0 | 100% |
| opencode/hy4-flash-free | 6 | 2 | 1 | 2 | 2.1 | 1.0 | 67% |
| swe-2-1-max (Devin) | 16 | 1 | 12 | 3 | 3.5 | 0.3 | 8% |
| opencode/flint-v1.1-free | 5 | 0 | 2 | 2 | 2.0 | 0.0 | 0% |
| opencode/mimo-v2.6-flash-free | 4 | 0 | 0 | 3 | 2.0 | 0.0 | - |
| cerebras/inkling-2-small | 13 | 0 | 0 | 13 | 0.1 | 0.0 | - |
| openrouter/z-ai/glm-5.3:free | 4 | 0 | 0 | 4 | 0.0 | 0.0 | - |

By band and pass: the D11 table in `build/laneb/report.md` (OpenCode's mid-ready band: 39 accepted of 42 summaries).

## 2026-12-22 evening: Claude Sonnet fill workers (checkpoint p9c; cc963-cc1014)

The driver's `--claude-fill` workers (Sonnet, `gp4-worker` agent with its guard hook) share the owner's Claude plan
limit with the lead. Counts from `build/laneb/driver.jsonl` (backend `claude`), tokens from each worker's
stream-json result record (`build/laneb/logs/cc*.log`).

| Workers | Accepted | Deferred | No summary | Worker-hours | Accepts per worker-hour | Accept rate |
|---|---|---|---|---|---|---|
| 34 (+1 fence check) | 26 | 8 | 0 | 2.1 | 12.5 | 76% |

By band: big-ready 9 accepted / 4 deferred (69%), mid-ready 15 / 3 (83%), small-ready 2 / 0, recover 0 / 1.

Tokens (35 runs, fence included): input 664, output 352,908, cache read 11,704,737, cache write 1,528,600;
**13.59M in all, about 523K per accept** (output about 13.6K, cache write 58.8K per accept). List price as the
API would charge: $10.81, about $0.42 per accept (no charge on the plan; the plan limit is what is spent).

Their 8 deferrals, read by the lead: 0x00473b20 requeued for the free ladder (cap reached with the spec fixed but
untried); the other 7 wait on lead waivers (0x004b22c0, 0x00471b00 dead blocks with proofs), a model
(0x0046c8e0 CRT rand state, 0x00483660 GetTimeZoneInformation, 0x004abc00 adapter identifier) or a layout
(0x00487860 car-part graph, 0x0044f0a0 capacity/pointer tie): no Opus retry for them.
