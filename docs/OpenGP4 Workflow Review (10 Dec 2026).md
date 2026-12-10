# OpenGP4 Workflow Review (10 Dec 2026)

Dec 10, 2026 · @Lee

## Summary

Phases 0-4 of the optimisation plan were built in three days (pull requests #14 to #64), but the decompilation itself barely moved. The ledger shows 5,942 accepted functions, about 40 more than on 7 December once the laptop's imported R5 work is set aside, with 2,165 left to do. The next step is to switch from building tooling to producing accepts. Cost per accept is now the problem: the one measured wave cost 45K tokens per accept. At the measured cost for each size, the remaining functions project to about 137M tokens, and 64% of that is in the 520 functions over 512 bytes.

What to change next, ranked by expected effect:

| ID | Change | Why |
| --- | --- | --- |
| N1 | A separate lane for functions over 512 bytes: straight to Opus, claimed only once every callee is accepted, verified on captured states first. Pilot an in-game Direct3D call-stream check for the renderer's COM-heavy functions | 520 functions, 71% of the remaining code bytes and about 88M of the 137M projected tokens. Sonnet accepted 2 of 7 such claims, at 168.7K tokens per accept |
| N2 | Count every token: the lead's as well as the workers', cached and uncached separately | The lead "can't see its own count", and the current measure is the share of a worker's final context, not what the usage limit charges. The trims cannot be judged without it |
| N3 | Freeze the gates and the lint for the length of a wave | 15% of the phase 3 wave's tokens went to four redos after the lint was tightened mid-wave |
| N4 | Make in-game runs unattended: a mounted disc image for the CD check, and sound off during capture runs | Captures crashed in the game's sound code in 5 of 6 runs, and every in-game step (captures, T2, M3) waits for the owner at the PC |
| N5 | Mine the public GP4 Memory Access repository, its patch database and its exe comparator, plus the open-source mod DLLs | The laptop recorded these lists as "not public"; they are on GitHub and Mediafire. Several mod DLLs patch the renderer, the largest region left |
| N6 | Generated `docs/STATE.md` of 3 KB or less, loaded by a SessionStart hook; history moved out of `HANDOFF.md` and `LAPTOP-TASKS.md` | Each session starts by reading 16-30 KB documents that grow with every session |
| N7 | A new, short laptop list: community mining, re-running its read-only type tools after each wave, and drafting models for the deferral blockers | The laptop's L0-L5 list is complete. Both machines draw on one Claude usage limit, so laptop sessions only pay when they cut worker tokens |
| N8 | Settle the 134 accepts that fail the wider liveness comparison (C6) by rule, family by family, not one at a time | Most of them sit behind one dispatcher, `0x531f9c`, whose 139 handlers keep every register |

## How the plan was implemented

Every change in the plan was built, and phases 0-4 passed their checks, except the M3 race (which needs the owner at the PC) and the scheduled nightly run, which had not yet run on its own. Phases 5 (standalone build) and 6 (readability pass) have not started.

| Change | State | Evidence in the repo | Gap left |
| --- | --- | --- | --- |
| C1 Verify on captured states | Built | Capture format 2, 33 capture sites, captures count toward coverage, layouts generated from headers (`gp4re/layout_gen.py`), call-site spec suggestions and `tools/nightly_probe.py`; 6 of 20 old deferrals accepted on re-try | Capture runs crash in sound code (`0x005ad79a`); every run needs a CD drive and the owner; derive times out on some parents |
| C2 Desktop computes, laptop judges | Done | One ledger on the desktop; the laptop's R5 rows imported (201 accepts, same verdicts on 19.44); fence cleared; laptop builds nothing | Nightly needs the PC on and logged in |
| C3 Shared types and names at accept | Built | 42 headers adopted, readability lint, cluster claim order, `gp4-layout` agent; names 61 -> 226 (120 confirmed) | 24 of the wave's 26 accepts still have `FUN_` names; 19 new and 18 changed laptop headers wait for re-adoption |
| C4 Boundaries | Done | Ghidra 12.2 as a second source, three-source reconciliation, 65 starts added, 48 false starts absorbed, 869 laptop actions applied | None open |
| C5 Slim protocol | Done | 8 KB worker core plus 9 modules, `cand.cpp` archived by `work try` | System prompt plus core is still 18.7% of a claim's context |
| C6 Caller liveness | Done | `gp4re/liveness.py`; the hook's restore set comes from it (440 entries); 3 of the 4 stack-flag deferrals now pass | 134 older accepts fail the wider comparison; no decision yet |
| C7 Incremental and nightly regress | Built | Per-function fingerprints, `regress --changed`, Windows task at 03:00 | The first scheduled run is 11 December; an extra run found 50 failures (13 new) |
| C8 Token-free automation | Built | Nightly regress, Ghidra re-export, overnight probe, twin script | Probe results are not yet feeding a wave |
| C9 Bulk names | Done for the high-payoff sources | GP4PP layouts (CarDynamicData: 290 confirmed fields across 570 functions), class and string names | The other community sources (see below) |

### Output and cost

| Measure | 7 Dec | 10 Dec |
| --- | --- | --- |
| Accepted (plus accepted-runtime) | 5,700 (307) | 5,942 (320) |
| To do | 2,394 | 2,165 |
| Deferred | 119 | 138 |
| Names | 61 | 226 |
| Shared types adopted | 0 | 42 |

The phase 3 wave measured tokens by size for the first time. Two Sonnet waves before it, on functions of 48 bytes or less, cost 9.6K (laptop) and 16.0K (desktop) per accept.

| Size | Claims | Accepts | Tokens per accept |
| --- | --- | --- | --- |
| 49-128 bytes | 6 | 5 | 21.8K |
| 129-256 bytes | 21 | 18 | 29.7K |
| 257-512 bytes | 7 | 4 | 47.3K |
| over 512 bytes | 7 | 2 | 168.7K |

Where a claim's context went: callee bodies from `work show` 21.5%, system prompt and protocol core 18.7%, tool-call overhead 9.5%, protocol modules 8.5%, attempts 7.0%, type headers 6.1%, gate output 5.3%. Phase 4 trimmed the first, fourth and sixth of these (callee contracts, modules once per session, a per-function type slice) and expects 37-40K per accept; no wave has measured it yet.

## Improvements to what was built

The tooling is sound; the gains now come from how waves are run and measured. The largest by far is treating big functions as their own lane.

### Where the remaining tokens go (N1)

The projection below uses the counts in `progress/functions.tsv` and `progress/ledger.txt`, priced at the phase 3 wave's measured cost per accept (16.0K for the smallest band, from the earlier waves). The over-512 cost rests on 2 accepts, so treat it as an order of magnitude. Thief3's Opus band, 97-205K per match, is the same order.

| Size | To do | Of which R2 renderer | Code bytes | Cost per accept | Projected tokens |
| --- | --- | --- | --- | --- | --- |
| 0-48 bytes | 202 | 89 | 5K | 16.0K | 3.2M |
| 49-128 bytes | 413 | 163 | 38K | 21.8K | 9.0M |
| 129-256 bytes | 658 | 325 | 120K | 29.7K | 19.5M |
| 257-512 bytes | 372 | 224 | 131K | 47.3K | 17.6M |
| over 512 bytes | 520 | 409 | 707K | 168.7K | 87.7M |
| **All** | **2,165** | **1,210** | **1,001K** |  | **137M** |

The big-function lane:

1. **Opus first.** A Sonnet attempt that fails its cap is paid for and then repeated on Opus. Over 512 bytes, Sonnet's accept rate was 2 of 7.
2. **Callees first.** Claim a big function only when every callee is accepted, so the packet carries callee contracts instead of bodies (callee bodies were 21.5% of context).
3. **Captured states before hand-written specs.** Run the big lane on functions that the capture sites reach, and write specs only for the paths the recordings miss.
4. **A Direct3D call-stream gate for the renderer (pilot).** The renderer is 409 of the 520 big functions and needs COM models in the emulator. In game, record every `IDirect3DDevice8` call and its arguments for a fixed replay, with the original function and then the reconstruction. An identical call stream is behavioural evidence without a COM model. Try it on 10 renderer functions before deciding.
5. **A cap per claim.** Set a token budget per claim by band, and defer with notes when it is reached, so one function cannot spend 300K.

### Wave mechanics

- **Measure what the limit charges (N2).** Record each worker's input, output, cache-read and cache-write tokens, and the lead's, in the wave's session note. "Share of final context" overstates cached prefix reads and leaves the lead out.
- **Freeze gates and lint during a wave (N3).** Rule changes land at checkpoints only, like prompt changes do now; a rule found mid-wave goes into a list for the next checkpoint.
- **Amortise the prefix.** The system prompt and core are 18.7% of each claim at `COUNT 1`. For the bands up to 256 bytes, try `COUNT 3`, so one worker's cached prefix serves three claims, and compare tokens per accept.
- **Shorter gate output.** Gate output is 5.3% and tool-call overhead 9.5%: have `work try` print only the first failing case and the first differing register or byte, with the rest in a file.
- **Names at accept.** 24 of 26 wave accepts stayed `FUN_`. Let the worker propose a provisional name with its evidence in its JSON summary, and let the lead approve them in batches at the sweep.

### In-game automation (N4)

- **CD check.** Windows can mount a disc image of the owner's GP4 CD as a drive letter, so `0x004d17c0` finds `sound\PC\tk1.st1` without the disc in a drive. It stays the owner's own copy.
- **Sound crash.** The crash is a use-after-clear in the game's DirectSound code, and it follows the snapshot cost. Run capture sessions with sound turned off in the game's options, and keep a separate short run with sound on for the sound functions.
- With both, captures and the M3 race can run from the nightly task, and the owner is needed only when a run fails.

### Decisions and documents

- **The 134 liveness failures (N8).** Group them by the dispatcher or caller that makes the register live, and decide per group: widen the caller's contract, requeue the group, or keep with a note.
- **Smaller session starts (N6).** Today a lead reads `HANDOFF.md` (16 KB), `AGENTS.md`, `WORKLOAD.md` and a 31 KB session note; the laptop re-reads a 28 KB task file that grows by a status block each session. A tool writes `docs/STATE.md` (counts, open decisions, next step) and a SessionStart hook prints it. History moves to an archive file that nobody reads at start.
- **Fewer owner questions.** The laptop logged 13 rounds of owner answers in two days. Each machine applies its written rules and records the call; the owner reviews a weekly list and is asked directly only when a step cannot be undone.

## Desktop and laptop split from here

The split of 8 December stands: the desktop computes and the laptop judges. What changes is the laptop's work list (N7), and one rule that governs it: both machines draw on the same Claude usage limit. A laptop session is worth running only when its output saves workers more tokens than the session costs.

&#91;embedded content: machine split from 10 Dec · desktop produces, laptop supplies\]

The desktop does all building, verifying and in-game work, and is the only machine running workers. The laptop sends names, types and drafts by pull request, which the desktop adopts at checkpoints.

### Desktop

- Lead sessions kept short: start from `docs/STATE.md`, launch, sweep, checkpoint (N6).
- Sonnet waves for functions up to 512 bytes, with rules frozen for the wave (N3) and `COUNT 3` tried on the small bands.
- The big-function lane (N1), and the 10-function pilot of the Direct3D call-stream gate.
- Nightly: regress, probe, Ghidra re-export, and captures and M3 once in-game runs are unattended (N4).
- Adopting the laptop's 19 new and 18 changed headers at the next checkpoint.

### Laptop (new list L6-L9)

- **L6 Community mining (N5).** Clone GP4 Memory Access and Folder Extender, fetch the patch database, collect `patch.ini` and `.g3p` files from mods, and diff modded exes. Map every patch site to its function and write `docs/names/proposed-community.tsv` rows with the source as evidence. Scripted; a model only reads mod readmes.
- **L7 Type stewardship after each desktop wave.** Run the standing read-only tools (`laptop_field_usage.py --groups`, `laptop_trace_bases.py`, the generators, `laptop_adoption.py`, `laptop_readopt.py`) and open one pull request. Mostly no model tokens.
- **L8 Blocker models.** From the deferral notes, draft the models and layouts that block several functions each: the wall clock (`GetSystemTimeAsFileTime`), DirectSound enumeration and `IKsPropertySet`, DirectSound `Lock`, and the font manager at `0xb2ec28`. The desktop tests and adopts them.
- **L9 Phase 6 lists.** For each of the 90 older accepts that break today's readability rules, list the exact substitutions (type, field and name) from the adoption lists, so the desktop's rewrite is mechanical.
- **Session rules.** A laptop session runs only when an item above is pending. Status goes in the session note, not as a new block in `LAPTOP-TASKS.md`.

## Community sources revisited

GP4PP paid off because it describes this exact build: its addresses and struct layouts became 290 confirmed `CarDynamicData` fields used by 570 functions, the `TrackSector` layout, and 160 flag enumerators. The best next sources share that property: code or data written for GP4 1.02 itself. The laptop recorded the other mod tools' address lists as not public, but the largest of them now is public.

### What worked

| Source | Yield |
| --- | --- |
| [GP4PP](https://github.com/Oggo87/GP4PP) (Oggo87, MIT) | `CarDynamicData` (0x41c bytes) and `TrackSector` (0x160) layouts, `GP4PPFlags.h`, 67 names |
| Strings and vtables in `GP4.exe` | 39 string-backed names, 92 class names, 61 shared headers |
| [gp4nocd](https://github.com/Lassii-/gp4nocd) (targets this build's SHA1) | 2 names around the CD check |

### Next sources, by expected yield

| Source | What it holds | How to use it | Yield |
| --- | --- | --- | --- |
| [GP4 Memory Access](https://github.com/Carlgpgames/GP4-Memory-Access-Public) (Carl\_gpgames, Zaz, Öggo), public on GitHub, v1.0.1 | An in-memory patcher that reads Physics Editor `.g3p` files and CSM `patch.ini` files, and an "Exe Comparator" that writes a CSV of every byte difference between two exes | Every patch site, from its own database and any mod's `patch.ini` or `.g3p`, falls inside a function: map each to its function and record the patch's description as naming evidence | High |
| [The GP4 Memory Access patch database](https://grandprixgames.org/read.php?4%2C1174011%2C1174011=) (download linked from the release thread) | "Known patches and tweaks" collected by Carl\_gpgames, each an address and bytes with a description | Same method; one script, no model tokens | High |
| Modded `GP4.exe` files from 20 years of mods | Each hex-edited exe is a set of labelled patches | Run the Exe Comparator, or a 20-line Python diff, against the original; label each site from the mod's readme | Medium |
| [GP4 Folder Extender](https://github.com/Carlgpgames/GP4-Folder-Extender) (open-source C++ DLL for GP4 1.02) | Patches the game's file and WAD loading so loose files load before WADs | Its hook addresses name the file-loading functions in R3 and R5 | Medium |
| [Öggo's Dev Corner](https://www.grandprixgames.org/read.php?4%2C1174064%2C1180904=): all projects open source on GitHub (GP4++ 2.2.2, Feb 2026) | Individual meshes and textures, hi-res pit crews, LOD handling | These DLLs patch mesh and texture loading, which is renderer code (R2, 1,210 functions left) | Medium-high for R2 |
| GP4 Physics Editor (Aubrey Windle) `.g3p` files | Named physics values at fixed addresses | Names for the physics constants the simulation reads | Medium |
| [GPxPatch issue tracker](https://bitbucket.org/sdidit/usr/issues/214/damage-model-modification) (René Smit) | René Smit's answers on game internals, such as which damage values GP4 only bit-tests | Read once for evidence about specific fields | Low-medium |
| [GP4Builder .dat structure](https://f1virtual.blogspot.com/2011/05/step-by-step-understanding-dat-file.html) | Track sectors, pitlane sectors, CC line, cameras, GP4Info, magic data | Types for R3's track loader beyond `TrackSector` | Medium |

All of these come from an active community: GP4++ was updated in February 2026, and GP4 Memory Access mods shipped in December 2025. A short, polite request to Carl\_gpgames, Öggo and René Smit for their private address notes could be worth more than any of the above. The answer is likely to depend on how the project presents itself, which ties into the publishing decision already open for the owner.

## Claude skills and tooling

No published skill beats what the repo already has for its core loop. The public decompilation skills target byte matching, and the Ghidra skills duplicate the existing Ghidra 12.2 pipeline. The useful gains are a few ideas to borrow and some Claude Code settings the repo doesn't use yet.

| Item | What it offers | Verdict |
| --- | --- | --- |
| [Ketbome/decomp-skills](https://github.com/Ketbome/decomp-skills) | A matching-decomp skill, worker, forensics and runner subagents, a SessionStart hook that loads project state, `dk next --untried`, and recovery after interruptions | Borrow two ideas: the SessionStart state hook (N6), and a claim filter that skips anything already tried, so workers need not read long notes. Skip the byte-matching loop |
| [decomp.anything](https://github.com/LeonardoLimaMH/decomp.anything_New) and [Function\_2\_C\_Decompiler](https://github.com/FlyPhantomFly/Function_2_C_Decompiler) plugins | Matching toolchains for Windows PE and N64, with a "decompile" skill | Not applicable (byte matching). One idea to borrow: "autopilot" free matches before agents spend, which the twin script already does; extend it to captured-state replays |
| Ghidra skills ([mitsuhiko/agent-stuff](https://github.com/mitsuhiko/agent-stuff), Trail of Bits `ghidra-headless`) | Headless Ghidra recipes | No gain: `gp4re` already exports Ghidra pseudocode into every packet |
| A Ghidra MCP server | Live Ghidra queries as tools | Avoid for workers: MCP tool descriptions sit in every prompt prefix, so they cost tokens even when unused ([FlowPlan](https://arxiv.org/pdf/2611.13241)). `python -m gp4re show` costs nothing until called |
| Subagent `skills:` preloading | The full text of named skills is injected at startup | Keep `work show`'s module injection: it picks modules from the function's own facts, which is deterministic. Preloading would bring back always-loaded text |
| `--max-turns`, `--max-budget-usd` | Hard stops for unattended runs | Use them on any scripted run, such as the nightly probe if it ever calls a model |
| `--output-format json` | Reports usage and cost per run | The simplest way to get N2's numbers for scripted runs |
| `--exclude-dynamic-system-prompt-sections` | Moves per-machine context out of the system prompt so the prompt cache is reused | Useful if workers are ever launched by script |
| [The advisor tool](https://code.claude.com/docs/en/advisor) (`--advisor opus`) | A Sonnet worker consults Opus at key moments instead of handing the whole function over | Cheaper than full escalation in principle (Opus escalations cost 102K per accept). The docs list it as experimental and tied to the Anthropic API and two cloud platforms, so check it works on the owner's subscription before planning on it |
| Headless `claude -p` workers in a script loop | The loop Chris Lewis runs for Snowboard Kids 2 | Keep the repo's rule against it for workers: Thief3 measured about 2M input tokens per match headless, against 12.6K to start a sub-agent. A small, measured trial is reasonable only if the lead's own tokens turn out to be large (N2) |

The repo's own pieces are worth turning into project skills for the humans and the lead, not the workers. Good candidates are the checkpoint procedure, the re-adoption steps and the in-game run checklist: each is a fixed procedure that today lives in long documents.

## Token efficiency compared with other decompilations

On small and mid-size functions, GP4's cost per accept is already at or below the agent decompilations that publish numbers. The gap is in big functions and in what goes unmeasured, the same two places where the other projects spent most of their effort.

| Project | Setup | Cost reported | Lesson for GP4 |
| --- | --- | --- | --- |
| GP4 (this repo) | Sonnet sub-agents, Opus escalation, behavioural gate | 9.6-16.0K per accept up to 48 bytes; 21.8-47.3K up to 512 bytes; 168.7K over 512 | The small bands are cheap; the big band and the uncounted lead are where to look |
| Thief3 (from `docs/RESEARCH.md`) | Sub-agent swarm, byte matching | 20-36K priced tokens per match (head band), 71-105K (main), 97-205K (Opus big band) | GP4's mid bands cost about half of Thief3's, helped by not needing bytes to match |
| [First-person shooter swarm](https://momo5502.com/posts/2026-10-09-game-decompilation/) | Up to 15 or 16 Claude Code and Codex agents for about three months | 600-700 billion tokens; 99% of functions present, 83% byte-exact | They stopped matching the last 17% because more tokens no longer improved the result. An objective pass/fail let cheaper models work, and decompiled functions were dropped from context |
| [Snowboard Kids 2](https://blog.chrislewis.au/the-unexpected-effectiveness-of-one-shot-decompilation-with-claude/) (Chris Lewis) | One headless Claude run per function, picked by a scorer | No token numbers; progress rose from about 25% to 45% in two weeks after moving to Claude Code and Opus 4.5 | The scorer picks the easiest function, attempts are capped at about ten, failures go to a "difficult" list, and tooling that refuses bad output works better than prompt rules |
| [Function\_2\_C\_Decompiler](https://github.com/FlyPhantomFly/Function_2_C_Decompiler) | Per-function matching loop | About 8 US cents for a small function on Claude Code | Big functions take many more attempts, and cheaper models get stuck on them |

What GP4 already does that these projects recommend: easiest first, callee contracts instead of callee bodies, an objective gate, a cap on attempts, and twin copies retried by script before any model runs. What it doesn't do yet: count every token (N2), cap tokens per claim as well as attempts (N1), keep rules still during a wave (N3), and send big functions straight to the strongest model (N1).

## Sources

Repository `iloveswiming909/opengrandprix4`, `main` at `511b6ec` (merge of PR #64, 10 December 2026): `docs/HANDOFF.md`, `docs/SESSION-2026-12-10-desktop.md` (P9, Q4), `docs/laptop/CLOSING.md`, `docs/LAPTOP-TASKS.md`, `docs/RESEARCH.md`, `docs/WORKLOAD.md`, `prompts/lead.md`, `.claude/agents/gp4-worker.md`, `tools/laptop_names_community.py`, `progress/functions.tsv`, `progress/ledger.txt`. The size-band counts were computed from the last two.

Decompilation projects and tooling:

- [500+ billion tokens later: AI agents decompile a first-person shooter](https://momo5502.com/posts/2026-10-09-game-decompilation/) and [a summary on daily.dev](https://daily.dev/posts/500b-tokens-later-letting-ai-agents-decompile-a-first-person-shooter-uuu06znct)
- [The unexpected effectiveness of one-shot decompilation with Claude](https://blog.chrislewis.au/the-unexpected-effectiveness-of-one-shot-decompilation-with-claude/) (Chris Lewis) and [Simon Willison's summary](https://simonwillison.net/2025/Dec/6/one-shot-decompilation/)
- [Ketbome/decomp-skills](https://github.com/Ketbome/decomp-skills)
- [decomp.anything](https://github.com/LeonardoLimaMH/decomp.anything_New)
- [Function\_2\_C\_Decompiler](https://github.com/FlyPhantomFly/Function_2_C_Decompiler)
- [FlowPlan: reducing the token cost of coding agents](https://arxiv.org/pdf/2611.13241)
- [mitsuhiko/agent-stuff Ghidra skill](https://github.com/mitsuhiko/agent-stuff)

Claude Code documentation:

- [Advisor tool](https://code.claude.com/docs/en/advisor)
- [CLI reference](https://code.claude.com/docs/en/cli-reference) (`--advisor`, `--max-turns`, `--exclude-dynamic-system-prompt-sections`)
- [Run Claude Code programmatically](https://code.claude.com/docs/en/headless) (`--output-format json`)
- [Create custom subagents](https://code.claude.com/docs/en/sub-agents) (`skills:` preloading)

GP4 community:

- [GP4 Memory Access (public repository and releases)](https://github.com/Carlgpgames/GP4-Memory-Access-Public/releases) and [its release thread with the patch database](https://grandprixgames.org/read.php?4%2C1174011%2C1174011=)
- [GP4 Folder Extender](https://github.com/Carlgpgames/GP4-Folder-Extender)
- [Öggo's Dev Corner](https://www.grandprixgames.org/read.php?4%2C1174064%2C1180904=)
- [GP4 editors and tools list](https://fongugp4.blogspot.com/p/gp4-editors-tools.html)
- [GPxPatch issue tracker](https://bitbucket.org/sdidit/usr/issues/214/damage-model-modification)
- [GP4 .dat track file structure](https://f1virtual.blogspot.com/2011/05/step-by-step-understanding-dat-file.html)

The first-person shooter post could not be opened directly (it redirects in a loop), so its details come from search results and the daily.dev summary.
