# Model options for lane B: free, cheap and Claude (22 December 2026)

Question: which free or cheap models can keep the driver's workers busy, and how should the Claude reset and
holiday promotion be used?

## 1. What one accepted function costs here

Measured from `build/laneb/opencode.db`, 22 December, 45 accepts, failed and cut-off workers included:

| Per accepted function | Amount |
|---|---|
| Model requests | 33 (13-17 in a worker that succeeds on the main models) |
| New input tokens | 151K |
| Cached input tokens | 1.55M |
| Output tokens | 54K |

- "Cost per accept" below is these amounts at list prices, so it assumes caching works as well as it did here.
- The sample is mostly functions of 512 bytes or less. Larger ones will cost more.
- Work left: 1,343 todo (711 up to 256 bytes, 260 up to 512, 198 up to 1,024, 174 larger) and 254 deferred.

## 2. Free options

Score: points of 100 on [aicodingdaily.com](https://aicodingdaily.com/leaderboard) (21 December), general coding, not
decompilation. "Not verified" means only third-party pages say so.

### Usable from OpenCode

| Option | Best models (score) | Limit | Verdict |
|---|---|---|---|
| OpenCode free models | DeepSeek V4.1 Flash (84.9), Muse Ember 1.1 (83.0) | Unpublished [daily limit](https://opencode.ai/console/go). Here: five models share about 750 requests, back around midnight UTC (seen on two days) | Keep first. 23 of our 45 accepts |
| SubQ Savant 1.4 in OpenCode | SubQ (80.1) | [Its own daily limit](https://opencode.ai/docs/zen); about 400 requests seen | Keep. 16 accepts |
| OpenRouter `:free`, no purchase | GLM 5.3 (72.4), INTELLECT-4, Particle-1, Flint 1.1, Nemotron 3 Ultra | [50 requests a day, 20 a minute](https://openrouter.ai/docs/api_reference/limits.md) | Too small: about 1-2 functions a day |
| OpenRouter `:free`, after buying 10 credits | same | 1,000 a day, 20 a minute, set by all-time purchases | Section 3 |
| NVIDIA build.nvidia.com | Kimi K3.1 Pro (84.3), Step 5 preview (81.9), GLM 5.3 Flash (64.4), all in its live model list on 22 December | About 40 requests a minute, not verified; [users report many refusals and hidden daily caps](https://forums.developer.nvidia.com/t/suggestion-lower-rate-limits-but-make-models-actually-work/382540) | **Best new free option to test.** For evaluation, not production |
| Google Gemini API key | Gemini 3.8 Flash (not scored), Flash-Lite | About 20 and 500 requests a day, not verified; the account's own page decides | Small extra. In the UK [the paid data terms apply to the free quota](https://aistudio.google.com/docs/terms) |
| GitHub Copilot Student | GitHub picks the model | [Allowance not published](https://docs.github.com/en/copilot/concepts/billing-and-usage/individuals/billing) (third parties: 200 credits = $2) | Not for the driver. Needs [OpenCode 2.2.7+](https://github.com/anomalyco/opencode/issues/34644); we run 1.19.6 |
| Groq | GPT-OSS 120B, Qwen 3.8 27B | [8K tokens a minute](https://console.groq.com/docs/rate-limits) | Unusable: a worker's first request is about 14K |
| Cerebras trial | Qwen 3.8 27B, Inkling 2 | $5 credit; cached input at full price | 27 workers, no accepts. Cause found: Qwen thought until its reply limit; it answers with thinking off. Even so the credit is a handful of functions |
| Mistral free plan | Mistral 5 Flash (83.1) | [Vibe only](https://mistral.ai/pricing), "limited coding sessions"; API reported closed to free keys | Not from OpenCode. Good model, but needs its own launcher and fence |

### Free API keys for OpenCode, in the order to try them

Limits are from [this list](https://mvalentsev.github.io/awesome-free-ai-coding/) and [this one](https://freeinference.dev/) (14-22 December) unless linked above; none was confirmed on the provider's own page.
One accepted function uses about 33 requests and 1.7M tokens, most of them cached.

| Provider | Models | Free limit | Catch |
|---|---|---|---|
| NVIDIA | Kimi K3.1 Pro, Step 5 preview, GLM 5.3 Flash | about 40 requests a minute | phone check; some new keys get 404 errors |
| OpenRouter | GLM 5.3, Particle-1, INTELLECT-4 | 50 a day (1,000 after $10) | one provider per model |
| AIHubMix | GLM 5.4, 5.3; MiniMax M3 | 100-500 requests and 1M tokens a day per model | promotion; data terms not stated |
| ModelScope | DeepSeek V4.1 Flash, Kimi K3.1 Pro, Step 5 | 30 a minute, about 250 credits a day | Alibaba Cloud real-name check |
| Experiential Labs | GPT-6 Luna, DeepSeek V4.1 Flash | 1M tokens a day | $1 card check; prompts are stored |
| FreeInference (Harvard) | GLM 5.3 Flash, DeepSeek V4 Flash | varies | prompts may be logged for research |
| Token Harbor | DeepSeek V4.1 Flash | unpublished weekly amount | must agree to share data |
| Alibaba Model Studio | DeepSeek, Qwen, GLM | 1M tokens once per model | bills you afterwards unless "Free Quota Only" is on |
| Google AI Studio | Gemini 3.8 Flash, Flash-Lite | about 20 and 500 a day | small |
| Z.ai | GLM 4.7 Flash, 4.5 Flash | unpublished | old, weak models |
| Groq | Qwen 3.8 27B, GPT-OSS 120B | 8K tokens a minute | too small for one request |

### Outside OpenCode

| Option | Verdict |
|---|---|
| Mistral Vibe CLI (free account) | Possible: [headless mode](https://docs.mistral.ai/vibe/code/cli/work-with-cli), [hooks that can block a tool call](https://docs.mistral.ai/vibe/code/cli/hooks), Windows works but is not a main platform. The monthly allowance is [unpublished](https://docs.mistral.ai/admin/billing-usage/usage-limits); [one tester found none for the default model](https://nachtigall.dev/en/writing/mistral-vibe-devex-audit). Measure it by hand before writing a backend |
| Devin SWE (have it) | Keep as the stand-in; own cap of 51 launches a day |
| Google AI Plus (have it) | Works in Antigravity, not Gemini CLI. One user [used up a week's quota in 25 minutes](https://discuss.ai.google.dev/t/google-ai-plus-entire-weekly-antigravity-quota-exhausted-in-just-25-minutes/208923). OpenCode's Google login is for [AI Ultra](https://opencode.ai/docs/providers). Use by hand only |
| Azure for Students | [$100 credit, no card](https://creditforstartups.com/students/azure-for-students). Its catalogue has DeepSeek; whether the credit and quota cover it is not verified. The largest possible free prize: worth one attempt |
| AWS new account | Up to $200 credit; use on third-party Bedrock models not verified |
| Freepi, Freebuff, Token Harbor and similar | Avoid: they keep, share or sell what is sent |

UK student note: university students can get [Google AI Plus free for 12 months](https://www.getaiperks.com/en/ai/ai-student-discounts-uk)
if redeemed by 31 December 2026 (third-party source). No UK student offer was found for ChatGPT, Claude or Cursor.

## 3. Is the $10 OpenRouter purchase worth it?

- The owner's reading is right: 10 credits bought raises the free limit from 50 to 1,000 requests a day. It counts
  all-time purchases, so the credit can then be spent. Cost: [$10.80 by card](https://openrouter.ai/docs/faq).
- 1,000 requests is 30-60 functions a day at our rates, if the models deliver.
- The doubt is the models. Of six GLM 5.3 workers, five were stopped by the provider's own limit (Decart), four of them after
  one or two requests; credit does not change that. The one Nemotron 3 Ultra worker was stopped by the 50-a-day limit.
- INTELLECT-4, Particle-1 (built on DeepSeek V4.1 Flash) and Flint are untested on OpenRouter. The free 50 requests are enough to
  test two of them after midnight UTC, before paying.

If the credit is then spent on a paid model ([OpenRouter prices](https://openrouter.ai/api/v1/models), 22 December, $ per million tokens):

| Model | Score | Input / output / cached | Cost per accept | Functions for $10 |
|---|---|---|---|---|
| **Muse Ember 1.1** | 83.0 | 0.07 / 0.35 / 0.002 | $0.032 | about 310 |
| Hy4 Flash | 69.2 | 0.07 / 0.28 / 0.003 | $0.030 | about 330, but weaker here (2 of 9) |
| DeepSeek V4.1 Flash 1214 | 84.9 | 0.15 / 0.60 / 0.003 | $0.059 | about 170 |
| GPT-6 Luna | 80.8 | 0.10 / 0.50 / 0.01 | $0.057 | about 175 |
| DeepSeek V4 Pro 0813 | 65.9 | 0.66 / 1.98 / 0.022 | $0.24 | about 40 |

Muse Ember 1.1 is the pick: 15 accepts from 19 workers in the first run, none deferred. DeepSeek Pro is worse and dearer.

## 4. Cheap paid plans, one month

| Plan | Price | What it gives | Verdict |
|---|---|---|---|
| **OpenCode Go** | [$10 + VAT](https://opencode.ai/console/go) | $100 of DeepSeek V4.1 Flash 1214 **or** $60 of Muse Ember 1.1 a month (one shared allowance); 20% per 5 hours, 50% per week | **Outstanding** |
| OpenRouter credit | $10.80 | about 310 functions on Muse Ember, plus 1,000 free requests a day from then on | Good second buy |
| ChatGPT Plus | $20 | [Codex](https://learn.chatgpt.com/docs/pricing); OpenCode [accepts the login](https://opencode.ai/docs/providers). GPT-6.3 Astra low (89.0) used 4% of a week for 20 test prompts | For hard functions, not bulk |
| GLM Coding Plan Lite | [$18](https://docs.z.ai/devpack/overview) | GLM 5.4, 5.3, 5.3 Flash (64-72) | No: weaker and dearer |
| Kimi Plus, MiniMax Go | about $19, $22 (third-party) | unpublished limits | No |

Go, worked through: $100 at $0.059 is about 1,700 functions; at DeepSeek's undiscounted price ($0.118 each) about 850. One user's
[measurement](https://wokey.ai/opencode-go-limits) of about 520M tokens per 5 hours fits the higher figure (about 300 functions). The to-do list is
1,343, so one month could cover much of it. Then the PC is the limit, not the models.
Limits have changed before, so check the page on the day. [Refunds](https://opencode.ai/console/go): within 14 days, in proportion, if half or less is used.

## 5. Claude until 3 January

Facts from [Anthropic's page](https://support.claude.com/en/articles/19096155-holiday-2026-usage-promotion):

- Usage counts half towards the 5-hour and weekly limits until 4 January 00:00 UK time.
- The one-time reset clears both limits. It must be used by 25 December 07:59 UK time. Normal reset times do not move.
- Neither applies to usage credits ("extra usage"), which are billed at API rates.

| When | Do |
|---|---|
| Now | Use the last 10% |
| As soon as the week is nearly used up, today or early tomorrow | Use the reset. It restores what has been used, so it is worth most near 100%, and every hour of delay leaves less time to use the refill |
| Until Thursday 24 December 15:00 | Use the refilled week. The 5-hour limit may stop it being used up |
| Thursday 15:00 | Normal reset: a full week, at double value |
| Thursday 31 December 15:00 | Another full week, at double value until 4 January 00:00 |

Keeping the reset until after Thursday 15:00 wastes most of it: only 17 hours are left to use up a new week first.

Cost at API prices, from this project's own waves: Sonnet about $0.28 a function (139.5K priced tokens), Opus about $0.68
(169.7K). So paid extra usage costs 5-20 times what Muse Ember or DeepSeek do. Do not buy it for workers.

Best use of included Claude usage: the 254 deferrals, the 372 functions over 512 bytes, engineering, and the naming and
structure pass. Leave functions up to 512 bytes to the cheap models.

`claude -p` with a plan login [draws on the plan's limits](https://support.claude.com/en/articles/17154008), so the driver could run it as a third pool. Claude logins may not
be [routed through other tools](https://code.claude.com/docs/en/legal-and-compliance); the unmodified Claude Code program is fine.

## 6. How the driver should use them

| Order | Pool | Work |
|---|---|---|
| 1 | OpenCode free models, from midnight UTC | up to 512 bytes |
| 2 | SubQ; NVIDIA and OpenRouter free models if tests pass | up to 512 bytes |
| 3 | OpenCode Go: DeepSeek V4.1 Flash, Muse Ember | everything the free models cannot reach |
| 4 | Devin SWE | second pass; stand-in |
| 5 | Claude (`claude -p`), until 4 January | deferrals and large functions |
| 6 | OpenRouter paid Muse Ember, with a daily spending cap | only when Go is used up |

Driver changes needed:

1. Paid tier: used only when no free model can take a worker, with a daily cap read from `opencode.db`.
2. Let a provider have more than one worker (OpenRouter and NVIDIA are held to one now).
3. A `claude` backend: own fence check, a worker cap, and a stop at a chosen share of the weekly limit.
4. Move the nightly regress away from 03:00 UTC, or let a few workers run beside it: the free allowance returns at midnight
   and the regress stops new workers three hours later.
5. Cerebras: done (Qwen without thinking, pull request #193). Nothing to renew when the credit ends.

## 7. Not settled

- NVIDIA and the untested OpenRouter models: need a real run on a few functions.
- Azure and AWS student or new-account credit: whether it pays for DeepSeek.
- The midnight UTC return of the free allowance: seen on two days only.
- Free-tier limits from third-party pages (Gemini, NVIDIA, Copilot Student).
