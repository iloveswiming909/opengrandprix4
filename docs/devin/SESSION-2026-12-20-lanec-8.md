# Lane C batch 8 (2026-12-20) — the crt_filex layout: eight D2 zero-coverage FILE-stream functions passing

The batch-7 triage found that the CRT FILE-stream family of the D2 zero-coverage list fails only because the
specs pass raw garbage scalars where the CRT expects a stream pointer, so the first thing the original does
is enter a critical section at a garbage address (`external: kernel32.dll!EnterCriticalSection (pointer ...
is not mapped)` in every case). This batch builds the input domain the family actually needs — one shared
layout, `specs/layouts/crtw_009edc80.json`, plus a one-token spec edit per function — and verifies eight
functions end-to-end against the scratch ledger home (`build/scratch/verifyhome`, the copy of the main
checkout's ledger; the live ledger is never touched). The spec text below is for the lead to apply at the
next checkpoint, same as batch 6; lane C writes only `specs/layouts/` and this note.

## 1. The mechanism (analysis in batch-7 note section 5, validated here)

GP4's CRT keeps its static `_iob` table at `[0x9edc80, 0x9edee0]`, stride 0x20 (the MSVC6 `_iobuf` size).
`_lock_str` (`0x5dd6e7`) routes any stream pointer inside that range to the CRT's internal lock table instead
of an inline critical section, and the table path itself only uses already-modelled imports
(`InitializeCriticalSection`/`EnterCriticalSection` on mapped memory). So the honest input domain is a real
static stream slot: the spec pins the stream argument to `0x9edc80` with a value set (`u32{=0x9edc80}`) and
the layout fills the `_iobuf` fields there. No fabricated objects, no oracle changes — a layout and a spec
token, squarely lane C.

`fwrite_lk` (`0x5dc5d8`) / `fread_lk` read: `+0xc` flags (bits `0x108` select the buffered memcpy path),
`+0` `_ptr` / `+4` `_cnt` (copy `min(total, cnt)` bytes and advance both), `+0x18` `_bufsiz`. Keeping every
case's total transfer `<= 0x20` bytes and `_cnt >= 0x40` means the copy always fits in one memcpy, so the
descriptor at `+0x10` is never touched and no path reaches `_read`/`_write` — the entire run stays inside
memory operations and modelled imports. The `_ptr` allocation is oracle scratch memory written equally by
both sides, so the differential comparison is unaffected.

## 2. The layout

`specs/layouts/crtw_009edc80.json` — globals at the static slot:

| addr | field | content |
|---|---|---|
| `0x009edc80` | `_ptr` | `ptr` size 0x1000, zero-filled scratch allocation |
| `0x009edc84` | `_cnt` | `u32` in `[0x40, 0x1000]` — always covers the spec's largest transfer |
| `0x009edc8c` | `_flag` | `u32` from `{0x8, 0x108, 0x10c, 0xa}` — every value has a `0x108` bit set, so the buffered path is always taken |
| `0x009edc90` | `_file` | `u32` from `{0, 1, 2}` — never used, pinned for coherence |
| `0x009edc98` | `_bufsiz` | `0x1000`, matching the allocation |

## 3. The eight functions, their spec substitutions, and verification

The writers forward `fwrite(buf, size, 1, stream)`; the readers `fread(buf, size, 1, stream)`; the six
`0x5ac5xx` functions are the game's serialization helpers that build one- or two-byte tokens on their stack
and call the two forwarders, taking the stream as their own first argument. In every case the only edit is
pinning the stream argument and adding `; globals=layout=crtw_009edc80`; argument shapes are otherwise
unchanged. Exact substitutions (old spec -> new spec, everything else in the line untouched):

| function | old spec | new spec |
|---|---|---|
| `0x004d47b0` | `cdecl(u32, u32, u32) -> u32` | `cdecl(u32{=0x9edc80}, ptr[0x40]:bytes, u32[1..0x20]) -> u32; globals=layout=crtw_009edc80` |
| `0x004d4790` | `cdecl(u32, u32, u32) -> u32` | `cdecl(u32{=0x9edc80}, ptr[0x40]:bytes, u32[1..0x20]) -> u32; globals=layout=crtw_009edc80` |
| `0x005ac540` | `cdecl(u32, u32) -> u32` | `cdecl(u32{=0x9edc80}, u32) -> u32; globals=layout=crtw_009edc80` |
| `0x005ac570` | `cdecl(u32, u32) -> u32` | `cdecl(u32{=0x9edc80}, u32) -> u32; globals=layout=crtw_009edc80` |
| `0x005ac5b0` | `cdecl(u32, u32) -> u32` | `cdecl(u32{=0x9edc80}, u32) -> u32; globals=layout=crtw_009edc80` |
| `0x005ac620` | `cdecl(u32) -> i32` | `cdecl(u32{=0x9edc80}) -> i32; globals=layout=crtw_009edc80` |
| `0x005ac650` | `cdecl(u32) -> i16` | `cdecl(u32{=0x9edc80}) -> i16; globals=layout=crtw_009edc80` |
| `0x005ac690` | `cdecl(u32) -> u8` | `cdecl(u32{=0x9edc80}) -> u8; globals=layout=crtw_009edc80` |

(For `0x004d4790` the fread direction means the stream buffer bytes are the data read; the zero fill is fine
because both sides read the same bytes. The writers' second argument is the token written out —
`0x005ac5b0`/`0x005ac540` pass a pointer to their own incoming stack argument as the source buffer, so the
bytes of `u32` arg1 are exactly what lands in the stream — any value is in domain.)

Verification results (full `work try` against the scratch home, one row per function):

| function | lint/build/shape | emu | coverage |
|---|---|---|---|
| `0x004d47b0` | pass / pass / pass (tier A) | pass, 200/200 valid, 0 invalid, ni 6, fs ok | all target blocks |
| `0x004d4790` | pass / pass / pass (tier A) | pass, 200/200 valid, 0 invalid, ni 6, fs ok | all target blocks |
| `0x005ac540` | pass / pass / pass (tier A) | pass, 200/200 valid, 0 invalid, ni 6, fs ok | all target blocks |
| `0x005ac570` | pass / pass / pass (tier A) | pass, 200/200 valid, 0 invalid, ni 6, fs ok | all target blocks |
| `0x005ac5b0` | pass / pass / pass (tier A) | pass, 200/200 valid, 0 invalid, ni 6, fs ok | all target blocks |
| `0x005ac620` | pass / pass / pass (tier A) | pass, 200/200 valid, 0 invalid, ni 6, fs ok | all target blocks |
| `0x005ac650` | pass / pass / pass (tier A) | pass, 200/200 valid, 0 invalid, ni 6, fs ok | all target blocks |
| `0x005ac690` | pass / pass / pass (tier A) | pass, 200/200 valid, 0 invalid, ni 6, fs ok | all target blocks |

All eight bodies are small straight-line or few-block wrappers, so full coverage is reached as soon as the
cases complete — which was the entire problem before: every case stopped external at the garbage critical
section before a single target byte executed. Verdicts before this batch were all D2 `fail` rows
(zero-coverage rule); the input domains, not the reconstructions, were what was missing.

## 4. Unvaried-bytes evidence

The probes flag 20 unvaried bytes at `0x009ee174+4`, `0x009ee1a0+4`, `0x00b4781c+4`, `0x00b47c40+8`. These
are CRT internals, not game state: `0x9ee1a0` is the lock-table slot for stream index 0 (the critical section
the CRT allocates on first use — the reads are its XP-layout `LockCount`/`RecursionCount` fields, live object
state that cannot meaningfully be an input), `0x9ee174` is the lock-table's own recursion lock, and
`0xb4781c`/`0xb47c40` are CRT small-block-heap state. Same class as the CRT-internal reads batch 5 documented;
a layout for them would be layout of the CRT's own runtime, out of scope.

## 5. What this does not cover yet

- The unbuffered paths (`_read`/`_write` with a real descriptor) and the refill/flush logic — admit them and
  the family covers fwrite/fread completely, but the CRT descriptor table (`0x9ee420`-ish) needs its own
  input domain analysis first. The buffered path is the common case for GP4's serialization anyway.
- `0x00471a80`/`0x00471ac0` (fseek/fprintf-style members holding their stream at `[this+8]`) — same layout,
  but fseek's flush path and vfprintf's conversion machinery need per-function analysis; not attempted.
- `0x005c2910`, `0x005d4400/60`, `0x005cbe30` — further CRT-adjacent members of the D2 list, unexamined.
