// FontManager: proposed shared type (laptop draft, not yet compiled; see docs/types/README.md).
// Corrected 2026-12-11 (L4, desktop) from the laptop's font-manager model (docs/laptop/models/font-manager.md,
// commit fafd6f7), each claim re-read in GP4.exe's disassembly: FontManager is 0x14 bytes (+0x4/+0xc are the
// walk cursors of FontManager::GetFont 0x005b9740, +0x10 the scale it writes), FontNode is 0x2151c bytes
// (glyph table, height, key, refcount, prev), FontListEntry is 0x8c bytes with an inline name and a size list.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt @ c4c3b27. Extents, callers, allocation
// sites and vtable slots: frozen ledger, 2026-12-08.
// The static instance at 0x00b2ec28: two owned singly linked lists, the loaded fonts (+0) and
// the font families (+8, 0x8c-byte entries). No vtable.
//   static init      0x005b5350 accepted: `mov ecx, 0xb2ec28; jmp 0x5b9640`
//   constructor      0x005b9640 accepted: zeroes +0, +4, +8, +0xc; returns this
//   atexit dtor      0x005b5370 accepted: `mov ecx, 0xb2ec28; jmp 0x5b9650`
//   destructor       0x005b9650 todo: empties +8 (link +0x88, 0x005b9cc0 then 0x00446a60) and
//                    +0 (link +0x21514, 0x005cc2e0 then 0x00446a60); same walk as 0x005b96d0
//   Clear            0x005b96d0 accepted (called from 0x005b7060): the same walk, clears +0 and +4
//   GetFont          0x005b9740 todo (thiscall, ret 8: const char* family, float size; called twice from
//                    0x005be970 and once each from 0x005c92f0 and 0x005d2af0): uses "Fonts\\" and ".gpf".
//                    px = ftol(size * [0x9ed5b8] * 1/640 * 1000); walks the families (+8, cursor +0xc) for
//                    strcmp(entry->family, family) == 0 (NULL family, empty list or no match: returns 0);
//                    S = 0x005b9d80(entry, px); scale (+0x10) = size * [0x9ed5b8]/640 * 1000 / S;
//                    key = *(char**)0x9ed5d0 + "Fonts\\" + family + sprintf("%d", S) + ".gpf";
//                    walks the fonts (+0, cursor +4) for strcmp(node->key, key) == 0 (hit: ++refcount,
//                    returns the node); a miss allocates 0x2151c bytes, 0x005cc280, Font_Create 0x005cc460,
//                    pushes the node at the head (node->next = head; head->prev = node)
//   enumerate        0x005b96c0 deferred thunk to 0x005b9a40 (todo), ledger name Fonts_EnumerateAvailable
//                    (called from 0x005b57d0, which uses "ON HDD"): FindFirstFileA/FindNextFileA, `push 0x8c`
//                    for a new FontListEntry (constructor 0x005b9ca0), 0x005b9d10 adds a size node (`push 8`)
// Name: confirmed by the strings "Fonts\\" and ".gpf" in the instance's load method and by the
// ledger name Fonts_EnumerateAvailable. FontNode, FontListEntry, FontSizeNode and FontGlyph are role names
// for nested records (no vtable, no string; owner answer 2026-12-10 (5): nested types like FontNode).
// Evidence: tools/laptop_class_scan.py FontManager --instance 0x00b2ec28 (build/types/classes/).
// Status words (evidence rule of 2026-12-09, re-derived by tools/laptop_class_status.py):
//   confirmed = used (r/w/a) with this width by an accepted method tied to the class (ecx = 0x00b2ec28, or the static
//   instance + k for k < 0x10, the next global 0x00b2ec38 (ruling 2026-12-09); FontNode fields: a node loaded from the font list inside such a method);
//   probable = used, but the base is neither traced nor tied; declared = declared at this offset
//   by a per-file struct and never used (a declaration is not a use); partial = used only with
//   another width; provisional = no accepted use (disassembly, specs/ or community source only).
//
// Size 0x14: the constructor zeroes four dwords, GetFont writes the float at +0x10 (0x005b9826), which
// 0x005be970 (0x005bea22) and 0x005c92f0 (0x005c9327) read as the global 0x00b2ec38; the next global,
// 0x00b2ec3c, is a separate buffer (the base path *(char**)0x009ed5d0 points at).
#ifndef GP4_TYPES_PROPOSED_FONTMANAGER_H
#define GP4_TYPES_PROPOSED_FONTMANAGER_H

#include <stddef.h>
#include <stdint.h>

struct IDirect3DTexture8;

#pragma pack(push, 1)
// One glyph record of a loaded font (FontNode.glyphs). Only the advance is read so far.
// SIZE 0x14
struct FontGlyph {
    uint8_t pad_00[0x10];          // unknown (zeroed by 0x005cc280 with the whole table)
    float advance;                 // 0x10 provisional | 0x005cc3e1 (accepted 0x005cc3c0: fld [ecx+edx*4+0x20010], edx = 5*index) | glyph width
};

// One loaded font. new 0x2151c bytes at 0x005b99b8, constructed by 0x005cc280 (accepted), loaded by
// Font_Create 0x005cc460 (todo); found by GetFont 0x005b9740 through its key.
// SIZE 0x2151c
struct FontNode {
    int16_t glyphIndex[0x10000];   // 0x00000 provisional | 0x005cc3c9 (accepted 0x005cc3c0: mov ax, [ecx+eax*2], eax = char & 0xffff); character -> glyph, negative = no glyph (0x005cc3d2 returns 0.0 from 0x005fa0c4); 0x005cc280 zeroes the first 0xffff entries | gp4: lo=-1 hi=255
    FontGlyph glyphs[256];         // 0x20000 provisional | 0x005cc3e1; 0x500 dwords zeroed by 0x005cc280
    uint8_t pad_21400[0x80];       // unknown
    float height;                  // 0x21480 provisional | 0x005cc430 (accepted, returns it); zeroed by 0x005cc280
    uint32_t unk_21484;            // 0x21484 provisional | zeroed by 0x005cc280 (0x005cc2b0)
    uint32_t unk_21488;            // 0x21488 provisional | zeroed by 0x005cc280 (0x005cc2b6)
    IDirect3DTexture8* texture;    // 0x2148c provisional | from 0x005b96d0's GP4_IMPL layout (com=IDirect3DTexture8); released by 0x005cc2e0 (todo); zeroed by 0x005cc280 | gp4: size=16 fill="com=IDirect3DTexture8"
    char key[0x80];                // 0x21490 provisional | 0x005b9953 (GetFont compares it with base + "Fonts\\" + family + S + ".gpf")
    int32_t refcount;              // 0x21510 provisional | 0x005cc290 (1 after construction), 0x005b9986-0x005b9992 (++ on a GetFont hit)
    FontNode* next;                // 0x21514 confirmed: 0x005b96d0 (rw, decl Next21514); chain: 0x005b96d0 loads FontManager.fonts (0x000, confirmed) | list link
    FontNode* prev;                // 0x21518 provisional | 0x005b9a08 (GetFont: head->prev = new node); zeroed by 0x005cc280 (0x005cc2c2)
};

// One size a font family is available in: new 8 bytes in 0x005b9d10 (accepted), constructor 0x005bbae0;
// pushed at the head of FontListEntry.sizes.
// SIZE 0x8
struct FontSizeNode {
    int32_t size;                  // 0x0 probable | 0x005b9d52 (w, accepted 0x005b9d10), 0x005b9d98 (r, accepted 0x005b9d80: picks the size with the smallest signed px - size, below 99999)
    FontSizeNode* next;            // 0x4 probable | 0x005b9d5e (w, 0x005b9d10), 0x005b9da6 (r, 0x005b9d80), 0x005b9cce (r, accepted 0x005b9cc0)
};

// One font family (FontManager.entries): new 0x8c bytes at 0x005b9bea (in 0x005b9a40), constructor 0x005b9ca0
// (accepted) sets family = the entry's own address (the inline name) and sizes = 0; 0x005b9a40 copies the
// family name into it. Each entry is emptied by 0x005b9cc0 (accepted: frees the size list).
// SIZE 0x8c
struct FontListEntry {
    char name[0x80];               // 0x000 provisional | written by 0x005b9a40 (todo, rep movs at 0x005b9c39 through +0x80) | the family name
    char* family;                  // 0x080 probable: 0x005b9ca2 (w, accepted ctor 0x005b9ca0: = this), 0x005b97ac (r, GetFont), 0x005b9b85 (r, 0x005b9a40); no chain: no tied FontManager method that uses it reads FontManager.entries (0x008) | points at name
    FontSizeNode* sizes;           // 0x084 probable: 0x005b9ca8 (w, accepted 0x005b9ca0), 0x005b9d81 (r, accepted 0x005b9d80), 0x005b9cc4 (rw, accepted 0x005b9cc0); no chain: no tied FontManager method that uses it reads FontManager.entries (0x008) | head of the size list
    FontListEntry* next;           // 0x088 confirmed: 0x005b96d0 (r, decl Next88); chain: 0x005b96d0 loads FontManager.entries (0x008, confirmed) | list link
};

// SIZE 0x14
struct FontManager {
    FontNode* fonts;               // 0x000 confirmed: 0x005b9640 (w), 0x005b96d0 (rw) | head of the font list
    FontNode* fontCursor;          // 0x004 confirmed: 0x005b9640 (w), 0x005b96d0 (w) | walk cursor of GetFont's key search (0x005b98c0 w, 0x005b9949 r, 0x005b99aa w; 0 after a hit)
    FontListEntry* entries;        // 0x008 confirmed: 0x005b9640 (w), 0x005b96d0 (rw) | list linked at entry+0x88; each entry is emptied by 0x005b9cc0
    FontListEntry* entryCursor;    // 0x00c confirmed: 0x005b9640 (w) | walk cursor of the family search (GetFont 0x005b9797 w, 0x005b97e7 w, 0x005b97f1 r; 0x005b9a40 0x005b9b79): the matched entry
    float scale;                   // 0x010 provisional | GetFont 0x005b9826 (fstp: size * [0x9ed5b8]/640 * 1000 / S); read as 0x00b2ec38 by 0x005be970 (0x005bea22) and 0x005c92f0 (0x005c9327)
};
#pragma pack(pop)

static_assert(offsetof(FontGlyph, advance) == 0x10, "FontGlyph::advance");
static_assert(sizeof(FontGlyph) == 0x14, "sizeof FontGlyph");
static_assert(offsetof(FontNode, glyphIndex) == 0x0, "FontNode::glyphIndex");
static_assert(offsetof(FontNode, glyphs) == 0x20000, "FontNode::glyphs");
static_assert(offsetof(FontNode, height) == 0x21480, "FontNode::height");
static_assert(offsetof(FontNode, unk_21484) == 0x21484, "FontNode::unk_21484");
static_assert(offsetof(FontNode, unk_21488) == 0x21488, "FontNode::unk_21488");
static_assert(offsetof(FontNode, texture) == 0x2148c, "FontNode::texture");
static_assert(offsetof(FontNode, key) == 0x21490, "FontNode::key");
static_assert(offsetof(FontNode, refcount) == 0x21510, "FontNode::refcount");
static_assert(offsetof(FontNode, next) == 0x21514, "FontNode::next");
static_assert(offsetof(FontNode, prev) == 0x21518, "FontNode::prev");
static_assert(sizeof(FontNode) == 0x2151c, "sizeof FontNode");
static_assert(offsetof(FontSizeNode, size) == 0x0, "FontSizeNode::size");
static_assert(offsetof(FontSizeNode, next) == 0x4, "FontSizeNode::next");
static_assert(sizeof(FontSizeNode) == 0x8, "sizeof FontSizeNode");
static_assert(offsetof(FontListEntry, name) == 0x0, "FontListEntry::name");
static_assert(offsetof(FontListEntry, family) == 0x80, "FontListEntry::family");
static_assert(offsetof(FontListEntry, sizes) == 0x84, "FontListEntry::sizes");
static_assert(offsetof(FontListEntry, next) == 0x88, "FontListEntry::next");
static_assert(sizeof(FontListEntry) == 0x8c, "sizeof FontListEntry");
static_assert(offsetof(FontManager, fonts) == 0x0, "FontManager::fonts");
static_assert(offsetof(FontManager, fontCursor) == 0x4, "FontManager::fontCursor");
static_assert(offsetof(FontManager, entries) == 0x8, "FontManager::entries");
static_assert(offsetof(FontManager, entryCursor) == 0xc, "FontManager::entryCursor");
static_assert(offsetof(FontManager, scale) == 0x10, "FontManager::scale");
static_assert(sizeof(FontManager) == 0x14, "sizeof FontManager");

#endif  // GP4_TYPES_PROPOSED_FONTMANAGER_H
