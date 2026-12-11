# Model: the font manager at 0x00b2ec28 (L8, session 25)

Draft for the desktop to test and adopt. Nothing here is wired into `gp4re/` or `specs/`. The layouts at the end are
proposals in the `specs/layouts/` JSON dialect, kept here, outside the fence.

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
2. **Family search** (0x005b9789-0x005b97f6): `this->cursor_c = this->families`; walk the list linked at `entry+0x88`
   and compare `family` with the string at `*(char**)(entry+0x80)` (an inlined `strcmp`). A NULL `family`, an empty
   list or no match returns **0** (0x005b97f8). On a match, `cursor_c` holds the entry.
3. **Size pick**: `S = 0x005b9d80(entry, px)` (accepted). It walks `{int size; node* next}` nodes from `entry+0x84`
   and returns the `size` with the smallest signed `px - size`. Strictly smaller wins, so the first node wins ties;
   with one node it is always that node's size. Then `this->scale = size * 1000 / S` (float, `this+0x10`,
   0x005b9809-0x005b9826).
4. **Key**: `key = *(char**)0x9ed5d0 + "Fonts\" + family + sprintf("%d", S) + ".gpf"` (0x005b9829-0x005b9945;
   `[0x9ed5d0]` = 0x00b2ec3c, a run-time base-path buffer, zero in the image; "Fonts\" at 0x009ed63c, ".gpf" at
   0x009ed644).
5. **Loaded-font search** (0x005b9947-0x005b99b6): `this->cursor_4 = this->fonts`; walk the list linked at
   `node+0x21514`, comparing `key` with the inline string at `node+0x21490`. On a hit, `node+0x21510` (refcount) is
   incremented and the node is returned.
6. **Load** (0x005b99b8-0x005b9a13): `new` 0x2151c bytes (0x00446a40), construct (0x005cc280, accepted), load the
   `.gpf` (0x005cc460, todo: file I/O and D3D texture creation), and push it at the front of `fonts`
   (`node->next = head; head->prev (+0x21518) = node; fonts = node`). Returns the node.

A state in which steps 2 and 5 both hit never reaches step 6, so no file or D3D model is needed for the lookup.

## Layout facts this adds (corrections to `include/gp4/types/proposed/FontManager.h`)

From the code above, not yet in the header (the header predates these reads; a later L7 run should fold them in):

| type | offset | field | evidence |
|---|---|---|---|
| FontManager | +0x04 | loaded-font walk cursor | 0x005b98c0 (w), 0x005b9949 (r), 0x005b99aa (w) |
| FontManager | +0x0c | family walk cursor; the matched entry | 0x005b9797 (w), 0x005b97e7 (w), 0x005b97f1 (r) |
| FontManager | +0x10 | `float scale` of the last lookup | 0x005b9826 (w); read as the global 0x00b2ec38 by 0x005be970 at 0x005bea22. **The manager is at least 0x14 bytes**: the header's size 0x10 came from "next referred global 0x00b2ec38", which is this field |
| FontListEntry | +0x80 | `char* family` | 0x005b97ac |
| FontListEntry | +0x84 | `SizeNode* sizes` (`{int size; SizeNode* next}`) | 0x005b9d81 (accepted 0x005b9d80) |
| FontNode | size | **0x2151c**, not 0x21518 | `push 0x2151c; call 0x446a40` at 0x005b99b8 |
| FontNode | +0x00 | `int16 glyphIndex[0xffff]` (char -> glyph; negative = none) | 0x005cc3c9; zeroed by 0x005cc280 (0x7fff dwords + 1 word) |
| FontNode | +0x20000 | `Glyph glyphs[256]`, 20 bytes each; `float advance` at glyph+0x10 | 0x005cc3e1 (`fld [ecx+edx*4+0x20010]`, edx = 5*index); 0x500 dwords zeroed by 0x005cc280 |
| FontNode | +0x21480 | `float height` | 0x005cc430 (accepted, returns it); zeroed by 0x005cc280 |
| FontNode | +0x21484, +0x21488 | unknown, zeroed by the constructor | 0x005cc2b0, 0x005cc2b6 |
| FontNode | +0x21490 | `char key[0x80]` (the path built in step 4) | 0x005b9953 |
| FontNode | +0x21510 | `int refcount` (1 after construction) | 0x005cc290, 0x005b9986-0x005b9992 |
| FontNode | +0x21518 | `FontNode* prev` | 0x005b9a08; zeroed at 0x005cc2c2 |

A missing glyph (index < 0) gives the float at 0x005fa0c4, which is 0.0 (0x005cc3d2).

## The model: a state in which every lookup hits

One family entry and one loaded font. The family name and the caller's name are both the **empty string**: that is
the one name a generated input can match without string aliasing. The base path at 0x00b2ec3c is zero, so the key
is `"Fonts\" + "" + str(S) + ".gpf"`.

- `0x00b2ec28` FontManager: `fonts` -> node N, `families` -> entry E, `+0x10 scale` any float (it is rewritten).
- E (0x8c bytes): `+0x80` -> a zero byte; `+0x84` -> size node {S, NULL}; `+0x88` NULL.
- N (0x2151c bytes): `glyphIndex` zero (every char -> glyph 0) except a few negative entries, so that both
  0x005cc3c0 paths run; glyph 0 `advance` from a small set (for example 4.0, 8.0, 16.0); `height` 16.0;
  `key` = `"Fonts\%d.gpf" % S`; `refcount` 1; `next` and `prev` NULL; texture (+0x2148c) left for the next
  model if 0x005beaa0 draws.
- `0x00b2ec3c` (base path): zero.
- The caller's family-name argument: a pointer to a zero byte. For 0x005c0020 that is the label object's
  font-name field in the desktop's v3.cpp spec; for direct callers, the argument itself.

With a different, non-empty name, `strcmp` needs the same bytes on both sides. The dialect has `alias` for
globals; a field-level alias (the name argument pointing into E's name buffer) would allow names like
"Arial", which is how the game's style table at 0x00b36ab8 supplies them (0x005b9520 gives the name at the callers
0x005c9305 and 0x005d2b26).

### Python sketch (not wired into gp4re)

```python
"""Font-manager state for the emulator: every FontManager::GetFont (0x005b9740) call hits a loaded font.

The sketch writes into a flat memory: mem.write(addr, bytes) and mem.alloc(size) -> addr are whatever the
desktop's emulator offers.
"""
import struct

FM = 0x00B2EC28          # FontManager instance (static)
BASE_PATH = 0x00B2EC3C   # *(char**)0x009ed5d0: the run-time base path, zero means ""
NODE_SIZE = 0x2151C      # new FontNode (push 0x2151c at 0x005b99b8)
ENTRY_SIZE = 0x8C        # FontListEntry: at least +0x88 + 4

def font_manager_state(mem, size_px=16, advance=8.0, height=16.0, missing=(0x20,)):
    """Populate the manager; returns (entry, node, name_ptr). Pass name_ptr as the family argument."""
    name = mem.alloc(4)                      # "" : zero bytes (matches E's name and keeps the key short)
    mem.write(name, b"\0\0\0\0")
    sizes = mem.alloc(8)                     # SizeNode {int size; SizeNode* next}
    mem.write(sizes, struct.pack("<iI", size_px, 0))
    entry = mem.alloc(ENTRY_SIZE)
    e = bytearray(ENTRY_SIZE)
    struct.pack_into("<III", e, 0x80, name, sizes, 0)   # family, sizes, next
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
    struct.pack_into("<IIIIf", m, 0, node, 0, entry, 0, 1.0)  # fonts, cursor4, families, cursorC, scale
    mem.write(FM, bytes(m))
    mem.write(BASE_PATH, b"\0")
    return entry, node, name
```

### The same state as layout drafts (`specs/layouts/` dialect)

```json
{
  "_evidence": "docs/laptop/models/font-manager.md: FontManager::GetFont (0x005b9740) hits on family '' and key 'Fonts\\16.gpf'",
  "globals": [
    {"addr": "0x00b2ec28", "type": "ptr", "size": "0x2151c", "fill": "layout=fontnode_model"},
    {"addr": "0x00b2ec30", "type": "ptr", "size": "0x8c",    "fill": "layout=fontentry_model"},
    {"addr": "0x00b2ec38", "type": "f32", "values": [1.0]},
    {"addr": "0x00b2ec3c", "type": "u8",  "values": [0]}
  ]
}
```

`fontentry_model`: size 0x8c, fill zero; `+0x80` ptr to 4 zero bytes; `+0x84` ptr to 8 bytes `{u32 16, u32 0}`;
`+0x88` u32 0. `fontnode_model`: size 0x2151c, fill zero; `+0x20010` f32 values [4.0, 8.0, 16.0]; `+0x21480` f32
[16.0]; `+0x21490` the bytes of `Fonts\16.gpf` (needs a string or byte-list field; the dialect has `prefix` and
`pattern`, which may serve); `+0x21510` u32 [1]. The two pointer fields of the entry need nested ptr fields with
their own layouts. Both are within what `input_layouts.global_buffers` builds from the keys listed in
`specs/layouts/`, as far as the laptop can tell from the key counts; the desktop knows the exact syntax.

## Open points for the desktop

- After the lookup hits, 0x005beaa0 may reach the node's texture (+0x2148c, `IDirect3DTexture8*`) or the texture
  managers 0x00b36ab8 / 0x00b36ac0 (named in 0x005c0020's deferral note). That is a COM model of its own, and the
  next run will show whether it is needed.
- `[0x9ed5b8]` (800) is image data, so `px` varies only with the size argument. With one size node the pick is fixed
  anyway.
- If the emulator generates the family-name argument freely, the lookup misses again (step 2 returns 0). The name
  must be pinned to the empty string, or aliased to E's name.
