// Class_005f05c8: proposed shared type (laptop draft, not yet compiled; see docs/types/README.md).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop session 32).
// Root class (no base: the constructor stores the vtable itself at +0x0; single-slot vtable 0x005f05c8 =
// one vector/scalar deleting destructor).
// A transform record with three dword fields: one element of the array the accepted loader 0x00455d50
// builds into its owner's +0x1e0 (count +0x1dc). Per element it stores the owner at +0x4, three parser
// dwords (0x0045a230) at +0x8/+0xc/+0x10 and sixteen parser floats (0x0045a3f0) into the matrix
// +0x14..+0x53.
//   constructor          0x0045c120 accepted (ret 0): +0x4 = +0xc = +0x10 = 0; +0x8 = -1; the 4x4 matrix
//                        at +0x14 = identity (1.0f at +0x14/+0x28/+0x3c/+0x50, 0 elsewhere)
//   destructor body      0x0045c170 accepted (ret 0): stores the vtable, nothing else
//   deleting destructor  0x00456120 accepted (the slot): vector path element size 0x54; scalar path calls
//                        0x0045c170; HeapFree on bit 0
// Only builder: the loader 0x00455d50 vector-constructs them through 0x005dbb2e (ctor 0x0045c120, dtor
// 0x0045c170, size 0x54) after `HeapAlloc(count * 0x54 + 4)`. The scalar constructor has no caller; the
// class exists as array elements only. Sister record class of Class_005f04e8 (the +0x1d8 array of the
// same owner object).
// Name: none (no string; AGENTS.md rule 8). Evidence: tools/laptop_class_scan.py V0x005f05c8 --vtable
// 0x005f05c8 (build/types/classes/) plus the accepted loader's disassembly.
//
// Size 0x54: the element size of the accepted deleting destructor 0x00456120 and the loader's
// vector-constructor argument agree.
//
// VTABLE: GP4 0x005f05c8 (1 slot). 0 0x00456120 (accepted, vector/scalar deleting destructor).
// SIZE 0x54
#ifndef GP4_TYPES_PROPOSED_CLASS_005F05C8_H
#define GP4_TYPES_PROPOSED_CLASS_005F05C8_H

#include <stddef.h>
#include <stdint.h>

#pragma pack(push, 1)
struct Class_005f05c8 {
    const void* vtable;     // 0x000 confirmed: 0x0045c120 (w), 0x0045c170 (w) | vtable 0x005f05c8
    void* owner_04;         // 0x004 confirmed: 0x0045c120 (w), 0x00455d50 (w) | cleared by the
                            //   constructor; the loader stores the owning object
    int32_t value_08;       // 0x008 confirmed: 0x0045c120 (w), 0x00455d50 (w) | -1 by the constructor;
                            //   the loader stores a parser dword (0x0045a230)
    uint32_t value_0c;      // 0x00c confirmed: 0x0045c120 (w), 0x00455d50 (w) | cleared by the
                            //   constructor; the loader stores a parser dword (0x0045a230)
    uint32_t value_10;      // 0x010 confirmed: 0x0045c120 (w), 0x00455d50 (w) | cleared by the
                            //   constructor; the loader stores a parser dword (0x0045a230)
    float matrix_14[16];    // 0x014 confirmed: 0x0045c120 (w), 0x00455d50 (w) | 4x4 row-major, identity;
                            //   the loader refills it with sixteen parser floats (0x0045a3f0)
};
#pragma pack(pop)

static_assert(offsetof(Class_005f05c8, vtable) == 0x0, "Class_005f05c8::vtable");
static_assert(offsetof(Class_005f05c8, owner_04) == 0x4, "Class_005f05c8::owner_04");
static_assert(offsetof(Class_005f05c8, value_08) == 0x8, "Class_005f05c8::value_08");
static_assert(offsetof(Class_005f05c8, value_0c) == 0xc, "Class_005f05c8::value_0c");
static_assert(offsetof(Class_005f05c8, value_10) == 0x10, "Class_005f05c8::value_10");
static_assert(offsetof(Class_005f05c8, matrix_14) == 0x14, "Class_005f05c8::matrix_14");
static_assert(sizeof(Class_005f05c8) == 0x54, "sizeof Class_005f05c8");

#endif  // GP4_TYPES_PROPOSED_CLASS_005F05C8_H
