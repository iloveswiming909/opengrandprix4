# Lane C batch 7 (2026-12-20) — D2 zero-coverage triage, the `0x46b360` input-shape fix, and `0x00536096` hidden-input evidence

No spec or layout changes this batch: every item investigated bottomed out in unmodelled imports or
hidden-input behaviour that are lane A / lead territory. What lane C can usefully deliver is the evidence:
which of the 50 D2 zero-coverage functions are input-shape problems (lane C) and which need import models
(lane A), one input-shape fix already validated end-to-end and ready to apply, and a reproduction of the
`0x00536096` hidden-input failures for the lead's re-verification. All probing used the scratch ledger home
(`build/scratch/verifyhome`, a copy of the main checkout's ledger plus `analysis/`), never the live one.

## 1. The original strengthen queue is consumed

The strengthen list of the p6/p7 notes is now: `0x0046e290` and `0x00514ab5` — merged in "Strengthen display
and sky-dome input specs"; `0x0047bd90` — merged in "Model Sprite_EmitQuad dispatch state"; `0x004c9060` —
batch 5 (#134); `0x00535d14` — batch 6 (#138, open at this writing); `0x00536096` — blocked, section 4. The
remaining lane C queue is the driver report's strengthen lines plus the 50 D2 zero-coverage functions of the
p7 note, which this batch triaged.

## 2. D2 zero-coverage family triage (the 45 functions of p7 section 2)

Static edges plus 60-case probes of representatives. **Every family sampled needs an import model or an
oracle-side input the spec language cannot produce today** — but one family is a pure input-shape problem
whose only missing piece is one trivial kernel32 model:

| Family | Members | Probe evidence | Blocker |
|---|---|---|---|
| CRT `_findfirst` wrapper | `0x0046b360` | valid cases pass with full coverage once args are pointers; remaining cases go external at `kernel32.dll!FileTimeToLocalFileTime` | **input shape fixed (section 3); needs `FileTimeToLocalFileTime` (and probably `FileTimeToSystemTime`) modelled** — lane A, trivial pure functions |
| CRT FILE-stream wrappers | `0x00471a80`, `0x00471ac0`, `0x004d4790`, `0x004d47b0`, `0x005ac540/570/5b0/620/650/690` (all six forward into `0x4d4790`/`0x4d47b0`), likely `0x005c2910`, `0x005d4400/60` | `external: kernel32.dll!EnterCriticalSection (pointer ... is not mapped)` — garbage scalar inputs are used as the stream pointer, so the stream lock is entered at a garbage address | needs the **`crt_filex` FILE-object layout** (already requested in driver-report dv115): valid lock storage, cnt/flag/file/base invariants, `_ptr`/`_base` aliased to controlled bytes. Lane C can build this layout — it is a layout, not an import model — but it is a multi-function CRT-internals job of its own |
| message-pump descendants | `0x0052d6d0`, `0x00513bfb`, `0x00513c05` (the `0x531f9c` sound-dispatcher wrappers `0x005111fc/512bee/513a58/513bfb/513c05/513c79` all land here) | `external: user32.dll!PeekMessageA` in every case | needs `PeekMessageA` modelled (returning "no message" is the honest trivial model) — lane A |
| print/error chain | `0x0052d6d0` also, `0x0053d350`, `0x0054faff/5fb87/5fbfb/5ff55`, `0x0054e233` (`GP_MessageBoxWarn`), `0x0054fca4`, `0x0054ff2b`, `0x00549d12` | print-chain family: these are the error/console-print helpers that descend into UI/DirectInput state | the deep UI modelling the batch-6 note already flagged — lane A, not soon |
| misc CRT internals | `0x0046b360`'s siblings `0x0052dd8e`, `0x005460b3/bf`, `0x005368c3` (calls the `0x5a48a6` win32 thunk), `0x005cbe30` | not probed individually | per-function analysis needed; expect the same import-model wall |

Consequence for the lane A queue, in order of leverage: (1) `FileTimeToLocalFileTime`/`FileTimeToSystemTime`
unblock `0x0046b360` immediately (section 3); (2) `PeekMessageA` unblocks the whole sound-dispatcher wrapper
family; (3) the crt_filex layout — lane C's own job — unblocks the FILE-stream family of about ten functions;
(4) `EnterCriticalSection` is already modelled and needs no work beyond valid input pointers.

## 3. `0x0046b360` — input-shape fix validated, ready to apply

The function forwards its two stack arguments to the CRT `_findfirst` (`0x5dcd83`): arg0 is the pattern
cstring passed to `FindFirstFileA`, arg1 the `_finddata_t` output struct the CRT writes (attrib at +0,
converted times at +4/+8/+0xc, size at +0x10, name at +0x14 — a 0x118-byte buffer covers it). The accepted
spec `stdcall(i32, i32)` passes raw garbage scalars, so every case stops external at `FindFirstFileA` with an
unmapped pattern pointer — hence zero coverage.

Proposed spec (validated in `build/scratch/d2triage/c2-0046b360.cpp`):

    stdcall(ptr[0x10]:{0:u8{=0x2a,0x2e,0x73,0x67},1:u8{=0,0x2e,0x70},2:u8{=0,0x67},3:u8{=0,0x61}}, ptr[0x118]:bytes) -> i32

(the first buffer spells one-char NUL-terminated patterns — `*`, `.`, `s`, `g` and a few longer variants —
since inline-fill gaps are zero; the second is the find-data output buffer.)

Probe result (`build/scratch/d2triage/p2-0046b360.json`, 100-case probe, first 12 cases): 4 passed with the
body fully covered (1/1 blocks), 8 invalid — **all** `external: kernel32.dll!FileTimeToLocalFileTime`. The
pass/fail split is the find-first stub's own draw: the ~2/5 of cases where no file is found return before the
time conversion and complete; the success cases convert the file times inside the CRT and hit the unmodelled
import. Since the emu gate needs every case valid (`emu.py`: "PASS needs every case valid"), the function
cannot pass until `FileTimeToLocalFileTime` is modelled. That function is pure (no hidden state — timezone
conversion of a 64-bit value); a `FileTimeToSystemTime` model will most likely be needed right behind it.
Once those land, applying the spec above should pass this function as-is; lane A please ping lane C or just
apply it directly.

## 4. `0x00536096` (`FileRecord_Save`) — hidden-input evidence for re-verification

The strengthen item is blocked before it starts: **the accepted spec no longer passes a probe under the
current gates**, so the lead will want this on the weekly review list rather than as a lane C item.

Evidence (`build/scratch/00536096/probe-accepted.json`, original-only probe of the accepted spec as committed):
emu fails at case 12 with `hidden input undeclared stack: varying it makes the original time out —
stopped at 0x00536b65` (inputs eax `0xfffffff7`, ebx 0, ecx 2, edx `0xd5`, esi 2, edi 1, ebp 2);
12 cases passed before the failure, 0 invalid. `0x536b65` is the `rep stosd` of the packer's hash-table init
inside `0x536b0b` — a fixed 0x8000-dword fill, so the timeout means the case reached the packer with the
4M-instruction budget nearly spent: something earlier in the compression path is input-cost-sensitive. A
gate-level spy run (`build/scratch/00536096/gatespy.py`) reproduced a **second, independent** hidden-input
timeout: undeclared `pf` varying makes the original time out at `0x0052ec8c`, the `lodsb`/`stosb`/`loopne`
string copy inside the header builder `0x0052eb52` — a loop whose count is data-dependent.

Structural reading: the save machine contains loops whose iteration counts depend on input or noise bytes
(the header string copies; whatever costs so much before the packer init), so the hidden-input check can
always find a noise flip that pushes the original over budget. This is the same class the batch-6 note
recorded for the loader's error-print path, but on the save side there is no input-domain redesign that
avoids it, because the sensitive loops are on the success path itself. Lane C cannot strengthen a spec whose
accepted form no longer probes clean; lane A / the lead should decide whether the budget, the noise model, or
the function's spec tokens need to change. Scratch artifacts for whoever picks it up:
`build/scratch/00536096/{caseinfo.py,gatespy.py,stackreads.py,probe-accepted.json}`.

## 5. The crt_filex mechanism, worked out for the next batch

Disassembly of GP4's CRT stream locking and `fwrite` internals (so the next session does not redo it):

- `_lock_str` (`0x5dd6e7`): streams inside the static `_iob` table `[0x9edc80, 0x9edee0]` — stride 0x20,
  the MSVC6 `_iobuf` size — take the CRT's internal lock-table path (`index = (stream - 0x9edc80) >> 5`,
  `+0x1c`); any other stream pointer enters a critical section **inline at `stream + 0x20`**. Either way the
  critical-section stub only needs mapped writable memory, which it already implements generically.
- Consequence: the honest input domain is one of the static table streams — a real program writes to real
  CRT streams — so the spec can pin the stream argument to a table slot (`u32{=0x9edc80}`-style value sets on
  the scalar argument) and fill the `_iobuf` fields there with `gfields={0x9edc80*0x20/4:...}`. No fabricated
  object needed, no inline-lock range to model.
- `fwrite_lk` (`0x5dc5d8`) field usage: `[stream+0xc]` flags — bits `0x10c` select `[stream+0x18]` as the
  buffer size (else 0x1000), bits `0x108` select the buffered-copy path, which memcpy's into `[stream+0]` up
  to `[stream+4]` bytes and advances both — so `_ptr` must be writable scratch and `_cnt` bounded; the
  unbuffered path goes to the CRT `_write` with `[stream+0x10]` as the descriptor, whose own input domain
  needs checking before that path can be admitted. `_fread`/`fseek`/`fprintf` each need the same per-field
  reading; `0x4d47b0` forwards `(esp+8, esp+0xc, 1, esp+4)` into `fwrite`, i.e. wrapper arg0 is the stream.
- This is genuinely lane C work (a layout plus gfields, no oracle change), but it is a multi-function job
  with iterated probing of several CRT paths — a batch of its own, not a side item.

## 6. Lane C next

1. When `FileTimeToLocalFileTime` lands: apply the section-3 spec to `0x0046b360` (mechanical, pre-validated).
2. Build the `crt_filex` FILE layout per section 5 (~10 FILE-stream functions unlocked).
3. The driver-report strengthen lines (dv087's `0x48d8d0` queue table, dv094's `0x504da0` state reads,
   dv092/dv099's shared 36 bytes at `0x009ee120`/`0x00a532b4`/`0x00b47c40`, ...) remain the bread-and-butter
   queue; several share state regions and batch well.
