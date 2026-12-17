// Class_005f0e3c: shared type, written 2026-12-11 by the desktop layout author (L3, production-3) from the accepted
// methods of the class. Compiled with MSVC 19.44 (x86, /arch:IA32); checked by tools/check_types.py. Changes go
// through the lead (AGENTS.md rule 5). Function states: progress/ledger.txt at writing time.
// Derived from Class_005f0f38 (size 0x68, Class_005f0f38.h): its constructor runs the base constructor first, then
// stores its own vtable pair at +0x0 and +0xc; its destructor body stores the pair and tail-jumps to the base body.
// (Functions of other classes are named here without their addresses: tools/check_types.py takes every address in
// a header for a method of the class. They are in the accepted sources of 0x004cd220 and 0x004cd360.)
// A renderer-side sound helper: it resolves its owner's pointers (+0x68..+0x7c), keeps 34 voice ids (+0x80) and a
// 0x20-slot SlotTable of pending voice numbers (+0x108); slot 3 starts the next pending voice through six methods
// of the voice object at +0x7c.
//   constructor          0x004cd220 accepted (ret 8): runs the base constructor (a, b, 0, 7, 0x28), stores
//                        0x005f0e3c (+0x0) and 0x005f0e34 (+0xc), `HeapAlloc(0x10)` + the SlotTable constructor
//                        (capacity 0x20) into +0x108 (null when the allocation fails), +0x10c = 0xffff
//   destructor body      0x004cd2f0 accepted: stores the vtable pair, deletes +0x108 through its slot +0x2c (1), then
//                        tail-calls the base destructor body
// Only creator: the constructor of Class_005f0e00 (todo) allocates it with `HeapAlloc(0x114)` before
// `call 0x004cd220` and keeps it at Class_005f0e00+0x88 (child_088), whose slot 1 calls slot 1 here.
// The secondary table 0x005f0e34 (at +0xc) has 2 slots: a shared stub and an excluded adjustor thunk
// (`sub ecx, 0xc; jmp` to slot 0). docs/t3/vtables.json merges both tables under "0x005f0e34".
// Name: none. No string names the class (AGENTS.md rule 8); the name is the vtable address.
// Evidence: the disassembly and accepted sources of 0x004cd220, 0x004cd2c0, 0x004cd2f0, 0x004cd360, 0x004cd4d0, and
// the allocation in the Class_005f0e00 constructor. owner_06c, field_074 and holder_078 are written by 0x004cd4d0
// after its early returns (`mov [esi+0x6c], eax` at 0x4cd4e9, `[esi+0x78]` at 0x4cd517, `[esi+0x74]` at 0x4cd53f;
// +0x6c read back at 0x4cd50c and 0x4cd534), records_070 at 0x4cd500, and ids_080 through a moving pointer
// (`lea ebx, [esi+0x80]` and `[esi+0xd0]`, `mov [ebx], ebp; add ebx, 4` per id); the linear scan of tools/check_types.py sees none of these.
// Base field read differently here: 0x004cd4d0 loads Class_005f0f38::field_058 (+0x58, uint32_t, "cleared by the
// base constructor") as a pointer and dereferences +0x6c of it. Same width; the base header is unchanged.
//
// Size 0x114: `push 0x114` (HeapAlloc) before `call 0x004cd220` in its creator; the farthest field is the dword
// +0x110 (0x004cd4d0, 0x004cd360).
//
// VTABLE: GP4 0x005f0e3c (4 slots). 0 0x004cd2c0 (accepted, scalar deleting destructor: 0x004cd2f0, then HeapFree
//   on bit 0); 1 0x004cd4d0 (accepted, resolves +0x68..+0x7c from +0x58, returns 1 when one is null, then fills
//   the id row +0x80 and clears +0x110); 2 0x004d4b00 (deferred, shared base slot: walks the +0x54 child table);
//   3 0x004cd360 (accepted, per-frame voice update over +0x108, +0x10c, +0x110).
// Layouts for the emulator: type_Class_005f0e3c (generated); +0x108 is filled from slots_004cd220, +0x7c from
// voicehost_004cd360, +0x68 from link_004cd360. The base child table: compose `+kids_004d4b00`.
// SIZE 0x114
#ifndef GP4_TYPES_CLASS_005F0E3C_H
#define GP4_TYPES_CLASS_005F0E3C_H

#include <stddef.h>
#include <stdint.h>

#include "Class_005f0f38.h"
#include "SlotTable.h"

#pragma pack(push, 1)
struct Class_005f0e3c : Class_005f0f38 {
    void* link_068;         // 0x068 confirmed: 0x004cd4d0 (w), 0x004cd360 (r) | = +0x58; 0x004cd360 reads [[+0x68]+0x68]+0xa4 (a 32-bit mask) | gp4: size=256 fill="layout=link_004cd360"
    void* owner_06c;        // 0x06c confirmed: 0x004cd4d0 (rw) | = [+0x68]+0x6c; its +0x238, +0x248 and +0x258 are read
    uint32_t records_070;   // 0x070 confirmed: 0x004cd4d0 (w) | = [owner+0x258] + 0x14
    uint32_t field_074;     // 0x074 confirmed: 0x004cd4d0 (w) | = [owner+0x248]
    void* holder_078;       // 0x078 confirmed: 0x004cd4d0 (w) | = [owner+0x238]
    void* voices_07c;       // 0x07c confirmed: 0x004cd4d0 (rw), 0x004cd360 (r) | = [+0x78]+8; ecx of the voice-object calls in both | gp4: size=16 fill="layout=voicehost_004cd360"
    uint32_t ids_080[34];   // 0x080 confirmed: 0x004cd4d0 (w) | ids 0x46..0x59 (+0x80..+0xcf) then 0xb4..0xc1 (+0xd0..+0x107); 0x004cd360 reads the low word of entry n (+0x13 for tag 2)
    SlotTable* table_108;   // 0x108 confirmed: 0x004cd220 (w), 0x004cd2f0 (r), 0x004cd360 (r) | SlotTable of capacity 0x20: pending voice numbers with tag 1 or 2 | gp4: fill="layout=slots_004cd220"
    uint16_t current_10c;   // 0x10c confirmed: 0x004cd220 (w), 0x004cd360 (rw) | the voice id now playing, 0xffff = none | gp4: values=[0,1,3,"0xffff"]
    uint8_t pad_10e[0x2];
    uint32_t pending_110;   // 0x110 confirmed: 0x004cd4d0 (w), 0x004cd360 (rw) | bit mask of voices to add with tag 2 | gp4: values=[0,0,1,6,"0x80000000","0xffffffff","0x00f0f00f","0x12345678"]
};
#pragma pack(pop)

static_assert(offsetof(Class_005f0e3c, link_068) == 0x68, "Class_005f0e3c::link_068");
static_assert(offsetof(Class_005f0e3c, owner_06c) == 0x6c, "Class_005f0e3c::owner_06c");
static_assert(offsetof(Class_005f0e3c, records_070) == 0x70, "Class_005f0e3c::records_070");
static_assert(offsetof(Class_005f0e3c, field_074) == 0x74, "Class_005f0e3c::field_074");
static_assert(offsetof(Class_005f0e3c, holder_078) == 0x78, "Class_005f0e3c::holder_078");
static_assert(offsetof(Class_005f0e3c, voices_07c) == 0x7c, "Class_005f0e3c::voices_07c");
static_assert(offsetof(Class_005f0e3c, ids_080) == 0x80, "Class_005f0e3c::ids_080");
static_assert(offsetof(Class_005f0e3c, table_108) == 0x108, "Class_005f0e3c::table_108");
static_assert(offsetof(Class_005f0e3c, current_10c) == 0x10c, "Class_005f0e3c::current_10c");
static_assert(offsetof(Class_005f0e3c, pending_110) == 0x110, "Class_005f0e3c::pending_110");
static_assert(sizeof(Class_005f0e3c) == 0x114, "sizeof Class_005f0e3c");

#endif  // GP4_TYPES_CLASS_005F0E3C_H
