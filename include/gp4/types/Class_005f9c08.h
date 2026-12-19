// Class_005f9c08: shared type, adopted 2026-12-19 by the desktop (laptop sessions 32-36 re-adoption) from the laptop's proposal include/gp4/types/proposed/Class_005f9c08.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt @ 302117a (tools/laptop_freshness.py).
// Extents, callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop
// session 36).
// The "voice" class (the committed layout voice_005aaf70.json names it): one entry of a SampleBank
// (SampleBank.h). A voice is a playable-sound instance: +0x1c the sound object, +0x54 the channel
// (0xffff = none), +0x56 the state byte, and a five-entry VoiceSlotTable of labelled parameters
// ("A - Enable/Play (a_bool)", "B - Attenuation (float)", "C - Frequency (float)", "D - Loop (a_bool)",
// "E - Priority (float)", 0x009eceb8..0x009ece5c). The bank load 0x005b0f10 news one per "samh"/"gsmh"
// record and drives its setters; the save 0x005b1540 serialises the same fields back out.
//   base ctors           0x005ac6b0 accepted (id, value -> +0x4/+0x8, vtable 0x005f9c48); 0x005ab660
//                        accepted: builds the +0xc sub-object (0x005a7360, base vtable 0x005f9a04),
//                        stamps 0x005f9c18/0x005f9c1c, clears +0x10
//   constructor          0x005aa160 accepted: runs 0x005ab660, stamps 0x005f9c08 (+0) and 0x005f9c00
//                        (+0xc), stores the owner (a sound object) at +0x1c, sets the defaults below,
//                        queries the owner's vtbl+0xbc into +0x8e, then builds params_014 (capacity 5)
//                        and registers the five labelled parameters
//   destructor body      0x005aa490 accepted: stamps both vtables, cleans the entries params_014
//                        holds (through the secondary table at +0x14), frees the +0x14 table
//   deleting destructor  0x005aa470 accepted (primary slot 0; reached on the secondary interface
//                        through the adjustor 0x005ab4b0, `sub ecx, 0xc; jmp`)
//   secondary slot 0     0x005aabd0 todo: reads four parameter slots of params_014 via 0x005ac770 and
//                        calls the 0x005ab610/0x005ab6xx parameter methods
// The voice methods the bank calls (ecx = this; accepted unless noted): 0x005aaf70 (deferred),
// 0x005aaea0, 0x005aaed0, 0x005aada0, 0x005aae10, 0x005aae40 (sets +0xa8), 0x005aae70 (deferred),
// 0x005ab040, 0x005ab070, 0x005ab340, 0x005ab2b0 (writes +0x48), 0x005ab360 (writes +0x57),
// 0x005aad10 (todo), 0x005ab000, 0x005ab390, 0x005ab3c0.
// Name: low. No string names the class; "voice" is the project's name (specs/layouts/voice_005aaf70.json,
// VoiceSlotTable.h) for this behaviour (channel + state + play parameters + sound object).
// Evidence: tools/laptop_class_scan.py Class_005f9c08 --vtable 0x005f9c08 (build/types/classes/).
//
// Size 0xb0: `push 0xb0; call 0x00446a40` before `call 0x005aa160` at 0x004d5610 in 0x004d5540 and at
// 0x005b11b5 / 0x005b1336 in the bank load; also HeapAlloc(0xb0) in 0x004d2150.
//
// VTABLE: GP4 0x005f9c08 (1 slot) at +0x0; secondary GP4 0x005f9c00 (2 slots) at +0xc. Slot, function,
// ledger state (frozen laptop ledger, 2026-12-08; goes stale as the desktop accepts functions):
//   primary   0 +0x00 0x005aa470 accepted scalar deleting destructor (see above)
//   secondary 0 +0x00 0x005aabd0 todo      (see above)
//   secondary 1 +0x04 0x005ab4b0 excluded  adjustor thunk to 0x005aa470 (compiler; `sub ecx, 0xc; jmp`)
// SIZE 0xb0
#ifndef GP4_TYPES_CLASS_005F9C08_H
#define GP4_TYPES_CLASS_005F9C08_H

#include <stddef.h>
#include <stdint.h>

#include "CAAudioDriverDX8EAX.h"
#include "VoiceSlotTable.h"

#pragma pack(push, 1)
struct Class_005f9c08 {
    // base part (ctors 0x005ac6b0 / 0x005ab660)
    const void* vtable;              // 0x000 confirmed: 0x005aa160 (w), 0x005aa490 (w) | 0x005f9c08
    uint16_t id_004;                 // 0x004 confirmed: 0x005ac6b0 (w) | low word of the ctor's id arg
    uint16_t pad_006;
    uint32_t value_008;              // 0x008 confirmed: 0x005ac6b0 (w) | the ctor's value arg
    const void* vtableSecondary_00c; // 0x00c confirmed: 0x005aa160 (w), 0x005aa490 (w) | 0x005f9c00
                                     // (base 0x005f9a04 built by 0x005a7360, then 0x005f9c1c)
    uint32_t value_010;              // 0x010 confirmed: 0x005ab660 (w) | cleared by the mid ctor
    // voice part (ctor 0x005aa160)
    VoiceSlotTable* params_014;      // 0x014 confirmed: 0x005aa160 (w), 0x005aa490 (r) | five labelled
                                     // parameters (see banner)
    uint16_t field_018;              // 0x018 confirmed: 0x005aa160 (w) | cleared
    uint16_t pad_01a;
    CAAudioDriverDX8EAX* sound_01c;  // 0x01c confirmed: 0x005aa160 (w; ctor arg), 0x005aaf70 readers |
                                     // the sound object (layout sound_005f9eb8); queried at vtbl+0xbc
    uint32_t field_020[6];           // 0x020 confirmed: 0x005aa160 (w) | all cleared
    uint16_t field_038;              // 0x038 confirmed: 0x005aa160 (w) | cleared; persisted by the bank
    uint8_t field_03a;               // 0x03a confirmed: 0x005aa160 (w) | persisted by the bank
    uint8_t field_03b;               // 0x03b confirmed: 0x005aa160 (w) | selects the queried slot
                                     // (+0x2c when 1, else +0x78; voice_005aaf70 evidence)
    uint32_t field_03c;              // 0x03c confirmed: 0x005aa160 (w) | cleared
    uint8_t field_040[4];            // 0x040 declared: the ctor's layout carries the gap, nothing writes it
    uint32_t field_044;              // 0x044 confirmed: 0x005aa160 (w) | default 0x5609
    uint32_t field_048;              // 0x048 confirmed: 0x005aa160 (w=0x15824), 0x005ab2b0 (w)
    uint8_t field_04c;               // 0x04c confirmed: 0x005aa160 (w) | default 1
    uint8_t pad_04d[3];
    uint32_t field_050;              // 0x050 confirmed: 0x005aa160 (w) | cleared
    uint16_t channel_054;            // 0x054 confirmed: 0x005aa160 (w=0xffff), voice_005aaf70 readers |
                                     // 0xffff = no channel, else 0..7 the sound object's tables
    uint8_t state_056;               // 0x056 confirmed: 0x005aa160 (w), voice_005aaf70 readers |
                                     // 1 = query the sound object
    uint8_t field_057;               // 0x057 confirmed: 0x005aa160 (w), 0x005ab360 (w)
    uint32_t field_058;              // 0x058 confirmed: 0x005aa160 (w) | default 0x5622; persisted
    uint32_t field_05c;              // 0x05c confirmed: 0x005aa160 (w) | default 0x10; persisted
    uint32_t field_060;              // 0x060 confirmed: 0x005aa160 (w) | default 0x5622; persisted
    float field_064;                 // 0x064 confirmed: 0x005aa160 (w) | default 100.0f
    float field_068;                 // 0x068 confirmed: 0x005aa160 (w) | default 1e7f
    uint16_t field_06c;              // 0x06c confirmed: 0x005aa160 (w) | default 10000
    uint16_t field_06e;              // 0x06e confirmed: 0x005aa160 (w) | cleared
    uint16_t field_070;              // 0x070 confirmed: 0x005aa160 (w) | default 0xffff
    uint8_t field_072;               // 0x072 confirmed: 0x005aa160 (w) | default 1; persisted
    uint8_t flag_073;                // 0x073 confirmed: 0x005aa160 (w), 0x005aa490 (r)
    uint16_t field_074;              // 0x074 confirmed: 0x005aa160 (w) | persisted by the bank
    uint8_t field_076;               // 0x076 confirmed: 0x005aa160 (w) | cleared
    uint8_t field_077;               // 0x077 confirmed: 0x005aa160 (w) | cleared
    uint32_t field_078;              // 0x078 confirmed: 0x005aa160 (w) | default 3
    uint8_t field_07c;               // 0x07c confirmed: 0x005aa160 (w) | cleared
    uint8_t flag_07d;                // 0x07d confirmed: 0x005aa160 (w), bank load (w=1), 0x005b1540 (r),
                                     // 0x005b1cb0 (r) | set on bank-loaded entries; such entries are
                                     // skipped by the save and keep their +0xa8 block on cleanup
    uint16_t field_07e;              // 0x07e confirmed: 0x005aa160 (w) | cleared
    uint32_t field_080;              // 0x080 confirmed: 0x005aa160 (w) | cleared
    uint8_t field_084;               // 0x084 confirmed: 0x005aa160 (w) | cleared
    uint8_t pad_085[3];
    uint32_t field_088;              // 0x088 provisional: written by the todo load/clone paths
                                     // (0x005b0f10) from file fields; never touched by an accepted method
    uint8_t field_08c;               // 0x08c confirmed: 0x005aa160 (w) | default 0xff
    uint8_t field_08d;               // 0x08d confirmed: 0x005aa160 (w) | cleared
    uint8_t field_08e;               // 0x08e confirmed: 0x005aa160 (w) | the owner's vtbl+0xbc query byte
    uint8_t field_08f;               // 0x08f confirmed: none (gap in the ctor) | declared
    uint16_t field_090[6];           // 0x090 confirmed: 0x005aa160 (w) | all default 10000
    float field_09c;                 // 0x09c confirmed: 0x005aa160 (w) | default 1.0f
    uint16_t field_0a0;              // 0x0a0 confirmed: 0x005aa160 (w) | cleared
    uint16_t field_0a2;              // 0x0a2 confirmed: 0x005aa160 (w) | cleared
    uint32_t field_0a4;              // 0x0a4 confirmed: 0x005aa160 (w) | cleared; persisted
    uint32_t block_0a8;              // 0x0a8 confirmed: 0x005aa160 (w), 0x005b1cb0 (r/free),
                                     // 0x005aae40 (w) | the owned block (the bank's "samd" data);
                                     // HeapFree'd by the bank cleanup when flag_07d is clear
    uint32_t field_0ac;              // 0x0ac confirmed: 0x005aa160 (w) | cleared
};
#pragma pack(pop)

static_assert(offsetof(Class_005f9c08, vtable) == 0x0, "Class_005f9c08::vtable");
static_assert(offsetof(Class_005f9c08, id_004) == 0x4, "Class_005f9c08::id_004");
static_assert(offsetof(Class_005f9c08, value_008) == 0x8, "Class_005f9c08::value_008");
static_assert(offsetof(Class_005f9c08, vtableSecondary_00c) == 0xc, "Class_005f9c08::vtableSecondary_00c");
static_assert(offsetof(Class_005f9c08, value_010) == 0x10, "Class_005f9c08::value_010");
static_assert(offsetof(Class_005f9c08, params_014) == 0x14, "Class_005f9c08::params_014");
static_assert(offsetof(Class_005f9c08, field_018) == 0x18, "Class_005f9c08::field_018");
static_assert(offsetof(Class_005f9c08, sound_01c) == 0x1c, "Class_005f9c08::sound_01c");
static_assert(offsetof(Class_005f9c08, field_020) == 0x20, "Class_005f9c08::field_020");
static_assert(offsetof(Class_005f9c08, field_038) == 0x38, "Class_005f9c08::field_038");
static_assert(offsetof(Class_005f9c08, field_03a) == 0x3a, "Class_005f9c08::field_03a");
static_assert(offsetof(Class_005f9c08, field_03b) == 0x3b, "Class_005f9c08::field_03b");
static_assert(offsetof(Class_005f9c08, field_03c) == 0x3c, "Class_005f9c08::field_03c");
static_assert(offsetof(Class_005f9c08, field_040) == 0x40, "Class_005f9c08::field_040");
static_assert(offsetof(Class_005f9c08, field_044) == 0x44, "Class_005f9c08::field_044");
static_assert(offsetof(Class_005f9c08, field_048) == 0x48, "Class_005f9c08::field_048");
static_assert(offsetof(Class_005f9c08, field_04c) == 0x4c, "Class_005f9c08::field_04c");
static_assert(offsetof(Class_005f9c08, field_050) == 0x50, "Class_005f9c08::field_050");
static_assert(offsetof(Class_005f9c08, channel_054) == 0x54, "Class_005f9c08::channel_054");
static_assert(offsetof(Class_005f9c08, state_056) == 0x56, "Class_005f9c08::state_056");
static_assert(offsetof(Class_005f9c08, field_057) == 0x57, "Class_005f9c08::field_057");
static_assert(offsetof(Class_005f9c08, field_058) == 0x58, "Class_005f9c08::field_058");
static_assert(offsetof(Class_005f9c08, field_05c) == 0x5c, "Class_005f9c08::field_05c");
static_assert(offsetof(Class_005f9c08, field_060) == 0x60, "Class_005f9c08::field_060");
static_assert(offsetof(Class_005f9c08, field_064) == 0x64, "Class_005f9c08::field_064");
static_assert(offsetof(Class_005f9c08, field_068) == 0x68, "Class_005f9c08::field_068");
static_assert(offsetof(Class_005f9c08, field_06c) == 0x6c, "Class_005f9c08::field_06c");
static_assert(offsetof(Class_005f9c08, field_06e) == 0x6e, "Class_005f9c08::field_06e");
static_assert(offsetof(Class_005f9c08, field_070) == 0x70, "Class_005f9c08::field_070");
static_assert(offsetof(Class_005f9c08, field_072) == 0x72, "Class_005f9c08::field_072");
static_assert(offsetof(Class_005f9c08, flag_073) == 0x73, "Class_005f9c08::flag_073");
static_assert(offsetof(Class_005f9c08, field_074) == 0x74, "Class_005f9c08::field_074");
static_assert(offsetof(Class_005f9c08, field_076) == 0x76, "Class_005f9c08::field_076");
static_assert(offsetof(Class_005f9c08, field_077) == 0x77, "Class_005f9c08::field_077");
static_assert(offsetof(Class_005f9c08, field_078) == 0x78, "Class_005f9c08::field_078");
static_assert(offsetof(Class_005f9c08, field_07c) == 0x7c, "Class_005f9c08::field_07c");
static_assert(offsetof(Class_005f9c08, flag_07d) == 0x7d, "Class_005f9c08::flag_07d");
static_assert(offsetof(Class_005f9c08, field_07e) == 0x7e, "Class_005f9c08::field_07e");
static_assert(offsetof(Class_005f9c08, field_080) == 0x80, "Class_005f9c08::field_080");
static_assert(offsetof(Class_005f9c08, field_084) == 0x84, "Class_005f9c08::field_084");
static_assert(offsetof(Class_005f9c08, field_088) == 0x88, "Class_005f9c08::field_088");
static_assert(offsetof(Class_005f9c08, field_08c) == 0x8c, "Class_005f9c08::field_08c");
static_assert(offsetof(Class_005f9c08, field_08d) == 0x8d, "Class_005f9c08::field_08d");
static_assert(offsetof(Class_005f9c08, field_08e) == 0x8e, "Class_005f9c08::field_08e");
static_assert(offsetof(Class_005f9c08, field_08f) == 0x8f, "Class_005f9c08::field_08f");
static_assert(offsetof(Class_005f9c08, field_090) == 0x90, "Class_005f9c08::field_090");
static_assert(offsetof(Class_005f9c08, field_09c) == 0x9c, "Class_005f9c08::field_09c");
static_assert(offsetof(Class_005f9c08, field_0a0) == 0xa0, "Class_005f9c08::field_0a0");
static_assert(offsetof(Class_005f9c08, field_0a2) == 0xa2, "Class_005f9c08::field_0a2");
static_assert(offsetof(Class_005f9c08, field_0a4) == 0xa4, "Class_005f9c08::field_0a4");
static_assert(offsetof(Class_005f9c08, block_0a8) == 0xa8, "Class_005f9c08::block_0a8");
static_assert(offsetof(Class_005f9c08, field_0ac) == 0xac, "Class_005f9c08::field_0ac");
static_assert(sizeof(Class_005f9c08) == 0xb0, "sizeof Class_005f9c08");

#endif  // GP4_TYPES_CLASS_005F9C08_H
