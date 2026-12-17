# Wave i (2026-12-17, from 18:11 UTC)

Workers i01-i10 (gp4-worker-big, Opus, >512 bytes), i11-i25 (gp4-worker, Sonnet). Sources: `work sweep --hours 3`,
ledger events, `tools/token_report.py --since 2026-12-17T18:11 --wave i` (run per agent type; Opus rows need
`--agent-type gp4-worker-big`). Priced = input-equivalent (output x5, cache write x1.25/x2, cache read x0.1).
Note: the report counts accepts from each worker's JSON summary; workers without one (i04, i08 big; i22 Sonnet)
count 0 there. Ledger counts below are the truth; per-accept figures are given both ways.

| Band | Workers | Accepted (full) | Accepted-runtime | Deferred | Priced tokens | Priced/accept (report) | Priced/accept (ledger) |
|---|---|---|---|---|---|---|---|
| Big >512, Opus | 10 | 5 | 3 | 2 | 3,489.6K | 498.5K (7) | 436.2K (8) |
| Sonnet <=256 | 9 | 16 | 5 | 6 | 1,605.9K | 89.2K (18) | 76.5K (21) |
| Sonnet 257-512 | 6 | 8 | 0 | 4 | 1,373.8K | 171.7K (8) | 171.7K (8) |
| Sonnet total | 15 | 24 | 5 | 10 | 2,979.7K | 114.6K (26) | 102.7K (29) |

Lead (own line, whole session transcripts in the window): priced 1,516.8K (Opus run of the report; the Sonnet run
read 1,455.8K a little earlier, the lead keeps growing), 12,794.8K total tokens, ~12.7M of it cache read.

Wave total priced: workers 6,469.3K (3,489.6K + 2,979.7K) + lead 1,516.8K = 7,986.1K, about 216K per ledger
accept (37 accepts).

## Accepts (address, size, state)

Big (i01-i10): i01 0x4d5740 606 runtime; i02 0x488c60 621; i03 0x44a000 628; i05 0x503f70 1707;
i06 0x5c7b30 607 runtime; i07 0x47fac0 573; i08 0x47d160 914 (deferred by lead by mistake, re-accepted by lead,
counted for i08); i09 0x5d1ae0 628 runtime.

Sonnet <=256: i11 0x5b4bd0 34, 0x5cf320 19; i12 0x4adbe0 80, 0x46e000 90; i13 0x5c4f90 30; i14 0x5ce880 127;
i19 0x5c9e90 111, 0x4e4430 119, 0x5bd090 89 runtime; i21 0x5039a0 127, 0x507a20 130 runtime, 0x5c7960 128;
i22 0x46b280 131 runtime, 0x4874a0 132, 0x5b5140 132; i24 0x451b20 133, 0x451c90 133, 0x5b7f30 132;
i25 0x485bc0 133, 0x4544c0 133 runtime, 0x454550 133 runtime.

Sonnet 257-512: i15 0x5ac930 416, 0x5b9ea0 314; i16 0x5d7a30 336; i17 0x5ce930 368, 0x468790 260;
i18 0x5be970 298; i20 0x5c9060 371, 0x5ca5e0 386.

## Deferrals (address, size, reason)

Big: i04 0x5d13e0 1028 (turn cap, deferred by lead); i10 0x446620 591 (liveness: ecx/edx marked live only because
of caller 0x46d530).
Sonnet <=256: i11 0x52a30f 94 (original faults inside todo callee 0x52a36d); i12 0x5a7770 47 (callee 0x5aa570 leaves
a stack address in ecx); i13 0x5d1810 113 (todo callee 0x5d13e0 vtable dispatch), 0x5aa570 133 (case 912 reads
uninitialised stack); i14 0x509ed0 16 and 0x4cabf0 17 (emu mismatch, todo callees work in stack/heap).
Sonnet 257-512: i16 0x5d1e30 296 (recursive walker over todo callees); i18 0x50e502 460 (debug arm reaches
0x4a6130 -> 0x4a61a0, faults); i23 0x458740 258 (unreachable blocks, coverage waiver), 0x5074e0 259 (ole32
CoCreateInstance not modelled; COM model needed).

Open needs: layout for 0x4a61a0 globals; COM model for CoCreateInstance and IDirectMusic vtable slots; layout for
globals 0x52a36d reaches (or accept 0x52a36d first); retry 0x5d13e0 on the big lane.
