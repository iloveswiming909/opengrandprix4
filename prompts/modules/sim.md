# Module: the simulation (R1) - layouts and real game states

Added for functions in R1-asm-core and for asm-like functions that read the sim's record arrays.

- Car/record arrays such as 0x63bd7c, 0x66fef0, 0x6380d8, 0x8943a0 and the order list 0x66fe3c
  are ZERO in the image: runtime state that needs layouts. Never-written constants (0x6f2bdc,
  0x6f2bf0, 0x7c5c5c, 0x603554/58, 0x601c38/50) must keep their image values: avoid `fuzz:i32`
  when it would overwrite them and use layouts only.
- **Layout order matters** (later layouts win where they overlap): `state_00403800` BEFORE
  `ring_00405a12`/`links_00405a12`, `widths_00852c44` AFTER it (0x852c44/48 are i16); lane
  layouts (`lanes_0040da62`, `pend_0040daeb`) before the ring/link layouts. Hazards:
  `eq_0042ba87` (random 0x6043d8/dc pointers), `state_0042f16d` (redraws 0x891500/0x866f00),
  `geom_008943a0` (overrides pinned ring records 2/3: endless walks), `counter_0040f0dd` AFTER
  `scale_0066ec60`. In car pointer layouts put `car_0043c677` LAST (records 26..29 fault the ring
  walkers).
- **Real game states (replay, tier T1r).** For sim functions whose original cannot run on
  invented inputs: session `c3h` (12 full sim-step snapshots), `c4` (49 Sim_Tick 0x40f943
  snapshots of a race with a pit stop, crashes and a replay, plus session setup 0x523060,
  0x4084e4 and the track-build tree 0x40ce15, 0x40ce6e, 0x51b74c), and the desktop captures
  `t1r1`/`t1r2` (3-lap races). Any function called inside a captured one gets its entry states
  derived automatically (`--replay c3h+c4`). `work probe <ADDR> <file> --replay c3h` shows the
  original on those states; `work try ... --replay c3h --accept` runs generated cases AND the real
  states. T1r passes when every replay case is valid and bit-exact (at least 8), no case
  mismatches, and generated plus replay coverage meets the thresholds. Heavy routines need
  `maxinsn=` (a track-build call can take 80M instructions); `derive=<n>` raises the
  derived-state limit (400); `forward=<ticks>:<every>` runs a captured tick forward (coverage
  only). Renderer, sound and force-feedback bridges are stubbed in replay. Replays take minutes:
  probe first. Known gap: one large heap block (reads near 0x0df7xxxx) is not in the snapshots.
- `pushal/popal/ret` routines preserve caller-visible registers/flags and have no caller-visible
  memory effect under this contract; keep their address and unknown name.
- 64/32 division and x87 details are in the regs and x87 modules.
