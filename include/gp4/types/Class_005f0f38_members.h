// Class_005f0f38_members: shared type, adopted 2026-12-19 by the desktop (laptop sessions 32-36 re-adoption) from the laptop's proposal include/gp4/types/proposed/Class_005f0f38_members.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Member types of the 0x005f0f38 family (laptop draft, not yet compiled; see docs/types/README.md).
// Function states: state per progress/ledger.txt (tools/laptop_freshness.py). Extents and disassembly: frozen
// ledger, 2026-12-08, and GP4.exe. Written by hand (laptop session 29) from the disassembly listed below.
// Not a class header: tools/laptop_class_status.py does not rewrite it, and every member stays provisional.
#ifndef GP4_TYPES_CLASS_005F0F38_MEMBERS_H
#define GP4_TYPES_CLASS_005F0F38_MEMBERS_H

#include <stddef.h>
#include <stdint.h>

#pragma pack(push, 1)
// Member_004d3940: the embedded member of Class_005f0e54 at +0x78 (one vtable, 0x005f0efc, one slot).
// Constructor 0x004d3940 (accepted): stores the vtable, then in 21 iterations clears a dword at +0x08+4i, a word
// at +0x5c+2i and a word at +0x86+2i to 0xffff and zeroes a 0x20-byte record at +0xb0+0x20*i. Its per-file
// struct Unknown_004d3940 declares this same layout (Words08, Marks5c, Marks86, Blocks0b0).
// Destructor body 0x004d39c0 (accepted): stores the vtable only. Slot 0 0x004d39a0 (accepted) is the deleting
// destructor; the method 0x004d39d0 (todo) is called on the member by Class_005f0e54's slot 1 0x004cd6f0.
// Size 0x354: bounded above by Class_005f0e54's next field at +0x3cc (0x78 + 0x354); the constructor's farthest
// store is +0x34f, so the last four bytes may be alignment padding.
struct Member_004d3940 {
    const void* vtable;        // 0x000 provisional: 0x004d3940 (accepted) stores 0x005f0efc
    uint8_t pad_004[0x4];
    uint32_t values_008[21];   // 0x008 provisional: +0x08..+0x58, cleared by 0x004d3940 (accepted; decl Words08)
    uint16_t words_05c[21];    // 0x05c provisional: +0x5c..+0x84, set to 0xffff by 0x004d3940 (accepted; decl Marks5c)
    uint16_t words_086[21];    // 0x086 provisional: +0x86..+0xae, set to 0xffff by 0x004d3940 (accepted; decl Marks86)
    uint8_t records_0b0[0x2a0]; // 0x0b0 provisional: 21 records of 0x20 bytes, each cleared by 0x004d3940
                             //   (accepted; decl Blocks0b0)
    uint8_t pad_350[0x4];      // 0x350 declared: bound only (the parent places flag_3cc at +0x78 + 0x354)
};
static_assert(offsetof(Member_004d3940, vtable) == 0x0, "Member_004d3940::vtable");
static_assert(offsetof(Member_004d3940, values_008) == 0x8, "Member_004d3940::values_008");
static_assert(offsetof(Member_004d3940, words_05c) == 0x5c, "Member_004d3940::words_05c");
static_assert(offsetof(Member_004d3940, words_086) == 0x86, "Member_004d3940::words_086");
static_assert(offsetof(Member_004d3940, records_0b0) == 0xb0, "Member_004d3940::records_0b0");
static_assert(sizeof(Member_004d3940) == 0x354, "sizeof Member_004d3940");
#pragma pack(pop)

#endif  // GP4_TYPES_CLASS_005F0F38_MEMBERS_H
