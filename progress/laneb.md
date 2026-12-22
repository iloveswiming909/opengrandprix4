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
