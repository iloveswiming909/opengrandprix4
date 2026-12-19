// Class_005f0e6c: shared type, adopted 2026-12-10 by the desktop (phase 3) from the laptop's proposal include/gp4/types/proposed/Class_005f0e6c.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop session 29).
// Derived from Class_005f0f38 (size 0x68, Class_005f0f38.h): its constructor runs 0x004d4800 first, then stores its
// own vtable pair at +0x0 and +0xc; its destructor body stores the pair and tail-jumps to 0x004d4990.
// The child_070 of a Class_005f0e00 (Class_005f0e00.h). Two child layouts chosen by the byte argument stored at
// +0xb8: when it is 1 the constructor builds six objects of class 0x005f0eec (Class_005f0eec.h) at +0x280..+0x294
// and registers the paths "Samples\EngineData\Preset5_TSC\Engine.txt", "...\Preset4_Lead\...", "...\Preset3_Chase\...",
// "...\Preset2_OnCar\..." (and a fifth) through 0x004d3890 (todo); otherwise it builds one Class_005f0ed4 object at
// +0x29c and clears +0x280..+0x298. The destructor body deletes every child slot through slot 0 with flag 1.
//   constructor          0x004ce340 todo (ret 0x10): vtables 0x005f0e6c / 0x005f0e64; base args (a0, a1, 0, 0, 0x2d);
//                        +0xe8 = arg2 (each child's constructor 0x004d2980 is given its +0x238), +0xb8 = byte arg3
//                        (compared to 1); clears the words +0x7c..+0xb0, +0xbc, +0xdc, the bytes +0xc0, +0xcc, +0xcd,
//                        +0xd2, +0xd3, +0xe4, +0x27c; sets +0xc2 and +0xd4 to 1, +0xce to 2, +0xc4/+0xc8 to -1,
//                        +0xe0 to 1,000,000.0f
//   destructor body      0x004ce7c0 accepted
// Slot 0 0x004ce790 (accepted) is the deleting destructor; slot 1 0x004ce890 (todo) writes the dwords +0x68..+0x78
// and the words +0x7c..+0xb0; slot 3 0x004cfc50 (todo) writes +0xba, the bytes +0xcd, +0xd3, +0xd4, +0xe4, +0x27c,
// the words +0xd0, +0xd6, +0xd8, +0xec, +0x11e and the dwords +0xb4, +0xbc, +0xc4, +0xc8, +0xdc, +0x150, +0x1b4,
// +0x218, +0x298.
// Name: none (no string; AGENTS.md rule 8). The Preset*\*\Engine.txt paths name engine audio data files only.
// Evidence: tools/laptop_class_scan.py V0x005f0e6c --vtable 0x005f0e6c.
//
// Size 0x2a0: 0x004cc8b0 (the Class_005f0e00 constructor, todo) allocates it with `push 0x2a0` at 0x004cc8f3, the
// HeapAlloc(GetProcessHeap(), 0, n) pair used for every object of this family; the destructor's farthest child
// slot is +0x29c.
//
// VTABLE: GP4 0x005f0e6c (4 slots). 0 0x004ce790 (accepted); 1 0x004ce890 (todo); 2 0x004d4b00 (accepted,
//   shared); 3 0x004cfc50 (todo). Secondary vtable 0x005f0e64 (slot 0: the shared 0x004aa530, accepted).
// SIZE 0x2a0
#ifndef GP4_TYPES_CLASS_005F0E6C_H
#define GP4_TYPES_CLASS_005F0E6C_H

#include <stddef.h>
#include <stdint.h>

#include "Class_005f0f38.h"

#pragma pack(push, 1)
struct Class_005f0e6c : Class_005f0f38 {
    uint32_t field_068;      // 0x068 provisional: written by slot 1 0x004ce890 (todo)
    uint32_t field_06c;      // 0x06c provisional: written by slot 1 0x004ce890 (todo)
    uint32_t field_070;      // 0x070 provisional: written by slot 1 0x004ce890 (todo)
    uint32_t field_074;      // 0x074 provisional: written by slot 1 0x004ce890 (todo)
    uint32_t field_078;      // 0x078 provisional: written by slot 1 0x004ce890 (todo)
    uint16_t words_07c[27];  // 0x07c provisional: +0x7c..+0xb0, cleared by 0x004ce340 (todo), written by slot 1 0x004ce890 (todo)
    uint8_t pad_0b2[0x2];
    uint32_t field_0b4;      // 0x0b4 provisional: stored by 0x004ce340 (todo): edi, -1 when arg3 != 1, else the
                             //   resolved pointer at 0x005f02a4 (kernel32 GetProcessHeap); slot 3 0x004cfc50 (todo) rw
    uint8_t mode_0b8;        // 0x0b8 provisional: byte arg3 of 0x004ce340 (todo), compared to 1; read by slot 1
                             //   0x004ce890 and slot 3 0x004cfc50 (both todo)
    uint8_t pad_0b9[0x1];
    uint16_t field_0ba;      // 0x0ba provisional: slot 3 0x004cfc50 (todo) rw
    uint32_t field_0bc;      // 0x0bc provisional: cleared by 0x004ce340 (todo); slot 3 writes
    uint8_t field_0c0;       // 0x0c0 provisional: cleared by 0x004ce340 (todo)
    uint8_t pad_0c1[0x1];
    uint8_t field_0c2;       // 0x0c2 provisional: set to 1 by 0x004ce340 (todo); read by slot 3
    uint8_t pad_0c3[0x1];
    uint32_t field_0c4;      // 0x0c4 provisional: set to -1 by 0x004ce340 (todo); slot 3 writes
    uint32_t field_0c8;      // 0x0c8 provisional: set to -1 by 0x004ce340 (todo); slot 3 writes
    uint8_t field_0cc;       // 0x0cc provisional: cleared by 0x004ce340 (todo)
    uint8_t field_0cd;       // 0x0cd provisional: cleared by 0x004ce340 (todo); slot 3 writes
    uint8_t field_0ce;       // 0x0ce provisional: set to 2 by 0x004ce340 (todo)
    uint8_t pad_0cf[0x1];
    uint16_t field_0d0;      // 0x0d0 provisional: cleared by 0x004ce340 (todo); slot 3 rw
    uint8_t field_0d2;       // 0x0d2 provisional: cleared by 0x004ce340 (todo); slot 3 rw
    uint8_t field_0d3;       // 0x0d3 provisional: cleared by 0x004ce340 (todo); slot 3 writes
    uint8_t field_0d4;       // 0x0d4 provisional: set to 1 by 0x004ce340 (todo); slot 3 writes
    uint8_t pad_0d5[0x1];
    uint16_t field_0d6;      // 0x0d6 provisional: cleared by 0x004ce340 (todo); slot 3 writes
    uint16_t field_0d8;      // 0x0d8 provisional: cleared by 0x004ce340 (todo); slot 3 writes
    uint8_t pad_0da[0x2];
    uint32_t field_0dc;      // 0x0dc provisional: cleared by 0x004ce340 (todo); slot 3 rw
    float limit_0e0;         // 0x0e0 provisional: set to 1,000,000.0f (0x49742400) by 0x004ce340 (todo); slot 3 reads
    uint8_t field_0e4;       // 0x0e4 provisional: cleared by 0x004ce340 (todo); slot 3 writes
    uint8_t pad_0e5[0x3];
    void* arg_0e8;           // 0x0e8 provisional: arg2 of 0x004ce340 (todo); each child's constructor reads its +0x238
    uint8_t pad_0ec[0x190];  // 0x0ec..0x27b: slot 3 (todo) also writes the word at +0xec and the dwords +0x150,
                             //   +0x1b4, +0x218 and the word +0x11e; no accepted code reaches them
    uint8_t flag_27c;        // 0x27c provisional: cleared by 0x004ce340 (todo); slot 3 writes
    uint8_t pad_27d[0x3];
    void* children_280[6];   // 0x280 confirmed: 0x004ce7c0 (r) | Class_005f0eec objects (new(0xa4) + 0x004d2980)
                             //   when mode_0b8 == 1, else null
    uint32_t first_298;      // 0x298 provisional: = children_280[0] when mode_0b8 == 1, else 0 (0x004ce340, todo);
                             //   declared unused in 0x004ce7c0, written by slot 3 (todo)
    void* child_29c;         // 0x29c confirmed: 0x004ce7c0 (r) | a Class_005f0ed4 object (new(0x90) + 0x004d2330)
                             //   when mode_0b8 != 1, else null
};
#pragma pack(pop)

static_assert(offsetof(Class_005f0e6c, field_068) == 0x68, "Class_005f0e6c::field_068");
static_assert(offsetof(Class_005f0e6c, field_06c) == 0x6c, "Class_005f0e6c::field_06c");
static_assert(offsetof(Class_005f0e6c, field_070) == 0x70, "Class_005f0e6c::field_070");
static_assert(offsetof(Class_005f0e6c, field_074) == 0x74, "Class_005f0e6c::field_074");
static_assert(offsetof(Class_005f0e6c, field_078) == 0x78, "Class_005f0e6c::field_078");
static_assert(offsetof(Class_005f0e6c, words_07c) == 0x7c, "Class_005f0e6c::words_07c");
static_assert(offsetof(Class_005f0e6c, field_0b4) == 0xb4, "Class_005f0e6c::field_0b4");
static_assert(offsetof(Class_005f0e6c, mode_0b8) == 0xb8, "Class_005f0e6c::mode_0b8");
static_assert(offsetof(Class_005f0e6c, field_0ba) == 0xba, "Class_005f0e6c::field_0ba");
static_assert(offsetof(Class_005f0e6c, field_0bc) == 0xbc, "Class_005f0e6c::field_0bc");
static_assert(offsetof(Class_005f0e6c, field_0c0) == 0xc0, "Class_005f0e6c::field_0c0");
static_assert(offsetof(Class_005f0e6c, field_0c2) == 0xc2, "Class_005f0e6c::field_0c2");
static_assert(offsetof(Class_005f0e6c, field_0c4) == 0xc4, "Class_005f0e6c::field_0c4");
static_assert(offsetof(Class_005f0e6c, field_0c8) == 0xc8, "Class_005f0e6c::field_0c8");
static_assert(offsetof(Class_005f0e6c, field_0cc) == 0xcc, "Class_005f0e6c::field_0cc");
static_assert(offsetof(Class_005f0e6c, field_0cd) == 0xcd, "Class_005f0e6c::field_0cd");
static_assert(offsetof(Class_005f0e6c, field_0ce) == 0xce, "Class_005f0e6c::field_0ce");
static_assert(offsetof(Class_005f0e6c, field_0d0) == 0xd0, "Class_005f0e6c::field_0d0");
static_assert(offsetof(Class_005f0e6c, field_0d2) == 0xd2, "Class_005f0e6c::field_0d2");
static_assert(offsetof(Class_005f0e6c, field_0d3) == 0xd3, "Class_005f0e6c::field_0d3");
static_assert(offsetof(Class_005f0e6c, field_0d4) == 0xd4, "Class_005f0e6c::field_0d4");
static_assert(offsetof(Class_005f0e6c, field_0d6) == 0xd6, "Class_005f0e6c::field_0d6");
static_assert(offsetof(Class_005f0e6c, field_0d8) == 0xd8, "Class_005f0e6c::field_0d8");
static_assert(offsetof(Class_005f0e6c, field_0dc) == 0xdc, "Class_005f0e6c::field_0dc");
static_assert(offsetof(Class_005f0e6c, limit_0e0) == 0xe0, "Class_005f0e6c::limit_0e0");
static_assert(offsetof(Class_005f0e6c, field_0e4) == 0xe4, "Class_005f0e6c::field_0e4");
static_assert(offsetof(Class_005f0e6c, arg_0e8) == 0xe8, "Class_005f0e6c::arg_0e8");
static_assert(offsetof(Class_005f0e6c, flag_27c) == 0x27c, "Class_005f0e6c::flag_27c");
static_assert(offsetof(Class_005f0e6c, children_280) == 0x280, "Class_005f0e6c::children_280");
static_assert(offsetof(Class_005f0e6c, first_298) == 0x298, "Class_005f0e6c::first_298");
static_assert(offsetof(Class_005f0e6c, child_29c) == 0x29c, "Class_005f0e6c::child_29c");
static_assert(sizeof(Class_005f0e6c) == 0x2a0, "sizeof Class_005f0e6c");

#endif  // GP4_TYPES_CLASS_005F0E6C_H
