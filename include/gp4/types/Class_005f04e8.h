// Class_005f04e8: shared type, adopted 2026-12-19 by the desktop (laptop sessions 32-36 re-adoption) from the laptop's proposal include/gp4/types/proposed/Class_005f04e8.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop session 32).
// Root class (no base: the constructor stores the vtable itself at +0x0; single-slot vtable 0x005f04e8 =
// one vector/scalar deleting destructor).
// A named-transform record: one element of the array the loader 0x00456190 (todo) builds into its owner's
// +0x1d8 (count +0x1d4). The elements are script rows: the loader copies a 0x40-byte block from the
// parser object (+0x21c of the owner) at its +0x12 into +0x48, forces its last byte 0, stores the owner's
// pointer at +0x88, reads a dword (0x0045a230) into +0x4 and sixteen floats (0x0045a3f0) into the matrix
// +0x8..+0x47.
//   constructor          0x0044e6f0 accepted (ret 0): +0x4 = 0; the 4x4 matrix at +0x8 = identity
//                        (1.0f at +0x8/+0x1c/+0x30/+0x44, 0 elsewhere)
//   destructor body      0x0044e740 accepted (ret 0): stores the vtable, nothing else
//   deleting destructor  0x004565e0 accepted (the slot): vector path element size 0x8c; scalar path calls
//                        0x0044e740; HeapFree on bit 0
// Only builder: the loader 0x00456190 (todo) vector-constructs them through 0x005dbb2e (ctor 0x0044e6f0,
// dtor 0x0044e740, size 0x8c) after `HeapAlloc(count * 0x8c + 4)`. The scalar constructor has no caller;
// the class exists as array elements only.
// Name: none (no string; AGENTS.md rule 8). Evidence: tools/laptop_class_scan.py V0x005f04e8 --vtable
// 0x005f04e8 (build/types/classes/) plus the loader's disassembly (fresh extents: the loader's body is
// past the frozen ledger's extent, disassembled from GP4.exe directly).
//
// Size 0x8c: the element size of the accepted deleting destructor 0x004565e0 and the loader's
// vector-constructor argument agree.
//
// VTABLE: GP4 0x005f04e8 (1 slot). 0 0x004565e0 (accepted, vector/scalar deleting destructor).
// SIZE 0x8c
#ifndef GP4_TYPES_CLASS_005F04E8_H
#define GP4_TYPES_CLASS_005F04E8_H

#include <stddef.h>
#include <stdint.h>

#pragma pack(push, 1)
struct Class_005f04e8 {
    const void* vtable;     // 0x000 confirmed: 0x0044e6f0 (w), 0x0044e740 (w), 0x004565e0 (r); also another width: 0x004565e0 (a) | vtable 0x005f04e8
    uint32_t value_04;      // 0x004 confirmed: 0x0044e6f0 (w) | cleared by the constructor; the loader
                            //   0x00456190 (todo) then stores a parser dword (0x0045a230)
    float matrix_08[16];    // 0x008 confirmed: 0x0044e6f0 (w) | 4x4 row-major, identity; the loader
                            //   (todo) refills it with sixteen parser floats (0x0045a3f0)
    char name_48[0x40];     // 0x048 provisional: the loader 0x00456190 (todo) copies 0x40 bytes from
                            //   parser+0x12 and forces name_48[0x3f] = 0
    void* owner_88;         // 0x088 provisional: the loader 0x00456190 (todo) stores the owning object
};
#pragma pack(pop)

static_assert(offsetof(Class_005f04e8, vtable) == 0x0, "Class_005f04e8::vtable");
static_assert(offsetof(Class_005f04e8, value_04) == 0x4, "Class_005f04e8::value_04");
static_assert(offsetof(Class_005f04e8, matrix_08) == 0x8, "Class_005f04e8::matrix_08");
static_assert(offsetof(Class_005f04e8, name_48) == 0x48, "Class_005f04e8::name_48");
static_assert(offsetof(Class_005f04e8, owner_88) == 0x88, "Class_005f04e8::owner_88");
static_assert(sizeof(Class_005f04e8) == 0x8c, "sizeof Class_005f04e8");

#endif  // GP4_TYPES_CLASS_005F04E8_H
