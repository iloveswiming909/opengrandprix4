# Model: DirectSound `Lock` for the stream refill (L8, session 27)

Draft for the desktop to test and adopt. Nothing here is wired into `gp4re/` or `specs/`. The last of the four L8
blockers. Unlike the other three, this needs no new import or interface: `IDirectSoundBuffer::Lock` is already
modelled (`gp4re/com_dx.py`, `lock_ring`). What is missing is **agreement between the game's per-channel
bookkeeping and the modelled buffer**.

## The code

**0x005ae660** (deferred) = slot 22 (+0x58) of vtable 0x005f9c80 (`CAAudioDriverDX8EAX`), the per-frame stream
update: for each channel `i < channelCount` (+0x36) with `buffers[i]` (+0x25c) non-null and `channelFlags[i]`
(+0x2c) == 1, it calls **0x005ae6a0(i)** (todo, its only caller). Deferral note: "wrapper over todo 0x5ae6a0
(DirectSound Lock + memset); about a quarter of cases fault in the original under the Lock model: accept 0x5ae6a0
first or a Lock-sized layout" (`docs/SESSION-2026-12-10-desktop.md`).

**0x005ae6a0** (todo, thiscall, `ret 4`), with `wp = writePos[i]` (+0x24 array) and `size = size[i]` (+0x28):

1. `GetCurrentPosition(&play, &write)` (slot +0x10), both locals pre-zeroed.
2. `n = play - wp - 4`; if negative, `n = size - wp + play - 4` (0x005ae6e2-0x005ae6f1). `n == 0` returns.
3. `Lock(wp, n, &p1, &n1, &p2, &n2, 0)` (slot +0x2c). **The HRESULT is not tested**, and `p1, n1, p2, n2` are
   uninitialised stack slots.
4. For each part with a non-zero length: `memset(p, 0, len)` (`rep stosd` / `rep stosb`), then read from the
   channel's stream (`streams[i]`, +0x1c) through 0x004d4770 (tell, accepted) / 0x004d4790 (read,
   accepted-runtime); if fewer bytes came than asked: when `loop[i]` (+0x30) is 1, rewind (0x004d4720, seek) and
   read the rest; else mark the end (local flag).
5. `writePos[i] = (wp + n1 + n2) % size` (`div dword [edi+esi*4]` at 0x005ae880: **divides by `size[i]`**);
   `streamPos[i]` (+0x20) = tell.
6. `Unlock(p1, n1, p2, n2)` (slot +0x4c); at the end of a non-looping stream, the virtual call +0x3c (channel
   stop) with `i`.

## Why a quarter of the cases fault

The modelled buffer's length is seeded per object from {0x1000, 0x4000, 0x10000, 0x40000}
(`com_dx._buffer_state`), while `size[i]` and `writePos[i]` come from the layout, independently of it. Then:

- `wp >= length` or `n > length` makes `lock_ring` return DSERR_INVALIDPARAM without writing the outputs, and
  step 4 runs `memset` through stack garbage: a fault in the original (the case is invalid, not a mismatch).
- An injected `Lock` failure (1 in 8, `fails=(DSERR_BUFFERLOST, DSERR_INVALIDPARAM)`) does the same.
- `size[i] == 0` faults on the `div` (#DE).
- An odd `wp` near the end of the buffer with `play` at 0 makes `n` negative (`size - wp + play - 4 < 0`); as an
  unsigned length it exceeds the buffer: INVALIDPARAM again.

In the game none of this happens, because 0x005acad0 (accepted, the voice creator) creates the buffer with `size`
bytes, sets `writePos[i] = 0`, and stores `size[i]` from the same sample getter (0x005ab2a0) it sized the buffer
with; afterwards `writePos` only moves by `n1 + n2` modulo `size`. DirectSound reports cursors in whole blocks
(nBlockAlign; 4 for the 16-bit stereo format the driver sets), so `play`, `wp` and `size` stay multiples of 4 and
`n` is never negative.

## The model

Three invariants, in the order of how much they matter:

1. **`size[i]` equals the buffer's length.** Two ways:
   - (a) *pin the COM state from the layout*: extend the `com=` fill to take state, e.g.
     `com=IDirectSoundBuffer8{length=0x4000}`, recorded into `ComModel.objs[addr]` when the layout builds the object
     (today `emu.py` only writes the vtable dword and the state is seeded lazily in `ComModel.state`). Then the
     channel layout pins `+0x28[i]` to the same value (`u32{=0x4000}`). One length per layout is enough; a second
     layout variant with 0x1000 covers small buffers.
   - (b) *derive the field from the object*: a layout field kind such as `com_length` that writes the seeded
     length of the object a sibling pointer holds. More general, more machinery. (a) is the smaller change.
2. **`writePos[i]`** in `[0, size)` and a multiple of 4: e.g. `u32{=0,4,0x1000,0x3ff8,0x3ffc}` for size 0x4000,
   which covers the start, the middle and the two wrap edges.
3. **Block-aligned cursors**: `positions()` draws `randrange(n)`; aligning it to the buffer format's nBlockAlign
   (`wfx` in the state, 4 by default) matches DirectSound and keeps `n` non-negative. Include the edge values
   `wp + 4` (n == 0: the early return) and `wp` (n = size - 4: a full wrap) with some weight, e.g. by drawing from
   {random aligned, wp, wp + 4} when the caller's write position is known. The plain aligned draw is enough to start.

And two spec settings for 0x005ae6a0 / 0x005ae660:

- `comfail=off:Lock` (the existing option, `gp4re/spec.py`): the game never tests `Lock`, so an injected failure
  only produces a fault on uninitialised stack. This documents a property of the original (an unchecked call), not
  a weakening: `GetCurrentPosition` and `Unlock` keep their injected failures.
- streams: `streams[i]` (+0x1c) as handles of the fake file system (0x3000..0x3ffc, seeded contents), so 0x004d4790
  reads short or full and both the loop (`loop[i]` from {0, 1}) and the end-of-stream paths run.

Channel record per case (layout sketch, `specs/layouts/` dialect, sizes for 2 channels):

```json
{
  "_evidence": "docs/laptop/models/directsound-lock.md: CAAudioDriverDX8EAX stream channels for 0x005ae660 / 0x005ae6a0",
  "fields": [
    {"off": "0x1c",  "type": "ptr", "size": 8,  "fill": "u32{0x3000,0x3004}"},
    {"off": "0x20",  "type": "ptr", "size": 8,  "fill": "u32[0..0x10000]"},
    {"off": "0x24",  "type": "ptr", "size": 8,  "fill": "u32{0,4,0x1000,0x3ff8,0x3ffc}"},
    {"off": "0x28",  "type": "ptr", "size": 8,  "fill": "u32{=0x4000}"},
    {"off": "0x2c",  "type": "ptr", "size": 2,  "fill": "u8{0,1,1}"},
    {"off": "0x30",  "type": "ptr", "size": 2,  "fill": "u8{0,1}"},
    {"off": "0x36",  "type": "u16", "values": [0, 1, 2]},
    {"off": "0x25c", "type": "ptr", "size": 8,  "fill": "layout=dsbuf_pair_4000"}
  ]
}
```

`dsbuf_pair_4000` holds two pointers (one nullable) to `com=IDirectSoundBuffer8{length=0x4000}` objects. The exact
spelling is the desktop's; the values are the point: one length shared by `+0x28` and the buffers, aligned write
positions below it, and fake-file stream handles.

### Python sketch: the invariant check (not wired into gp4re)

```python
def lock_args(wp: int, play: int, size: int) -> tuple[int, int] | None:
    """0x005ae6a0's offset and length for Lock (steps 2-3), or None for the early return."""
    n = (play - wp - 4) & 0xFFFFFFFF
    if n & 0x80000000:                      # jns not taken
        n = (size - wp + play - 4) & 0xFFFFFFFF
    return None if n == 0 else (wp, n)

def lock_ok(offset: int, nbytes: int, length: int) -> bool:
    """com_dx.lock_ring's acceptance test (flags 0, both out pointers given)."""
    return offset < max(1, length) and 0 < nbytes <= length
```

Checked on the laptop for length 0x4000: over every 4-aligned `wp` and `play` in `[0, 0x4000)` (16.8 million
pairs), `lock_args` either returns early (`play == wp + 4`) or gives arguments `lock_ok` accepts; with unaligned
values or `size != length`, rejected cases appear (for example `wp = 0x3fff, play = 0`, and any `wp >= length`).

## Counts

- Unblocked: 0x005ae660 (deferred) and 0x005ae6a0 (todo). 0x005ae660 is a vtable slot, so no game callers show
  in the call edges.
- Also helped: any later stream code that reads `writePos` / `size` (the same channel layout serves it).

## Open points for the desktop

- (a) or (b) for tying `size[i]` to the buffer: (a) needs only a `{key=value}` suffix on `com=` fills.
- Whether to align `positions()` for every buffer (closer to DirectSound for every caller) or only when a spec asks.
- 0x004d4790 is accepted-runtime; if its runtime skip is about the file layer, the stream handles above inherit it.
