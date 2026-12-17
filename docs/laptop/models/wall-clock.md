# Model: the wall clock, `GetSystemTimeAsFileTime` behind the CRT's `clock()` (L8, session 26)

Draft for the desktop to test and adopt. Nothing here is wired into `gp4re/` or `specs/`. The stub sketch follows
the shape of `gp4re/stubs.py` (`ImportStubs`), but it lives here, outside the fence.

## Why it blocks

`kernel32!GetSystemTimeAsFileTime` (IAT slot 0x005f01d8) is not in `gp4re/stubs.py`, so any run that reaches it
ends as "external". GP4's own code never calls it directly. The only two references are in the VC6 CRT (both
excluded as library code):

| function | what it is | evidence |
|---|---|---|
| 0x005dec4e | `clock()` | `GetSystemTimeAsFileTime(&ft)`; `x = _allmul(ft.hi, 0, 0, 1) - start + ft.lo` (0x005ddb80 = `ft.hi << 32`; `sub/sbb` with the qword at 0x00b477b0); returns `_aulldiv(x, 10000)` (0x005e4630, unsigned: no sign fix-up at entry) in eax, so milliseconds since start, truncated to 32 bits; CLOCKS_PER_SEC = 1000 |
| 0x005dec91 | `__inittime` | `GetSystemTimeAsFileTime(&ft)`; stores `(ft.hi << 32) + ft.lo` at 0x00b477b0 / 0x00b477b4 (the CRT's `start_tics`). No call references it: it is the `__xi` initializer at 0x006011fc (the table `0x005daa8b, 0x005dd62b _initstdio, 0x005dec91, 0x005e0f1d, 0x005e9523`) |

`clock()` has one game caller, **0x005c0260** (accepted-runtime): `fild` of the int, `fmul` by the float at
0x005fa1c8 (0.001f), returned on the x87 stack: **`Clock_Seconds()`**, the time since start in seconds at full
precision. Every game user of the clock goes through it.

### What it blocks (frozen call edges, states per `progress/ledger.txt` @ f543d69)

Levels above `clock()`. Levels 1-3 are session 25's count (23: 5 accepted-runtime, 18 todo). Level 4 adds the four
deferrals whose notes name the clock (0x005ce930: "every path with a handler calls todo 0x005c3aa0, which reads the
wall clock ... needs a clock model", `docs/SESSION-2026-12-10-desktop.md`).

| level | accepted-runtime (emu skipped for the clock) | todo | deferred |
|---|---|---|---|
| 1 | 0x005c0260 | | |
| 2 | 0x005bb9d0, 0x005bb9f0, 0x005bdff0, 0x005be210 | 0x005b5bc0 (Menu_Load), 0x005b6550, 0x005bafe0, 0x005c0330, 0x005c0370, 0x005c7b30, 0x005c8170, 0x005c87a0 | |
| 3 | | 0x005b4780, 0x005b4930, 0x005b7060, 0x005bd090, 0x005c0a20, 0x005c12c0, 0x005c3aa0, 0x005c8740, 0x005c8b70 | |
| 4 | 0x005bd310, 0x005d8520 | 0x004ffc90, 0x00500080, 0x00503980, 0x005047a0, 0x005b48d0, 0x005b57d0, 0x005b6ee0, 0x005bd1a0, 0x005d7390, 0x005d7880, 0x005d8870 | 0x005ce880, 0x005ce930, 0x005cebf0, 0x005ced80 |

Totals for levels 1-4: 7 accepted-runtime, 28 todo, 4 deferred (0x005d92a0 at level 2 and the three 0x005c005x
starts at level 4 are excluded). The seven accepted-runtime functions carry `emu=skip:win32 GetSystemTimeAsFileTime`
in their GP4_IMPL lines (for example 0x005c0260, 0x005bb9d0, 0x005bb9f0, 0x005be210): with the stub they can drop
the skip and be compared on every case.

## How the callers use the time

All of them store or compare f32 seconds from `Clock_Seconds()`:

- **A timer record** `{+4 float last, +8 float accumulated, +0xc float limit}`: 0x005bb9d0 (accepted-runtime)
  stores now at +4 and clears +8 (start); 0x005bb9f0 (accepted-runtime) adds `now - last` to +8, stores now at +4
  and returns `accumulated >= limit` (false when unordered).
- **A focus/blink stamp** in Class_005fa138's member at +0xe0 (`+0xe4 last`, `+0xe8 now`, `+0xec elapsed`,
  `+0xf0 armed`): 0x005be210 stamps it, 0x005bdff0 compares `now - last` with the floats at 0x005fa11c and a second
  threshold.
- **A fade** at +0x40 of 0x005c0330's object: 0x005c0330 stores the start at +0x48 and a flag at +0x4c;
  0x005c0370 computes `t = (now - start) / duration` (+0x44) and clamps it against 1.0 (0x005fa0d0) and 0.0
  (0x005fa0c4), reversed when +0x4c is set.

So the branches depend on **now relative to stamps the layouts generate**: `now - stamp` must land below, between
and above thresholds of about 0..2 s, and sometimes be exactly 0 (two readings in the same millisecond: the
`test ah, 0x41` "less or equal" paths).

## The model

1. **Stub** `kernel32.dll!GetSystemTimeAsFileTime` (1 argument, `FILETIME*`; void): writes the 8-byte FILETIME
   `FT_BASE + wall_ms * 10000 + frac`, logs the pointer (normalised to "stack" like the other stubs), returns
   with eax 0 (the API is void; `clock()` and `__inittime` do not read eax after the call).
   - `FT_BASE` = 0x01c208ff45c4c000 (2002-06-01 00:00 UTC; any constant works, but it must be the same one the start
     time holds).
   - **Before the first per-case reset** (the oracle's init calls): `wall_ms = 0`, `frac = 0`, so `__inittime`
     stores exactly `FT_BASE`.
   - **Per case** (`reset(seed)`), from a **separate random stream** (as `allocfail` does: every existing draw keeps
     its value, so no accepted function's cases change): `wall_ms` from four bands: 40% in [0, 2,000), 40% in
     [2,000, 100,000), 15% in [100,000, 3,600,000), 5% within ±5,000 of 2^31 (where `clock()`'s int32 turns
     negative after 24.8 days: the `fild` sign path).
   - **Per call**: `wall_ms += randint(0, 20)` (0 allowed: same-millisecond readings), `frac = randrange(10000)`
     (sub-millisecond 100-ns units, which `clock()` truncates: exercises the 64-bit divide's remainder).
2. **Start time**: add `__inittime` **0x005dec91** to the oracle's `init_calls`, right after `_initstdio` 0x005dd62b
   (the order of the CRT's own `__xi` table). It runs once against the init state above, so 0x00b477b0 = FT_BASE
   for every case and `clock()` returns `wall_ms` exactly (as an int32). Memory the init calls write survives every
   reset (as `_ioinit` / `_initstdio` already rely on). Alternative if init calls must not use stubs: pin the qword
   0x00b477b0 = FT_BASE in the init state directly.
3. **Layouts for stamps**: generated f32 stamps and limits are compared with `now = wall_ms / 1000` seconds. For
   both sides of `now - stamp >= threshold` to occur, stamp fields should be drawn from about the same range, for
   example `f32[0..100]` for stamps (+4 of the timer, +0xe4 of the 0x005fa138 member, +0x48 of the fade) and
   `f32[0..2]` for limits and durations (+0xc, +0x44). The bands above put `now` in [0, 100) s in 80% of the cases.
   Today's specs do not range them: 0x005bb9f0 types +4/+8/+0xc as plain `f32` (no bounds), 0x005bb9d0 passes
   `ptr[0x100]:bytes`, and 0x005be210 leaves its +0xe0 member unranged. Bounds like the ones above belong in those
   specs when the skip is dropped (the desktop knows what an unbounded `f32` draws).

With the stub in place, the oracle runs the original and the reconstruction through the same number of clock calls
in the same order (the call log is compared), so a reconstruction that reads the clock once more or once less fails.

### Python sketch (not wired into gp4re)

```python
"""GetSystemTimeAsFileTime for gp4re/stubs.py's ImportStubs (sketch; method names follow that file)."""
import random
import struct

FT_BASE = 0x01C208FF45C4C000          # 2002-06-01 00:00 UTC as a FILETIME; also the CRT start time (0x00b477b0)
WALL_BANDS = ((40, 0, 2_000), (40, 2_000, 100_000), (15, 100_000, 3_600_000),
              (5, (1 << 31) - 5_000, (1 << 31) + 5_000))

class WallClock:
    """Mixed into ImportStubs: init state before any reset, then a per-case draw from its own stream."""

    def wall_init(self):                          # call from ImportStubs.__init__ (the oracle's init calls)
        self.wall_ms, self.wall_rng = 0, None     # __inittime reads exactly FT_BASE

    def wall_reset(self, seed):                   # call from ImportStubs.reset, after self.seed is set
        r = random.Random((seed * 0x9E3779B1 ^ 0x57A11C10C) & 0xFFFFFFFFFFFF)   # own stream
        pick = r.randrange(100)
        for weight, lo, hi in WALL_BANDS:
            if pick < weight:
                self.wall_ms = r.randrange(lo, hi)
                break
            pick -= weight
        self.wall_rng = r

    def get_system_time_as_file_time(self, p):
        frac = 0
        if self.wall_rng is not None:             # per-case calls advance; init calls do not
            self.wall_ms += self.wall_rng.randint(0, 20)
            frac = self.wall_rng.randrange(10_000)
        self._write(p, struct.pack("<Q", FT_BASE + self.wall_ms * 10_000 + frac))
        return 0, (self._norm(p),)

# STUBS["kernel32.dll!GetSystemTimeAsFileTime"] = (1, ImportStubs.get_system_time_as_file_time)
# oracle init_calls: ..., 0x005dd62b (_initstdio), 0x005dec91 (__inittime)
```

Checked on the laptop against the CRT's arithmetic (a replay of 0x005dec4e's steps on the sketch's values):
`clock()` returns `wall_ms` for 0, 1, 999 and 100,000; 2^31 - 1 stays positive; 2^31 and 2^31 + 5 come back as
-2^31 and -2^31 + 5, and `Clock_Seconds()` as -2,147,483.75 (0.001f is 0.0010000000474974513).

## Open points for the desktop

- Whether the oracle's init calls run before the stubs' first `reset`: the sketch assumes they do (as for
  `_ioinit` / `_initstdio`). If not, the start time must be pinned instead (option in step 2).
- `GetLocalTime` / `GetSystemTime` (already stubbed, independent seeded dates) are not tied to this clock. No GP4
  function the laptop found compares the two, so they stay independent.
- The bands are a judgement: if a deferral shows a threshold above 100 s, widen the second band.
- `timeGetTime` / `GetTickCount` (the `tick` stub) and `QueryPerformanceCounter` are separate clocks in GP4 too
  (0x0049dbb0 reads both `timeGetTime` and `QueryPerformanceCounter`); this model leaves them unchanged.
