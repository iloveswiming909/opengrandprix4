# Possible misdecoding: 0x004679e7 and 0x00495a66 (owner answer 2026-12-09 (4), A2)

Laptop session 9, 2026-12-09. Read-only: GP4.exe bytes (pefile + capstone), `gp4re xref` through
`tools/laptop_ro.py` on the frozen copy, and `progress/ledger.txt`. Nothing applied.

Both fall-through rows end in the bytes **`FF 5E C3`**, not `FF 56 C3`. ModRM `5E` is `/3`, so
capstone's `call ptr [esi - 0x3d]` is a **far** call (`call fword ptr [esi-0x3d]`, segment and
offset loaded from memory). Win32 game code does not make far calls. `C3` is the `ret` opcode, and
decoding from `+1` gives `pop esi; ret`.

## 0x004679e7 (falls into 0x004679f0)

```
004679e0 81c4a4000000     add esp, 0xa4
004679e6 c3               ret                       <- end of the previous function
004679e7 ff1594035f00     call [0x5f0394]           ; winspool.drv!OpenPrinterA  <- ledger start, excluded
004679ed ff5ec3           call far [esi-0x3d]
004679f0 53               push ebx                  <- ledger start, todo
```

- **(a) References into `0x004679ed..0x004679ef`:** none. No rel8/rel32 jump, jcc or call encoded
  at any byte offset of `.text` lands there. No dword anywhere in the image points there. The ledger
  has no jump-table entry for it. Across the whole stretch `0x004679e7..0x004679ef` the only hit is
  the raw dword `0x004679e8` at 0x005adb12. That is not a pointer: it lies inside the rel32 of
  `call 0x5b2190` at 0x005adb12 (`e8 79 46 00 00`), read one byte off.
- **(b) Other instruction boundaries:** decoding from 0x004679eb, 0x004679ec, 0x004679ee or 0x004679ef
  puts an instruction boundary on the `C3`, which then decodes as a `ret`. 0x004679ee gives
  `pop esi; ret`. The first two start inside the `call [OpenPrinterA]` encoding. None of these
  offsets is reached by anything: the start 0x004679e7 follows a `ret` and has no reference of any
  kind (`disagreements.tsv`: ledger-only, no xref). So the 9 bytes are unreachable, and how they
  decode changes no behaviour.
- **(c) The next start, 0x004679f0**, is an ordinary prologue (`push ebx; push ebp; push esi; push
  edi; mov edi,[esp+0x14]`), with its own entry: the immediate at 0x00467355 (callback holder). Its
  only other edge is this fall-through (`gp4re xref`: called by 0x004679e7).

## 0x00495a66 (falls into 0x00495a70)

```
00495a62 8902             mov [edx], eax
00495a64 c3               ret                       <- end of the previous function
00495a65 e84f4afbff       call 0x0044a4b9           ; (excluded start)
00495a6a cf               iretd
00495a6b 76fb             jbe 0x495a68
00495a6d ff5ec3           call far [esi-0x3d]
00495a70 8b442408         mov eax, [esp+8]          <- ledger start, todo
```

Decoded from the ledger start itself, 0x00495a66 reads `dec edi; dec edx; sti; dec edi; jbe
0x495a68; call far [esi-0x3d]`. That is privileged and junk code, and it starts one byte inside the
`e8` call that begins after the `ret`.

- **(a) References into `0x00495a6d..0x00495a6f`:** none (branches at any offset, dwords, jump
  tables). In the whole stretch `0x00495a65..0x00495a6f` the only hit is an `e8` at 0x00495a9b. That
  byte lies inside `sub ecx, -0x3b` at 0x00495a9a, so it is not an instruction.
- **(b) Other instruction boundaries:** 0x00495a6e (`pop esi; ret`) and 0x00495a6f (`ret`) put a
  boundary on the `C3`. Neither is reached: the start 0x00495a66 follows a `ret` and has no reference.
  The same 11-byte pattern (`e8 .. 4a fb ff` = `call 0x0044a4b9`, then junk) also follows the
  sibling function's `ret` at 0x00495a94, which points to filler between functions rather than code.
- **(c) The next start, 0x00495a70**, is a complete function (`mov eax,[esp+8] ... call 0x45ee70 ...
  ret` at 0x00495a94) with its own entry: the immediate at 0x00496e91. Its only other edge is this
  fall-through.

## Result

In both cases the bytes between the previous `ret` and the next start are unreachable filler, and the
`call far` reading is one decoding of filler. The fall-through edge is the only thing that makes
0x004679f0 and 0x00495a70 look like second entries. Each is reached through its own immediate and
looks like an ordinary function start, which it already is in the ledger (todo).

The classification is unchanged here, as asked. Both `register-second-entry` rows in
`proposed-actions.tsv` stay `weak`, now with this evidence. They are not in
`proposed-actions-open.tsv`, because phase 1 settled them ("leave": the previous start is excluded,
`docs/boundaries/rulings.tsv`). A request asks the desktop to check them (REQUESTS 2026-12-09, A2).
