# First session on the Linux laptop: findings

Date: 2026-12-06. Machine: Linux Mint 22.3, 4 cores, about 3 GB RAM, 206 GB free disk.
Branch: `linux/msvc-wine`. Starting point: `main` at `fea8e57`, working tree clean.

> Update: the ledger was later seeded from `progress/ledger.txt` (open items 1 and 2 are
> done) and regress was run in part. See `docs/SESSION-2026-12-06-linux.md`.

This records what was run in the first session after the repository was moved to the
Linux laptop (see `docs/WORKLOAD.md` section 7), what each step found, and what is
still open.

## Summary

- The Python side of the pipeline (analysis, ledger, emulator modules) works on Linux
  as it is.
- **The local ledger started empty.** `state/` and `build/` are gitignored, so the
  database with 5,669 verified functions, names, goals and the lead's repairs stayed
  on the old machine. A fresh `analyze` rebuilt the function list, but it marks every
  function "todo", including the 5,975 that have accepted source files in `src/`.
- 81 function starts the old ledger had worked on were missing from the fresh
  analysis. They were found from the committed `progress/ledger.txt` and re-added
  with `tools/add_starts.py`. Every accepted `.cpp` now has a function row again.
- `gp4re/msvc.py` now supports msvc-wine on Linux. Toolchain status:
  working. `python -m gp4re verify 0x00401d80` passes, and so does a
  sample of 8 accepted functions from regions R1, R2, R3 and R5.

## 1. `python -m gp4re doctor` (before any change)

| Check | Result |
|---|---|
| Python modules (pefile, capstone, unicorn) | ok |
| GP4.exe in `Grand-Prix-4/Grand Prix 4/` | ok |
| MSVC x86 toolchain | **FAIL**: only the Windows lookup (`vcvars32.bat`) existed |
| analysis | **FAIL**: `analysis/` missing |
| Ghidra (optional) | not installed |
| `claude` CLI | on PATH |

## 2. `python -m gp4re analyze`

- GP4.exe checks out: sha256 `2046f390...`, base `0x400000`, entry `0x5ddec6`.
  The third-party wrapper sections `stxt774` and `stxt371` are excluded, as intended.
- 12,654 functions in 37 s: 10,497 game, 2,157 excluded as library or compiler code
  (compiler 777, CRT 195+32, lib? 1,010, D3DX 51+20, libpng 43+11, zlib 15+3).
- Tracks: asm 2,996, C 7,501.
- **These counts differ from AGENTS.md**, which says 12,838 functions and 10,528
  game functions. Most of the difference is starts the lead added with repair tools on
  the old machine (section 4). The rest has not been explained yet.
- Ledger after analyze: 0% accepted, no active goal, no names, x87 control word
  `0x37F` (correct).

## 3. `tools/fix_switches.py` (dry run only, not applied)

This lead tool repairs the analysis around `add reg,TABLE; jmp|call [reg]` dispatch
tables. Dry run over 0x510000-0x560000:

- 149 dispatch sites using 131 tables.
- It would exclude 11 queued "functions" that are really jump tables, merge case-body
  calls and globals into 92 parent functions, and register 42 handler starts.
  One row is left alone (`0x512b26`, which three other functions call).
- **The 1-byte-apart starts are real.** Starts such as `0x531fc6`/`0x531fc7` and
  `0x54fd98`/`0x54fd99` looked suspicious, but each is a single `ret` used as an empty
  handler, and the old ledger accepted them (for example
  `src/gp4/c/0053/00531fc6.cpp`). An earlier note in the session called them bogus;
  that was wrong.
- **Still to check:** some tables the tool flags are themselves read as owners of
  further tables. `0x546838` is a table of `0x5467ee` and also owns `0x54689c`, which
  owns `0x546904`; `0x54d7ac` is flagged as a table of itself. Table bytes may be being
  decoded as code. The tool never removes starts it added itself, so this should be
  understood before it is applied.
- Full output: the session scratchpad (`fix_switches_dry.txt`), not kept.

## 4. `tools/add_starts.py` (applied)

- Its usual input, `build/missing_starts.txt`, never reached this machine (`build/`
  is gitignored).
- The list was rebuilt by comparing the committed `progress/ledger.txt` (checkpoint
  `d71cbd4`) with the fresh analysis. 282 old rows are not functions now: 201 were
  excluded anyway, and **81 had been worked on (64 accepted, 15 accepted-runtime, 2
  deferred)**.
- A dry run showed all 81 decode (58 std, 16 asm-like, 5 thiscall, 2 thunk; 74 in
  R3-c-legacy, 5 in R5, 2 in R2). The database was backed up, then all 81 were added.
  They are logged in `build/missing_starts.txt`.
- Ledger now: 10,578 game functions to do (asm 3,012, C 7,566), 2,157 excluded.
- Every accepted `.cpp` under `src/` now has a function row.
- **5 accepted functions are now classified as runtime library code and excluded:**
  `0x4fd0d0`, `0x507a00`, `0x507a10`, `0x54d04c` (crt) and `0x507ab0` (crt?). The old
  ledger probably moved them back in with `work include`.

## 5. MSVC under Wine (`docs/WORKLOAD.md` section 7)

**Setup** (all outside the repo, under `~/opt`):

- System packages, installed by the owner: `wine64 wine msitools winbind
  ca-certificates` (Wine 9.0, msitools 0.103).
- [msvc-wine](https://github.com/mstorsjo/msvc-wine) cloned to `~/opt/msvc-wine-src`.
- `vsdownload.py --accept-license --architecture x86 x64`: the owner accepted
  Microsoft's Build Tools license. It got Visual Studio 18.12.1 Build Tools (162
  packages, 1.3 GB download, cached in `~/opt/msvc-cache`), unpacked to `~/opt/msvc`
  (4.2 GB), then ran `install.sh ~/opt/msvc`.
- Compiler: `cl` 19.52.37029 for x86.

**Code changes** (branch `linux/msvc-wine`):

- `gp4re/msvc.py`: on Linux, `msvc_env()` puts msvc-wine's `bin/x86` wrappers at the
  front of PATH instead of running `vcvars32.bat`. The install is found through
  `GP4RE_MSVC_WINE` (msvc-wine's `--dest`) or the default `~/opt/msvc`. There's a clear
  error if it or Wine is missing. Windows behaviour is unchanged.
- The wrappers turn absolute Unix paths in arguments (`/I`, `/Fo`, `/OUT:`, `/MAP:`,
  `/DEF:`) into `z:` paths themselves, but not paths inside response files or after
  `@`. The new `msvc.toolpath()` writes those as `z:/...`. It is used for the link
  response file in `build_recon` and in the hook build (`gp4re/runtime.py`).
- `gp4re doctor` reports which toolchain it found (`gp4re/cli.py`).

**Checks:**

| Check | Result |
|---|---|
| `gp4re doctor` | all required checks ok (analysis: 12,735 functions) |
| `gp4re verify 0x00401d80` | lint, build, shape (tier A), emu 200/200: **PASS**, 6 s |
| 2 random accepted functions per region | 8/8 **PASS**: `0x004083ac`, `0x0042a1ff` (R1), `0x00452c30`, `0x004779e0` (R2), `0x0051eea7`, `0x0054857e` (R3), `0x005cb030`, `0x005cbd10` (R5) |

**Caveats:**

- The compiler is a newer MSVC than the Windows machine probably used. Gates compare
  behaviour, not bytes, so this is fine for T1. But a full `python -m gp4re regress`
  is the real check that all 5,975 accepted functions still pass with it.
- The hook build (`gp4re runtime`, T2) uses the same code path but was not run.
  Running the game under Wine is still untested.

## Open items, in order

1. **Restore the ledger's accepted states** before any worker claims anything.
   Otherwise workers redo finished work. Best option: copy `state/gp4re.sqlite` from
   the old machine, which also brings back names, goals, attempt history and the
   lead's repairs. If it is gone, rebuild the accepted states from
   `progress/ledger.txt` and confirm them with `python -m gp4re regress`.
2. Run `work include` again for the 5 accepted functions now classified as CRT, if
   the old ledger had them included.
3. Explain the remaining gap between this analysis and the counts in AGENTS.md.
4. Check the self-referencing tables before applying `tools/fix_switches.py`.
5. Verify a sample of accepted functions per region with the new toolchain before
   trusting any accept (WORKLOAD.md section 7).
6. Set the active goal (`sim`) and restore names.
7. Start with 2 workers, not upstream's 8-16: this laptop has 4 cores and about 3 GB
   RAM, and every try compiles under Wine and emulates.
