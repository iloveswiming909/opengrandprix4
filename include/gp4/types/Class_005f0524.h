// Class_005f0524: shared type, adopted 2026-12-11 by the desktop (production-1, laptop re-adoption) from the laptop's proposal include/gp4/types/proposed/Class_005f0524.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop session 21).
// Derived from Class_005f0548 (size 0x298, Class_005f0548.h): its constructor runs 0x00454370 first, then stores its
// own vtable at +0x0; its destructor body runs 0x004544b0 last.
// A per-call recorder (slot 0): it remembers the call count at the first call with each index, and records 16-byte
// entries (flag +0x23c, in the base) and points with a bounding box (flag +0x328).
//   constructor          0x004522b0 todo (ret 8, SEH frame): runs 0x00454370 with its two arguments; constructs the
//                        member at +0x32c (0x0045c200, accepted, vtable 0x005f05cc); +0x298 = +0x29c = -1; stores
//                        0x005f0524; +0x328 = 1; +0x2a0 = 0
//   destructor body      0x00452360 todo: stores 0x005f0524, runs 0x0045c290 (accepted) on +0x32c, then 0x004544b0
// Slot 2 0x00452330 (accepted) is the deleting destructor. Slot 6 0x00454290 (accepted) runs the base slot 6
// 0x004596b0 and, when +0x23c is set, also sets bits in the 0x1cc-byte record at +0x1f0.
// Name: none (no string; AGENTS.md rule 8). Evidence: tools/laptop_class_scan.py V0x005f0524 --vtable 0x005f0524;
// tools/laptop_ctor_stores.py 0x005f0524.
//
// Size 0x354: the factory 0x00450cb0 allocates it with 0x354 (tools/laptop_vtable_coverage.py); the member at +0x32c
// is 0x28 bytes (its constructor 0x0045c200 stores up to the byte at +0x26).
//
// VTABLE: GP4 0x005f0524 (7 slots). 0 0x004523d0 (accepted); 1 0x004525b0 (todo); 2 0x00452330 (accepted, deleting
//   destructor); 3 0x00452770 (todo); 4 0x00457060 (todo, shared by all four tables); 5 0x004542f0 (todo);
//   6 0x00454290 (accepted).
// SIZE 0x354
#ifndef GP4_TYPES_CLASS_005F0524_H
#define GP4_TYPES_CLASS_005F0524_H

#include <stddef.h>
#include <stdint.h>

#include "Class_005f0548.h"

#pragma pack(push, 1)
struct Class_005f0524 : Class_005f0548 {
    int32_t last_index;         // 0x298 confirmed: 0x004523d0 (rw) | -1 from the constructor; the last index slot 0 was called with
    int32_t field_29c;          // 0x29c provisional: -1 from the constructor 0x004522b0 (todo)
    float* entries;             // 0x2a0 confirmed: 0x004523d0 (rw) | 0 from the constructor; 16-byte entries, a 4,800,000-byte block slot 0 allocates on first use
    int32_t call_count;         // 0x2a4 confirmed: 0x004523d0 (rrw) | never stored by the constructor; the call count: slot 0 returns it incremented
    int32_t first_call[32];     // 0x2a8 confirmed: 0x004523d0 (w) | the call count at the first call with each index
    uint8_t record_points;      // 0x328 confirmed: 0x004523d0 (r) | 1 from the constructor; when set, slot 0 appends the point to 0x009fb0c0 and widens the box at 0x0063ede4
    uint8_t pad_329[0x3];
    uint8_t member_32c[0x28];   // 0x32c provisional: an object of class 0x005f05cc, constructor 0x0045c200, destructor 0x0045c290 (both accepted)
};
#pragma pack(pop)

static_assert(offsetof(Class_005f0524, last_index) == 0x298, "Class_005f0524::last_index");
static_assert(offsetof(Class_005f0524, field_29c) == 0x29c, "Class_005f0524::field_29c");
static_assert(offsetof(Class_005f0524, entries) == 0x2a0, "Class_005f0524::entries");
static_assert(offsetof(Class_005f0524, call_count) == 0x2a4, "Class_005f0524::call_count");
static_assert(offsetof(Class_005f0524, first_call) == 0x2a8, "Class_005f0524::first_call");
static_assert(offsetof(Class_005f0524, record_points) == 0x328, "Class_005f0524::record_points");
static_assert(offsetof(Class_005f0524, member_32c) == 0x32c, "Class_005f0524::member_32c");
static_assert(sizeof(Class_005f0524) == 0x354, "sizeof Class_005f0524");

#endif  // GP4_TYPES_CLASS_005F0524_H
