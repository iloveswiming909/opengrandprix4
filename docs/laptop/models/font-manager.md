# Model: the font manager at 0x00b2ec28 (L8, session 25)

**Adopted 2026-12-11 by the desktop** (production 3, L4, commit 8b54323): the header is
`include/gp4/types/FontManager.h` (FontManager 0x14, FontNode 0x2151c, FontListEntry 0x8c, FontSizeNode, FontGlyph),
the layouts are `specs/layouts/fontmgr_00b2ec28.json` and its parts (`fontentry_*`, `fontnode_*`, `fontsizes_*`,
`fontname_00b2ec28`, `fonttext_00b2ec28`) plus `fontstyles_00b36ab8.json` for the style list. Result: 0x005d2ac0
accepted; 0x005bff30, 0x005c0020, 0x005d2a10, 0x005d5960 and 0x005d72b0 requeued; the font spec noted on 22 todo
functions within three levels of GetFont (`docs/SESSION-2026-12-11-desktop-p3.md`, L4). This page was brought up to
date with the adopted version in laptop session 26 (2026-12-17); `include/gp4/types/proposed/FontManager.h` is now
the adopted text. Field names below are the adopted ones.

## Why this one first

Of the four L8 blockers, the font manager blocks the most functions. The count uses the frozen ledger's call edges,
up to three call levels above a direct user, with states per `progress/ledger.txt` @ 8eab58a:

| blocker | todo | deferred | accepted-runtime | total |
|---|---|---|---|---|
| font manager 0x00b2ec28 (8 direct users) | 45 | 3 | 0 | **48** |
| wall clock (`GetSystemTimeAsFileTime`, 2 direct users) | 18 | 0 | 5 | 23 |
| DirectSound (`dsound.dll` ordinals #2 and #11) | 5 | 2 | 0 | 7 |
| DirectSound `Lock` (a COM call; 0x005ae660 -> 0x005ae6a0) | not countable from edges | 1 | | |

It is also the only blocker that two deferral notes name: 0x005c0020 (`docs/laptop/r5-ledger.jsonl`, "globals layout
for the font manager 0x00b2ec28 ...") and 0x005bff30 (`docs/SESSION-2026-12-10-desktop.md`, phase 3: "needs a
font-manager/string-list layout").

## The failure

Every text-label path ends in `0x005be970` (todo), which looks two fonts up by name and keeps the results:

    0x005be9fd  call 0x5b9740 (ecx = 0xb2ec28)  -> [esi+0x138]
    0x005bea13  call 0x5b9740 (ecx = 0xb2ec28)  -> [esi+0x13c]
    0x005bea22  mov edx, [0xb2ec38]             -> [esi+0x1bc]   (the manager's +0x10, written by the lookup)

Chains: 0x005c0020 -> 0x005d0540 / 0x005d0200 -> 0x005bd760 -> 0x005be970. 0x005bff30 -> 0x005cf850 (constructor;
its glyph widths come from the font argument via 0x005cc3c0). In the image the manager is zero (BSS), so the lookup
returns NULL. The callers do not test the result: `0x005beaa0` (3,100 bytes) and the glyph readers fault at
0x005cc3c9 (`mov ax, [ecx+eax*2]`) and 0x005cc430 (`fld [ecx+0x21480]`).

## Behaviour of the lookup, `FontManager::GetFont` (0x005b9740, todo, thiscall, `ret 8`)

Arguments: `const char* family`, `float size`. Steps (addresses are the instructions):

1. `px = ftol(size * [0x9ed5b8] * 1/640 * 1000)` (0x005b975b-0x005b9784; `[0x9ed5b8]` is the int 800, the screen width
   in the image; 0x005daabc is the CRT `_ftol`).
2. **Family search** (0x005b9789-0x005b97f6): `entryCursor = entries`; walk the list linked at `entry->next`
   (+0x88) and compare `family` with the string at `entry->family` (+0x80, an inlined `strcmp`). The constructor
   0x005b9ca0 points `family` at the entry's own inline `name` (+0x00), so the name lives in the entry. A NULL
   `family`, an empty list or no match returns **0** (0x005b97f8). On a match, `entryCursor` holds the entry.
3. **Size pick**: `S = 0x005b9d80(entry, px)` (accepted). It walks `FontSizeNode {int size; next}` from
   `entry->sizes` (+0x84) and returns the `size` with the smallest signed `px - size`, **counting only differences
   below 99999** (desktop correction): with px = 1250 * size, a size argument of 80 or more gives S = 0. Strictly
   smaller wins, so the first node wins ties. Then `scale = size * [0x9ed5b8]/640 * 1000 / S` (float, +0x10,
   0x005b9809-0x005b9826).
4. **Key**: `key = *(char**)0x9ed5d0 + "Fonts\" + family + sprintf("%d", S) + ".gpf"` (0x005b9829-0x005b9945; the
   number is written by 0x005db088 with the format `"%d"` at 0x00642998;
   `[0x9ed5d0]` = 0x00b2ec3c, a run-time base-path buffer, zero in the image; "Fonts\" at 0x009ed63c, ".gpf" at
   0x009ed644).
5. **Loaded-font search** (0x005b9947-0x005b99b6): `fontCursor = fonts`; walk the list linked at
   `node->next` (+0x21514), comparing `key` with the inline `node->key` (+0x21490). On a hit, `node->refcount`
   (+0x21510) is incremented and the node is returned.
6. **Load** (0x005b99b8-0x005b9a13): `new` 0x2151c bytes (0x00446a40), construct (0x005cc280, accepted), load the
   `.gpf` (0x005cc460, todo: file I/O and D3D texture creation), and push it at the front of `fonts`
   (`node->next = head; head->prev (+0x21518) = node; fonts = node`). Returns the node. On generated inputs this
   path also reads uninitialised stack (desktop finding): a hidden input, not only a missing file/D3D model.

A state in which steps 2 and 5 both hit never reaches step 6, so no file or D3D model is needed for the lookup.

## Layout facts (as adopted in `include/gp4/types/FontManager.h`)

| type | offset | field | evidence |
|---|---|---|---|
| FontManager | +0x00 / +0x04 | `fonts`, `fontCursor` (loaded-font list, walk cursor) | 0x005b9640, 0x005b96d0; cursor 0x005b98c0 (w), 0x005b9949 (r), 0x005b99aa (w) |
| FontManager | +0x08 / +0x0c | `entries`, `entryCursor` (family list, walk cursor) | 0x005b9640, 0x005b96d0; cursor 0x005b9797 (w), 0x005b97e7 (w), 0x005b97f1 (r) |
| FontManager | +0x10 | `float scale` of the last lookup; **size 0x14** | 0x005b9826 (w); read as the global 0x00b2ec38 by 0x005be970 (0x005bea22) and 0x005c92f0 (0x005c9327) |
| FontListEntry | +0x00 | `char name[0x80]`, the inline family name | 0x005b9a40 (rep movs at 0x005b9c39) |
| FontListEntry | +0x80 | `char* family`, points at its own `name` | 0x005b9ca2 (accepted ctor 0x005b9ca0: = this), 0x005b97ac |
| FontListEntry | +0x84 / +0x88 | `FontSizeNode* sizes`, `next`; **size 0x8c** (`push 0x8c` at 0x005b9bea) | 0x005b9d81 (accepted 0x005b9d80); 0x005b96d0 |
| FontSizeNode | +0x0 / +0x4 | `int size`, `next` (8 bytes, 0x005b9d10) | 0x005b9d52, 0x005b9d98 |
| FontNode | size | **0x2151c** | `push 0x2151c; call 0x446a40` at 0x005b99b8 |
| FontNode | +0x00 | `int16 glyphIndex[0x10000]` (char -> glyph; negative = none, 0.0 from 0x005fa0c4) | 0x005cc3c9 |
| FontNode | +0x20000 | `FontGlyph glyphs[256]` (0x14 each; `float advance` at +0x10) | 0x005cc3e1 (`fld [ecx+edx*4+0x20010]`, edx = 5*index) |
| FontNode | +0x21480 | `float height` | 0x005cc430 (accepted) |
| FontNode | +0x21484, +0x21488 | `unk_21484`, `unk_21488`, zeroed by the constructor | 0x005cc2b0, 0x005cc2b6 |
| FontNode | +0x2148c | `IDirect3DTexture8* texture` | released by 0x005cc2e0; layout `com=IDirect3DTexture8` |
| FontNode | +0x21490 | `char key[0x80]` (the path of step 4) | 0x005b9953 |
| FontNode | +0x21510 / +0x21514 / +0x21518 | `refcount`, `next`, `prev` | 0x005cc290, 0x005b9986; 0x005b96d0; 0x005b9a08 |

### Corrections the desktop made to this model (8b54323)

- FontListEntry is 0x8c bytes with the name **inline** at +0x00; +0x80 points back at it. Session 25's sketch
  pointed +0x80 at a separate buffer, which works for the lookup but is not the game's shape.
- The size pick ignores differences of 99999 or more, so S = 0 (and the lookup misses) for size arguments of 80 and up.
- The load path reads uninitialised stack on generated inputs, so it is a hidden input as well as a file/D3D model.
- `[0x5fa0c8]` (1/640) and `[0x5fa0e8]` (1000.0) are the two constants of the px formula.

## The model as adopted: every lookup hits

The desktop's layout `fontmgr_00b2ec28` goes beyond session 25's single empty name. Family names are drawn from
`''`, `'A'` and `'AA'` (`fontname_00b2ec28`); the family list is head (one of the three) -> `'A'` -> `'AA'` -> `''`,
and the loaded-font list is head (a key drawn dword by dword, sometimes a miss) -> `Fonts\A16.gpf` ->
`Fonts\AA16.gpf` -> `Fonts\16.gpf`. So every name drawn finds its entry and its node, and the two-byte `strcmp`
loops run on equal non-empty names. Every size node holds 16, so S = 16. The base path 0x00b2ec3c is pinned to `''`.
`fontmgr_miss_00b2ec28` adds GetFont's own empty-list and no-match paths (its callers never take them).
`fontstyles_00b36ab8` supplies the names through the style list that 0x005b9520 reads.

### Python sketch (session 25, corrected to the adopted shape; not wired into gp4re)

```python
"""Font-manager state for the emulator: every FontManager::GetFont (0x005b9740) call hits a loaded font.

The sketch writes into a flat memory: mem.write(addr, bytes) and mem.alloc(size) -> addr are whatever the
emulator offers. The adopted layouts (specs/layouts/fontmgr_00b2ec28.json) are the authority; this is the
single-name ('') case of them.
"""
import struct

FM = 0x00B2EC28          # FontManager instance (static), 0x14 bytes
BASE_PATH = 0x00B2EC3C   # *(char**)0x009ed5d0: the run-time base path, zero means ""
NODE_SIZE = 0x2151C      # FontNode (push 0x2151c at 0x005b99b8)
ENTRY_SIZE = 0x8C        # FontListEntry (push 0x8c at 0x005b9bea)

def font_manager_state(mem, size_px=16, advance=8.0, height=16.0, missing=(0x20,)):
    """Populate the manager; returns (entry, node). Pass entry (its inline name '') as the family argument."""
    sizes = mem.alloc(8)                     # FontSizeNode {int size; FontSizeNode* next}
    mem.write(sizes, struct.pack("<iI", size_px, 0))
    entry = mem.alloc(ENTRY_SIZE)
    e = bytearray(ENTRY_SIZE)                # name[0x80] = "" (zero)
    struct.pack_into("<III", e, 0x80, entry, sizes, 0)   # family -> own name, sizes, next
    mem.write(entry, bytes(e))

    node = mem.alloc(NODE_SIZE)
    n = bytearray(NODE_SIZE)                 # glyphIndex all 0: every char maps to glyph 0
    for ch in missing:                       # a few chars with no glyph: 0x005cc3c0's 0.0 path
        struct.pack_into("<h", n, 2 * ch, -1)
    struct.pack_into("<f", n, 0x20000 + 0x10, advance)  # glyph 0 advance
    struct.pack_into("<f", n, 0x21480, height)
    key = (b"Fonts\\" + str(size_px).encode() + b".gpf")[:0x7F]
    n[0x21490:0x21490 + len(key)] = key
    struct.pack_into("<i", n, 0x21510, 1)    # refcount
    struct.pack_into("<II", n, 0x21514, 0, 0)  # next, prev
    mem.write(node, bytes(n))

    m = bytearray(0x14)
    struct.pack_into("<IIIIf", m, 0, node, 0, entry, 0, 1.0)  # fonts, fontCursor, entries, entryCursor, scale
    mem.write(FM, bytes(m))
    mem.write(BASE_PATH, b"\0")
    return entry, node
```

Session 25's JSON layout draft is dropped: the adopted `specs/layouts/font*_00b2ec28.json` replace it.

## Open points (session 25; status 2026-12-17)

- The texture after a hit: **answered.** The node's `texture` (+0x2148c) is a modelled `IDirect3DTexture8`
  (`fontnode_hit_00b2ec28`, `com=IDirect3DTexture8`), and 0x00b36ab8 turned out to be the keyed style list that
  supplies family names (`fontstyles_00b36ab8`), not a texture manager.
- `[0x9ed5b8]` (800) is image data, so `px` varies only with the size argument; the adopted layouts hold every size
  node at 16, so the pick is fixed as long as the size argument stays below 80.
- The family-name argument: **answered.** The desktop pins it to `''`, `'A'` or `'AA'` (`fontname_00b2ec28`) and
  holds an entry and a node for each, instead of the single empty name or a field alias proposed here.
- Still open: the load path (step 6), which needs a `.gpf` file model, D3D texture creation and the uninitialised
  stack read. No deferral names it yet.
