// Class_005f0588: shared type, adopted 2026-12-19 by the desktop (laptop sessions 32-36 re-adoption) from the laptop's proposal include/gp4/types/proposed/Class_005f0588.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop session 32).
// Root class (no base: the constructor stores the vtable itself at +0x0; single-slot vtable 0x005f0588 =
// one deleting destructor).
// The owner of a single heap block with three flag bytes: the destructors free the +0x4 pointer once
// (not a chain) and clear +0x4 and +0x8. Its code sits among the script-reader methods 0x0045axxx (the
// parser object of the scene loader's +0x21c); no construction site is known (no call or push reaches
// either constructor and no function stores the vtable elsewhere — dead code or fully inlined member
// construction).
//   constructor          0x0045a070 accepted (ret 0): +0x4 = +0x8 = 0; +0x10/+0x11/+0x12 = 0 (bytes)
//   destructor body      0x0045a0e0 accepted: stores the vtable, frees +0x4, clears +0x4 and +0x8
//   deleting destructor  0x0045a090 accepted (the slot): the same, then HeapFree on bit 0
// Name: none (no string; AGENTS.md rule 8). Evidence: tools/laptop_class_scan.py V0x005f0588 --vtable
// 0x005f0588 (build/types/classes/).
//
// Size: at least 0x13, so 0x14 (the constructor's farthest store is the byte at +0x12). No allocation
// site exists to bound it further.
//
// VTABLE: GP4 0x005f0588 (1 slot). 0 0x0045a090 (accepted, scalar deleting destructor).
// SIZE 0x14
#ifndef GP4_TYPES_CLASS_005F0588_H
#define GP4_TYPES_CLASS_005F0588_H

#include <stddef.h>
#include <stdint.h>

#pragma pack(push, 1)
struct Class_005f0588 {
    const void* vtable;     // 0x000 confirmed: 0x0045a070 (w), 0x0045a090 (w), 0x0045a0e0 (w)
                            //   vtable 0x005f0588
    void* owned_04;         // 0x004 confirmed: 0x0045a070 (w), 0x0045a090 (rw), 0x0045a0e0 (rw)
                            //   cleared by the constructor; the destructors free it once
    uint32_t field_08;      // 0x008 confirmed: 0x0045a070 (w), 0x0045a090 (w), 0x0045a0e0 (w) | cleared by the
                            //   constructor and again by the destructor
    uint8_t pad_0c[0x4];
    uint8_t flag_10;        // 0x010 confirmed: 0x0045a070 (w) | cleared by the constructor
    uint8_t flag_11;        // 0x011 confirmed: 0x0045a070 (w) | cleared by the constructor
    uint8_t flag_12;        // 0x012 confirmed: 0x0045a070 (w) | cleared by the constructor
    uint8_t pad_13[0x1];
};
#pragma pack(pop)

static_assert(offsetof(Class_005f0588, vtable) == 0x0, "Class_005f0588::vtable");
static_assert(offsetof(Class_005f0588, owned_04) == 0x4, "Class_005f0588::owned_04");
static_assert(offsetof(Class_005f0588, field_08) == 0x8, "Class_005f0588::field_08");
static_assert(offsetof(Class_005f0588, flag_10) == 0x10, "Class_005f0588::flag_10");
static_assert(offsetof(Class_005f0588, flag_11) == 0x11, "Class_005f0588::flag_11");
static_assert(offsetof(Class_005f0588, flag_12) == 0x12, "Class_005f0588::flag_12");
static_assert(sizeof(Class_005f0588) == 0x14, "sizeof Class_005f0588");

#endif  // GP4_TYPES_CLASS_005F0588_H
