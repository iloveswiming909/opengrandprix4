// Class_005f0850_members: shared type, adopted 2026-12-11 by the desktop (production-1, laptop re-adoption) from the laptop's proposal include/gp4/types/proposed/Class_005f0850_members.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Member types of the 0x005f0850 family (laptop draft, not yet compiled; see docs/types/README.md).
// Function states: state per progress/ledger.txt (tools/laptop_freshness.py). Extents and disassembly: frozen
// ledger, 2026-12-08, and GP4.exe. Written by hand (laptop session 17) from the disassembly listed below.
// Not a class header: tools/laptop_class_status.py does not rewrite it, and every member stays provisional.
#ifndef GP4_TYPES_CLASS_005F0850_MEMBERS_H
#define GP4_TYPES_CLASS_005F0850_MEMBERS_H

#include <stddef.h>
#include <stdint.h>

#pragma pack(push, 1)
// CountedString: a 16-byte text holder whose data pointer points just past a one-byte reference count
// (the count at data[-1]; a count of 0 or 0xff frees the block with HeapFree(GetProcessHeap(), 0, data - 1),
// any other count is decremented). This is the behaviour of the accepted 0x00471df0, whose per-file struct
// Unknown_00471df0 declares the same four words. The layout matches VC6's reference-counted
// std::basic_string (allocator byte, pointer, length, capacity), but nothing in GP4.exe names it, so the
// name is low (behaviour only) and the members keep neutral names.
// Owner answer 2026-12-10 (8) A5: CountedString keeps this neutral name. Its layout matches VC6's
// reference-counted std::basic_string<char>; replacing it with the runtime's real type is a later
// modernisation decision (AGENTS.md rule 3), not the laptop's.
//   embedded at Class_005f0850+0x04 (0x0047dba0 stores +0x04 (byte) and clears +0x08/+0x0c/+0x10, then
//   assigns it through 0x00475850) and Class_005f0850+0xa0 (0x0047dba0 stores the byte, calls 0x00471df0
//   with ecx = this + 0xa0, then assigns the text formatted from +0x14 with "%d" (0x00642998))
struct CountedString {
    uint8_t field_00;   // 0x000 provisional: stored by 0x0047dba0 (todo, disassembly) from a constructor argument
    uint8_t pad_01[3];
    uint8_t* data;      // 0x004 provisional: 0x00471df0 (accepted, not tied to the family) reads data[-1]; 0x0047dcd0 (todo) releases it
    uint32_t field_08;  // 0x008 provisional: cleared by 0x00471df0 (accepted) and 0x0047dcd0 (todo); 0x0047e180 (todo) reads it in both embeddings (+0x0c, +0xa8)
    uint32_t field_0c;  // 0x00c provisional: cleared by 0x00471df0 (accepted) and 0x0047dcd0 (todo)
};
static_assert(offsetof(CountedString, field_00) == 0x0, "CountedString::field_00");
static_assert(offsetof(CountedString, data) == 0x4, "CountedString::data");
static_assert(offsetof(CountedString, field_08) == 0x8, "CountedString::field_08");
static_assert(offsetof(CountedString, field_0c) == 0xc, "CountedString::field_0c");
static_assert(sizeof(CountedString) == 0x10, "sizeof CountedString");
#pragma pack(pop)

#endif  // GP4_TYPES_CLASS_005F0850_MEMBERS_H
