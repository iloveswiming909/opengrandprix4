// FontManager: shared type, adopted 2026-12-11 by the desktop (production-1, laptop re-adoption) from the laptop's proposal include/gp4/types/proposed/FontManager.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt @ c4c3b27. Extents, callers, allocation
// sites and vtable slots: frozen ledger, 2026-12-08.
// The static instance at 0x00b2ec28: two owned singly linked lists, the loaded fonts (+0) and
// a second list of 0x8c-byte or larger entries (+8). No vtable.
//   static init      0x005b5350 accepted: `mov ecx, 0xb2ec28; jmp 0x5b9640`
//   constructor      0x005b9640 accepted: zeroes +0, +4, +8, +0xc; returns this
//   atexit dtor      0x005b5370 accepted: `mov ecx, 0xb2ec28; jmp 0x5b9650`
//   destructor       0x005b9650 todo: empties +8 (link +0x88, 0x005b9cc0 then 0x00446a60) and
//                    +0 (link +0x21514, 0x005cc2e0 then 0x00446a60); same walk as 0x005b96d0
//   Clear            0x005b96d0 accepted (called from 0x005b7060): the same walk, clears +0 and +4
//   load             0x005b9740 todo (called twice from 0x005be970): uses "Fonts\\" and ".gpf"
//   enumerate        0x005b96c0 todo, ledger name Fonts_EnumerateAvailable (called from 0x005b57d0,
//                    which uses "ON HDD")
// Name: confirmed by the strings "Fonts\\" and ".gpf" in the instance's load method and by the
// ledger name Fonts_EnumerateAvailable.
// Evidence: tools/laptop_class_scan.py FontManager --instance 0x00b2ec28 (build/types/classes/).
// Status words (evidence rule of 2026-12-09, re-derived by tools/laptop_class_status.py):
//   confirmed = used (r/w/a) with this width by an accepted method tied to the class (ecx = 0x00b2ec28, or the static
//   instance + k for k < 0x10, the next global 0x00b2ec38 (ruling 2026-12-09); FontNode fields: a node loaded from the font list inside such a method);
//   probable = used, but the base is neither traced nor tied; declared = declared at this offset
//   by a per-file struct and never used (a declaration is not a use); partial = used only with
//   another width; provisional = no accepted use (disassembly, specs/ or community source only).
//
// Size 0x10: the constructor zeroes four dwords, and the next global any function refers to is
// 0x00b2ec38 (frozen ledger func_globals).
#ifndef GP4_TYPES_FONTMANAGER_H
#define GP4_TYPES_FONTMANAGER_H

#include <stddef.h>
#include <stdint.h>

struct IDirect3DTexture8;

#pragma pack(push, 1)
// One loaded font. Accepted 0x005b96d0's emulator layout: nptr[0x21518] with +0x2148c a texture
// and +0x21514 the link.
// SIZE 0x21518
struct FontNode {
    uint8_t pad_000[0x2148c];      // unknown (glyph data; not yet read by accepted code)
    IDirect3DTexture8* texture;    // 0x2148c provisional | from 0x005b96d0's GP4_IMPL layout (com=IDirect3DTexture8); released by 0x005cc2e0 (todo)
    uint8_t pad_21490[0x84];       // unknown
    FontNode* next;                // 0x21514 confirmed: 0x005b96d0 (rw, decl Next21514); chain: 0x005b96d0 loads FontManager.fonts (0x000, confirmed) | list link
};

// One entry of the second list (FontManager.entries). Owner answer 2026-12-10 (5): a nested type
// like FontNode. Accepted 0x005b96d0's emulator layout: nptr[0x90] with +0x84 a pointer to a
// 0x10-byte object and +0x88 the link; each entry is emptied by 0x005b9cc0 (todo). The size is not
// known (0x90 is only the emulator's input size), so there is no SIZE annotation and no sizeof assert.
struct FontListEntry {
    uint8_t pad_000[0x84];         // unknown (not yet read by accepted code)
    void* unk_084;                 // 0x084 provisional | from 0x005b96d0's GP4_IMPL layout (nptr[0x10]); not used by accepted code
    FontListEntry* next;           // 0x088 confirmed: 0x005b96d0 (r, decl Next88); chain: 0x005b96d0 loads FontManager.entries (0x008, confirmed) | list link
};

// SIZE 0x10
struct FontManager {
    FontNode* fonts;               // 0x000 confirmed: 0x005b9640 (w), 0x005b96d0 (rw) | head of the font list
    uint32_t unk_004;              // 0x004 confirmed: 0x005b9640 (w), 0x005b96d0 (w) | cleared with the font head (a count or tail; not read by accepted code)
    FontListEntry* entries;        // 0x008 confirmed: 0x005b9640 (w), 0x005b96d0 (rw) | list linked at entry+0x88; each entry is emptied by 0x005b9cc0
    uint32_t unk_00c;              // 0x00c confirmed: 0x005b9640 (w) | zeroed by the constructor only
};
#pragma pack(pop)

static_assert(offsetof(FontNode, texture) == 0x2148c, "FontNode::texture");
static_assert(offsetof(FontNode, next) == 0x21514, "FontNode::next");
static_assert(sizeof(FontNode) == 0x21518, "sizeof FontNode");
static_assert(offsetof(FontListEntry, unk_084) == 0x84, "FontListEntry::unk_084");
static_assert(offsetof(FontListEntry, next) == 0x88, "FontListEntry::next");
static_assert(offsetof(FontManager, fonts) == 0x0, "FontManager::fonts");
static_assert(offsetof(FontManager, unk_004) == 0x4, "FontManager::unk_004");
static_assert(offsetof(FontManager, entries) == 0x8, "FontManager::entries");
static_assert(offsetof(FontManager, unk_00c) == 0xc, "FontManager::unk_00c");
static_assert(sizeof(FontManager) == 0x10, "sizeof FontManager");

#endif  // GP4_TYPES_FONTMANAGER_H
