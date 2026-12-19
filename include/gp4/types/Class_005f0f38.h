// Class_005f0f38: shared type, adopted 2026-12-19 by the desktop (laptop sessions 32-36 re-adoption) from the laptop's proposal include/gp4/types/proposed/Class_005f0f38.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop session 20).
// Base of 13 derived classes (vtables 0x005f0cc4, 0x005f0cdc, 0x005f0db8, 0x005f0e00, 0x005f0e18, 0x005f0e3c,
// 0x005f0e54, 0x005f0e6c, 0x005f0ebc, 0x005f0ed4, 0x005f0eec, 0x005f0f08, 0x005f0f20). It owns a voice table at
// +0x5c, a slot table at +0x54 and a dword array at +0x60.
// Base chain (the same roots as Class_005f9e9c.h; both are 1-slot tables, named here only):
//   0x005ac6b0 (accepted)  root, vtable 0x005f9c48: stores the low word of `id` at +0x4 and `value` at +0x8;
//                          destructor body 0x005ac6f0 (accepted)
//   0x005a7360 (accepted)  secondary base at +0xc: stores the 2-slot utility vtable 0x005f9a04; destructor 0x005a7390
// This class:
//   constructor          0x004d4800 todo (ret 0x14): runs 0x005ac6b0 (id, value) and 0x005a7360 on +0xc, stores
//                        0x005f0f38 (+0x0) and 0x005f0f30 (+0xc), clears +0x14..+0x34, +0x40, +0x42, +0x50, +0x58
//                        and +0x65; `new(0x10)` VoiceSlotTable (0x005ac700, capacity = a byte argument) into +0x5c;
//                        `new(0x10)` SlotTable (0x005a7ab0, capacity = a byte argument) into +0x54; `new(n * 4)`
//                        into +0x60, zeroed, with n a byte argument; stores another byte argument at +0x64; +0x10 = 1,
//                        +0x38 = 1.0f, +0x3c = 10,000,000.0f, the six words +0x44..+0x4e = 10000, +0x66 = 0xff
//   deleting destructor  0x004d4970 accepted (slot 0): runs 0x004d4990, then operator delete 0x00446a60 on bit 0
//   destructor body      0x004d4990 todo: stores 0x005f0f38 / 0x005f0f30; deletes every entry of the +0x5c table
//                        (0x005ac790 count, 0x005ac770 get, each through its slot 0 with 1), then +0x5c and +0x54
//                        through their slot +0x2c with 1; frees +0x60; runs 0x005a7390 on +0xc, then 0x005ac6f0
// Every derived constructor runs 0x004d4800 and then stores its own pair of vtables at +0x0 and +0xc; every derived
// destructor body stores that pair and tail-jumps to 0x004d4990 (for example 0x004ca200 / 0x004ca2a0 for
// 0x005f0cdc, which then stores its own fields from +0x68). Derived headers (sessions 20, 29):
// Class_005f0e00.h, Class_005f0ed4.h and Class_005f0eec.h (session 20, the three with an accepted method that
// uses a field of their own), Class_005f0e3c.h (adopted), and Class_005f0cc4.h, Class_005f0cdc.h,
// Class_005f0db8.h, Class_005f0e18.h, Class_005f0e54.h, Class_005f0e6c.h and Class_005f0f20.h (session 29, the
// seven remaining classes with open methods); 0x005f0ebc and 0x005f0f08 have no header yet (no open methods:
// every slot, constructor and destructor already has a ledger row).
// Name: none. No string names the class (AGENTS.md rule 8); the name is the vtable address.
// Evidence: tools/laptop_class_scan.py V0x005f0f38 --vtable 0x005f0f38 and the 13 derived scans (build/types/classes/).
//
// Size 0x68: the base constructor's farthest store is the byte at +0x66, and the derived constructor 0x004ca200
// (0x005f0cdc, allocated with 0x70) stores its first own field at +0x68.
//
// VTABLE: GP4 0x005f0f38 (4 slots). 0 0x004d4970 (accepted, deleting destructor); 1 0x004d4ab0 (deferred, shared
//   by 0x005f0cdc, 0x005f0ebc, 0x005f0ed4, 0x005f0eec, 0x005f0f08); 2 0x004d4b00 (deferred, shared by all 13 derived
//   tables except 0x005f0cc4); 3 0x004d4a60 (deferred).
// SIZE 0x68
#ifndef GP4_TYPES_CLASS_005F0F38_H
#define GP4_TYPES_CLASS_005F0F38_H

#include <stddef.h>
#include <stdint.h>

#pragma pack(push, 1)
struct Class_005f0f38 {
    const void* vtable;      // 0x000 confirmed: 0x004c9460 (w) via Class_005f0cc4, 0x004c9540 (w) via Class_005f0cc4, 0x004ca200 (w) via Class_005f0cdc, 0x004ca2a0 (w) via Class_005f0cdc +15 | vtable 0x005f0f38, or the derived class's
    uint16_t id;             // 0x004 provisional: stored by the root constructor 0x005ac6b0 (accepted, class 0x005f9c48, not tied here) | low word of the constructor's `id`
    uint8_t pad_006[0x2];
    uint32_t value;          // 0x008 provisional: stored by the root constructor 0x005ac6b0 (accepted, class 0x005f9c48, not tied here)
    const void* vtable_00c;  // 0x00c confirmed: 0x004c9460 (w) via Class_005f0cc4, 0x004c9540 (w) via Class_005f0cc4, 0x004ca200 (w) via Class_005f0cdc, 0x004ca2a0 (w) via Class_005f0cdc +15; also another width: 0x004cd690 (a), 0x004d13d0 (a) | secondary base: 0x005f0f30, or the derived class's; 0x005a7360 stores 0x005f9a04 first
    uint8_t flag_010;        // 0x010 provisional: set to 1 by 0x004d4800 (todo)
    uint8_t pad_011[0x3];
    uint32_t field_014;      // 0x014 provisional: cleared by 0x004d4800 (todo)
    uint32_t field_018;      // 0x018 provisional: cleared by 0x004d4800 (todo)
    uint32_t field_01c;      // 0x01c provisional: cleared by 0x004d4800 (todo)
    uint32_t field_020;      // 0x020 provisional: cleared by 0x004d4800 (todo)
    uint32_t field_024;      // 0x024 provisional: cleared by 0x004d4800 (todo)
    uint32_t field_028;      // 0x028 provisional: cleared by 0x004d4800 (todo)
    uint32_t field_02c;      // 0x02c provisional: cleared by 0x004d4800 (todo)
    uint32_t field_030;      // 0x030 provisional: cleared by 0x004d4800 (todo)
    uint32_t field_034;      // 0x034 provisional: cleared by 0x004d4800 (todo)
    float scale_038;         // 0x038 provisional: set to 1.0f (0x3f800000) by 0x004d4800 (todo)
    float limit_03c;         // 0x03c provisional: set to 10,000,000.0f (0x4b189680) by 0x004d4800 (todo)
    uint16_t field_040;      // 0x040 provisional: cleared by 0x004d4800 (todo)
    uint8_t field_042;       // 0x042 provisional: cleared by 0x004d4800 (todo)
    uint8_t pad_043[0x1];
    uint16_t words_044[6];   // 0x044 provisional: each set to 10000 by 0x004d4800 (todo)
    uint8_t field_050;       // 0x050 provisional: cleared by 0x004d4800 (todo)
    uint8_t pad_051[0x3];
    void* table_054;         // 0x054 provisional: new(0x10) SlotTable (0x005a7ab0) in 0x004d4800; deleted through its slot +0x2c by 0x004d4990 (both todo) | SlotTable.h
    void* link_058;          // 0x058 confirmed: 0x004cd0e0 (r) via Class_005f0e18, 0x004cd4d0 (r) via Class_005f0e3c, 0x004cd6f0 (r) via Class_005f0e54, 0x004d4800 (w) | a pointer: 0x004cd4d0 loads [+0x58]+0x6c, copies +0x58 to +0x68 (Class_005f0e3c::link_068); cleared by 0x004d4800 (todo)
    void* voices_05c;        // 0x05c provisional: new(0x10) VoiceSlotTable (0x005ac700) in 0x004d4800; its entries and itself deleted by 0x004d4990 (both todo) | VoiceSlotTable.h
    uint32_t* array_060;     // 0x060 provisional: new(n * 4), zeroed, in 0x004d4800; freed by 0x004d4990 (both todo)
    uint8_t count_064;       // 0x064 provisional: a byte argument of 0x004d4800 (todo)
    uint8_t field_065;       // 0x065 provisional: cleared by 0x004d4800 (todo)
    uint8_t field_066;       // 0x066 provisional: set to 0xff by 0x004d4800 (todo)
    uint8_t pad_067[0x1];
};
#pragma pack(pop)

static_assert(offsetof(Class_005f0f38, vtable) == 0x0, "Class_005f0f38::vtable");
static_assert(offsetof(Class_005f0f38, id) == 0x4, "Class_005f0f38::id");
static_assert(offsetof(Class_005f0f38, value) == 0x8, "Class_005f0f38::value");
static_assert(offsetof(Class_005f0f38, vtable_00c) == 0xc, "Class_005f0f38::vtable_00c");
static_assert(offsetof(Class_005f0f38, flag_010) == 0x10, "Class_005f0f38::flag_010");
static_assert(offsetof(Class_005f0f38, field_014) == 0x14, "Class_005f0f38::field_014");
static_assert(offsetof(Class_005f0f38, field_018) == 0x18, "Class_005f0f38::field_018");
static_assert(offsetof(Class_005f0f38, field_01c) == 0x1c, "Class_005f0f38::field_01c");
static_assert(offsetof(Class_005f0f38, field_020) == 0x20, "Class_005f0f38::field_020");
static_assert(offsetof(Class_005f0f38, field_024) == 0x24, "Class_005f0f38::field_024");
static_assert(offsetof(Class_005f0f38, field_028) == 0x28, "Class_005f0f38::field_028");
static_assert(offsetof(Class_005f0f38, field_02c) == 0x2c, "Class_005f0f38::field_02c");
static_assert(offsetof(Class_005f0f38, field_030) == 0x30, "Class_005f0f38::field_030");
static_assert(offsetof(Class_005f0f38, field_034) == 0x34, "Class_005f0f38::field_034");
static_assert(offsetof(Class_005f0f38, scale_038) == 0x38, "Class_005f0f38::scale_038");
static_assert(offsetof(Class_005f0f38, limit_03c) == 0x3c, "Class_005f0f38::limit_03c");
static_assert(offsetof(Class_005f0f38, field_040) == 0x40, "Class_005f0f38::field_040");
static_assert(offsetof(Class_005f0f38, field_042) == 0x42, "Class_005f0f38::field_042");
static_assert(offsetof(Class_005f0f38, words_044) == 0x44, "Class_005f0f38::words_044");
static_assert(offsetof(Class_005f0f38, field_050) == 0x50, "Class_005f0f38::field_050");
static_assert(offsetof(Class_005f0f38, table_054) == 0x54, "Class_005f0f38::table_054");
static_assert(offsetof(Class_005f0f38, link_058) == 0x58, "Class_005f0f38::link_058");
static_assert(offsetof(Class_005f0f38, voices_05c) == 0x5c, "Class_005f0f38::voices_05c");
static_assert(offsetof(Class_005f0f38, array_060) == 0x60, "Class_005f0f38::array_060");
static_assert(offsetof(Class_005f0f38, count_064) == 0x64, "Class_005f0f38::count_064");
static_assert(offsetof(Class_005f0f38, field_065) == 0x65, "Class_005f0f38::field_065");
static_assert(offsetof(Class_005f0f38, field_066) == 0x66, "Class_005f0f38::field_066");
static_assert(sizeof(Class_005f0f38) == 0x68, "sizeof Class_005f0f38");

#endif  // GP4_TYPES_CLASS_005F0F38_H
