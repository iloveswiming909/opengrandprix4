// Class_005f0cec: shared type, adopted 2026-12-17 by the desktop (production-5, laptop session 26 re-adoption) by the desktop (phase 3) from the laptop's proposal include/gp4/types/proposed/Class_005f0cec.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop session 17).
// A forwarding wrapper: every method except the destructors runs the empty routine 0x005ae990, then calls a
// method of the object at +0x4 (slots 1-3 also keep their argument at +0x8 / +0xc / +0x10).
//   constructor          0x004caaf0 accepted: stores the vtable, clears +0x4
//   deleting destructor  0x004cab10 todo (slot 0): stores the vtable, HeapFree(GetProcessHeap(), 0, this) when
//                        bit 0 of the argument is set; ret 4
//   destructor body      0x004cab40 accepted: stores the vtable
// One derived class, vtable 0x005f0d14, adds no field (size 0x14, the same as the base), so this header covers it
// too (tools/laptop_vtable_coverage.py NEED_NONE). Its constructor 0x004cac70 (todo) runs 0x004caaf0, stores
// 0x005f0d14, and stores at +0x4 a new 0x274-byte object built by the constructor 0x004d87e0 (vtable
// 0x005f0f64, family 0x005f0f4c). Its destructor body 0x004cad20 (accepted) deletes that object through its slot 0 with flag 1,
// then runs 0x004cab40; its deleting destructor is 0x004cacf0 (accepted, slot 0).
// Name: none applied. No string names the base; the name is the vtable address (AGENTS.md rule 8). The derived
// class is proposed as F1AudioDataReceiver (medium, docs/names/classes.in.tsv): its only creator 0x00509f00 stores
// it in the global 0x00b1d3d8 and prints "ERROR - F1 Audio Data Receiver Class not created\n" (0x0066d6d8) when the
// allocation or the constructor fails.
// Evidence: tools/laptop_class_scan.py V0x005f0cec --vtable 0x005f0cec and V0x005f0d14 --vtable 0x005f0d14
// (build/types/classes/).
//
// Size 0x14: the derived class is allocated with `push 0x14; push 0; call esi (GetProcessHeap); mov edi,
// [HeapAlloc]; push eax; call edi` before `call 0x004cac70` in 0x00509f00, and it adds no field; the base's farthest
// field is the dword at +0x10 (slot 3).
//
// VTABLE: GP4 0x005f0cec (10 slots), shared by 0x005f0d14 except slot 0. 0 0x004cab10 (todo; 0x004cacf0 in
//   0x005f0d14, accepted); 1 0x004cab50 (accepted: +0x8 = argument, then 0x004d6800 on +0x4); 2 0x004cab70
//   (accepted: +0xc, 0x004d6ab0); 3 0x004cab90 (accepted: +0x10, 0x004d6730); 4 0x004cabb0 (accepted, 0x004d66d0);
//   5 0x004cabd0 (todo, 0x004d6bf0); 6 0x004cabf0 (todo, 0x004d6c60); 7 0x004cac10 (accepted, 0x004d6ae0);
//   8 0x004cac30 (todo, 0x004d6b60); 9 0x004cac50 (accepted, 0x004d67a0).
// SIZE 0x14
#ifndef GP4_TYPES_CLASS_005F0CEC_H
#define GP4_TYPES_CLASS_005F0CEC_H

#include <stddef.h>
#include <stdint.h>

#pragma pack(push, 1)
struct Class_005f0cec {
    const void* vtable;  // 0x000 confirmed: 0x004caaf0 (w), 0x004cab40 (w), 0x004cac70 (w), 0x004cad20 (w) | vtable 0x005f0cec (0x005f0d14 in the derived class)
    void* field_004;     // 0x004 confirmed: 0x004caaf0 (w), 0x004cab50 (r), 0x004cab70 (r), 0x004cab90 (r) +7 | the object every slot forwards to; owned by the derived class (a 0x274-byte object, vtable 0x005f0f64)
    uint32_t field_008;  // 0x008 confirmed: 0x004cab50 (w) | last argument of slot 1, also passed to 0x004d6800
    uint32_t field_00c;  // 0x00c confirmed: 0x004cab70 (w) | last argument of slot 2, also passed to 0x004d6ab0
    uint32_t field_010;  // 0x010 confirmed: 0x004cab90 (w) | last argument of slot 3, also passed to 0x004d6730
};
#pragma pack(pop)

static_assert(offsetof(Class_005f0cec, vtable) == 0x0, "Class_005f0cec::vtable");
static_assert(offsetof(Class_005f0cec, field_004) == 0x4, "Class_005f0cec::field_004");
static_assert(offsetof(Class_005f0cec, field_008) == 0x8, "Class_005f0cec::field_008");
static_assert(offsetof(Class_005f0cec, field_00c) == 0xc, "Class_005f0cec::field_00c");
static_assert(offsetof(Class_005f0cec, field_010) == 0x10, "Class_005f0cec::field_010");
static_assert(sizeof(Class_005f0cec) == 0x14, "sizeof Class_005f0cec");

#endif  // GP4_TYPES_CLASS_005F0CEC_H
