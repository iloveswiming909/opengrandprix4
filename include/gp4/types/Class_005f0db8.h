// Class_005f0db8: shared type, adopted 2026-12-10 by the desktop (phase 3) from the laptop's proposal include/gp4/types/proposed/Class_005f0db8.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop session 29).
// Derived from Class_005f0f38 (size 0x68, Class_005f0f38.h): its constructor runs 0x004d4800 first, then stores its
// own vtable pair at +0x0 and +0xc; its destructor body stores the pair and tail-jumps to 0x004d4990.
// The child_084 of a Class_005f0e00 (Class_005f0e00.h).
//   constructor          0x004cb8f0 accepted (ret 0x8): vtables 0x005f0db8 / 0x005f0db0; base args (a0, a1, 0, 0, 10);
//                        clears the seven words +0x84..+0x90
//   destructor body      0x004cb980 accepted
// Slot 0 0x004cb950 (accepted) is the deleting destructor; slot 1 0x004cc4d0 (todo) writes the dwords +0x68..+0x80,
// the words +0x84..+0x90 and +0x96 and reads the bytes +0x8c/+0x8d; slot 3 0x004cb9a0 (todo) writes +0x6c.
// Name: none (no string; AGENTS.md rule 8). Evidence: tools/laptop_class_scan.py V0x005f0db8 --vtable 0x005f0db8.
//
// Size 0x98: 0x004cc8b0 (the Class_005f0e00 constructor, todo) allocates it with `push 0x98` at 0x004cc95e
// (HeapAlloc(GetProcessHeap(), 0, n)); the constructor's farthest store is the word at +0x90.
//
// VTABLE: GP4 0x005f0db8 (4 slots). 0 0x004cb950 (accepted); 1 0x004cc4d0 (todo); 2 0x004d4b00 (accepted,
//   shared); 3 0x004cb9a0 (todo). Secondary vtable 0x005f0db0 (slot 0: the shared 0x004aa530, accepted).
// SIZE 0x98
#ifndef GP4_TYPES_CLASS_005F0DB8_H
#define GP4_TYPES_CLASS_005F0DB8_H

#include <stddef.h>
#include <stdint.h>

#include "Class_005f0f38.h"

#pragma pack(push, 1)
struct Class_005f0db8 : Class_005f0f38 {
    uint32_t field_068;      // 0x068 provisional: written by slot 1 0x004cc4d0 (todo)
    uint32_t field_06c;      // 0x06c provisional: written by slot 3 0x004cb9a0 (todo)
    uint32_t values_070[5];  // 0x070 provisional: +0x70..+0x80, written by slot 1 0x004cc4d0 (todo)
    uint16_t words_084[7];   // 0x084 confirmed: 0x004cb8f0 (w) | each cleared by the constructor; slot 1 (todo)
                             //   also reads bytes +0x8c/+0x8d inside words_084[4]
    uint8_t pad_092[0x4];
    uint16_t field_096;      // 0x096 provisional: written by slot 1 0x004cc4d0 (todo)
};
#pragma pack(pop)

static_assert(offsetof(Class_005f0db8, field_068) == 0x68, "Class_005f0db8::field_068");
static_assert(offsetof(Class_005f0db8, field_06c) == 0x6c, "Class_005f0db8::field_06c");
static_assert(offsetof(Class_005f0db8, values_070) == 0x70, "Class_005f0db8::values_070");
static_assert(offsetof(Class_005f0db8, words_084) == 0x84, "Class_005f0db8::words_084");
static_assert(offsetof(Class_005f0db8, field_096) == 0x96, "Class_005f0db8::field_096");
static_assert(sizeof(Class_005f0db8) == 0x98, "sizeof Class_005f0db8");

#endif  // GP4_TYPES_CLASS_005F0DB8_H
