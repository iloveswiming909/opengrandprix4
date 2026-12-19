// GPAudio: shared type, adopted 2026-12-19 by the desktop (laptop sessions 32-36 re-adoption) from the laptop's proposal include/gp4/types/proposed/GPAudio.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop session 33).
// No base class: the constructor 0x004d6460 stores vtable 0x005f0f4c and calls only the empty routine
// 0x005ae990. One derived class, Class_005f0f64 (0x274, Class_005f0f64.h): its constructor runs
// 0x004d6460 first, stores its own vtable and one own field at +0x270. The base itself is built
// nowhere else - in the game the object is always the derived one, the sound manager
// F1AudioDataReceiver creates at its +0x4.
// The "GPAudio::To3D()" string (0x0066052c) is printed by 0x004d6730, a non-virtual method on this
// layout (called by F1AudioDataTransfer's 0x004cab90 and by 0x004d6724); it also stores its argument
// at +0x260 and clears +0x230.
//   constructor          0x004d6460 accepted (ret 0): stores 0x005f0f4c, sets the flags below, builds
//                        the SlotTable (30 entries) at +0x204 and clears the fields below
//   destructor body      0x004d6620 accepted: stores 0x005f0f4c, clears +0x238 (called by the
//                        deleting destructors of both tables)
//   deleting destructor  0x004d65f0 accepted (slot 0): the body + HeapFree on bit 0
//   virtual              0x004d77e0 deferred (slot 1): reads a file/buffer through the 0x004d4xxx
//                        helpers and passes it to slot+0x20 of the object at +0x238
//   virtual              0x004d6cb0 deferred (slot 2): sets flag +0x8, builds a 0x98-byte object with
//                        0x004cc8b0 (the 0x005f0f38-family sound-object ctor) at +0x208, then fills
//                        the first (6 - count_26c) entries of +0x20c the same way
//   virtual              0x004d77a0 accepted (slot 3): clears flag +0x8, calls slot+8 of the
//                        sound-system object at +0x234, deletes it and clears the pointer
// Name: `GPAudio` from the "GPAudio::To3D()" string in its own method 0x004d6730 (high; the
// CAAudioDriverDX8EAX precedent). The class sits in specs/layouts/gpaudio_004d77a0.json's "GP4 sound
// manager ('GPAudio')" object.
// Evidence: tools/laptop_class_scan.py V0x005f0f4c --vtable 0x005f0f4c and V0x005f0f64 --vtable
// 0x005f0f64 (build/types/classes/) plus the constructor's disassembly.
//
// Size 0x270 (inferred): no site allocates the base on its own; the derived constructor 0x004d87e0
// stores its first own field at +0x270 (the 0x005f0548 precedent, Class_005f0548.h).
//
// VTABLE: GP4 0x005f0f4c (4 slots). 0 0x004d65f0 (accepted, scalar deleting destructor); 1 0x004d77e0
// (deferred); 2 0x004d6cb0 (deferred); 3 0x004d77a0 (accepted).
// SIZE 0x270
#ifndef GP4_TYPES_GPAUDIO_H
#define GP4_TYPES_GPAUDIO_H

#include <stddef.h>
#include <stdint.h>

#include "Class_005fa05c.h"
#include "SlotTable.h"

#pragma pack(push, 1)
struct GPAudio {
    const void* vtable;         // 0x000 confirmed: 0x004d6460 (w), 0x004d6620 (rw), 0x004d87e0 (w) via Class_005f0f64; also another width: 0x004d6620 (a) | vtable 0x005f0f4c (or the derived 0x005f0f64)
    uint8_t flag_004;           // 0x004 confirmed: 0x004d6460 (w) | cleared by the constructor
    uint8_t pad_005;
    uint16_t value_006;         // 0x006 confirmed: 0x004d6460 (w) | cleared by the constructor
    uint8_t flag_008;           // 0x008 confirmed: 0x004d6460 (w), 0x004d77a0 (w) | cleared by both; slot 2 sets it while it builds +0x208/+0x20c
    uint8_t pad_009[0x3];
    uint32_t field_00c;         // 0x00c confirmed: 0x004d6460 (w) | cleared by the constructor
    uint8_t pad_010[0x1ec];
    uint16_t value_1fc;         // 0x1fc confirmed: 0x004d6460 (w) | cleared by the constructor
    uint8_t flag_1fe;           // 0x1fe confirmed: 0x004d6460 (w) | 1 from the constructor
    uint8_t flag_1ff;           // 0x1ff confirmed: 0x004d6460 (w) | 1 from the constructor
    uint8_t flag_200;           // 0x200 confirmed: 0x004d6460 (w) | 1 from the constructor
    uint8_t pad_201[0x3];
    SlotTable* table_204;       // 0x204 confirmed: 0x004d6460 (w), 0x004d6620 (r) | a 30-entry SlotTable (vtable 0x005f9a10, constructor 0x005a7ab0) on HeapAlloc(0x10)
    void* child_208;            // 0x208 confirmed: 0x004d6460 (w), 0x004d6620 (r) | cleared by the constructor; slot 2 fills it with a 0x98-byte object (constructor 0x004cc8b0)
    uint32_t children_20c[6];   // 0x20c partial: only another width: 0x004d6620 (a); multi-field: variable index by 0x004d6460 (uint32_t[6] at +0x20c) | the constructor clears the first (6 - count_26c); slot 2 fills the same range
    uint32_t field_224;         // 0x224 confirmed: 0x004d6460 (w), 0x004d6620 (r) | cleared by the constructor
    uint32_t field_228;         // 0x228 confirmed: 0x004d6460 (w), 0x004d6620 (r) | cleared by the constructor
    uint32_t field_22c;         // 0x22c confirmed: 0x004d6460 (w), 0x004d6620 (r) | cleared by the constructor
    uint32_t field_230;         // 0x230 confirmed: 0x004d6460 (w) | cleared by the constructor and by GPAudio::To3D
    Class_005fa05c* sound_234;  // 0x234 confirmed: 0x004d6460 (w), 0x004d77a0 (rw) | cleared by the constructor; slot 2 (0x004d8840 on the derived) sets it to the sound-system object built by 0x005b18c0, slot 3 calls its slot+8, deletes it and clears it
    void* object_238;           // 0x238 confirmed: 0x004d6460 (w), 0x004d6620 (w) | cleared by the destructor body; slot 1 calls its slot+0x20, GPAudio::To3D calls its slot+0x1c
    uint32_t field_23c;         // 0x23c confirmed: 0x004d6460 (w) | cleared by the constructor
    uint32_t field_240;         // 0x240 confirmed: 0x004d6460 (w) | cleared by the constructor
    uint8_t pad_244[0x4];
    uint32_t field_248;         // 0x248 confirmed: 0x004d6460 (w) | cleared by the constructor
    void* object_24c;           // 0x24c confirmed: 0x004d6460 (w) | cleared by the constructor; GPAudio::To3D releases it through slot+0(1) and clears it
    uint32_t field_250;         // 0x250 confirmed: 0x004d6460 (w) | cleared by the constructor
    uint32_t field_254;         // 0x254 confirmed: 0x004d6460 (w) | cleared by the constructor
    uint32_t field_258;         // 0x258 confirmed: 0x004d6460 (w) | cleared by the constructor
    uint8_t pad_25c[0x4];
    uint32_t arg_260;           // 0x260 confirmed: 0x004d6460 (w) | cleared by the constructor; GPAudio::To3D stores its argument here
    uint16_t value_264;         // 0x264 confirmed: 0x004d6460 (w) | 0xffff from the constructor
    uint8_t flag_266;           // 0x266 confirmed: 0x004d6460 (w) | 1 from the constructor
    uint8_t flag_267;           // 0x267 confirmed: 0x004d6460 (rw) | 1 when the config global 0x007ad898 is 4, else 0
    uint8_t flag_268;           // 0x268 confirmed: 0x004d6460 (w) | 1 from the constructor
    uint8_t flag_269;           // 0x269 confirmed: 0x004d6460 (w) | 0 when the config global 0x007ad898 is 4, else 1
    uint8_t flag_26a;           // 0x26a confirmed: 0x004d6460 (w) | 1 from the constructor
    uint8_t flag_26b;           // 0x26b confirmed: 0x004d6460 (w) | 0 when the config global 0x007ad898 is 4, else 1
    uint8_t count_26c;          // 0x26c confirmed: 0x004d6460 (rw), 0x004d6620 (r) | 2 when flag_267, else 0; counts the entries slot 2 fills in +0x20c
    uint8_t pad_26d[0x3];
};
#pragma pack(pop)

static_assert(offsetof(GPAudio, vtable) == 0x0, "GPAudio::vtable");
static_assert(offsetof(GPAudio, flag_004) == 0x4, "GPAudio::flag_004");
static_assert(offsetof(GPAudio, value_006) == 0x6, "GPAudio::value_006");
static_assert(offsetof(GPAudio, flag_008) == 0x8, "GPAudio::flag_008");
static_assert(offsetof(GPAudio, field_00c) == 0xc, "GPAudio::field_00c");
static_assert(offsetof(GPAudio, value_1fc) == 0x1fc, "GPAudio::value_1fc");
static_assert(offsetof(GPAudio, flag_1fe) == 0x1fe, "GPAudio::flag_1fe");
static_assert(offsetof(GPAudio, flag_1ff) == 0x1ff, "GPAudio::flag_1ff");
static_assert(offsetof(GPAudio, flag_200) == 0x200, "GPAudio::flag_200");
static_assert(offsetof(GPAudio, table_204) == 0x204, "GPAudio::table_204");
static_assert(offsetof(GPAudio, child_208) == 0x208, "GPAudio::child_208");
static_assert(offsetof(GPAudio, children_20c) == 0x20c, "GPAudio::children_20c");
static_assert(offsetof(GPAudio, field_224) == 0x224, "GPAudio::field_224");
static_assert(offsetof(GPAudio, field_228) == 0x228, "GPAudio::field_228");
static_assert(offsetof(GPAudio, field_22c) == 0x22c, "GPAudio::field_22c");
static_assert(offsetof(GPAudio, field_230) == 0x230, "GPAudio::field_230");
static_assert(offsetof(GPAudio, sound_234) == 0x234, "GPAudio::sound_234");
static_assert(offsetof(GPAudio, object_238) == 0x238, "GPAudio::object_238");
static_assert(offsetof(GPAudio, field_23c) == 0x23c, "GPAudio::field_23c");
static_assert(offsetof(GPAudio, field_240) == 0x240, "GPAudio::field_240");
static_assert(offsetof(GPAudio, field_248) == 0x248, "GPAudio::field_248");
static_assert(offsetof(GPAudio, object_24c) == 0x24c, "GPAudio::object_24c");
static_assert(offsetof(GPAudio, field_250) == 0x250, "GPAudio::field_250");
static_assert(offsetof(GPAudio, field_254) == 0x254, "GPAudio::field_254");
static_assert(offsetof(GPAudio, field_258) == 0x258, "GPAudio::field_258");
static_assert(offsetof(GPAudio, arg_260) == 0x260, "GPAudio::arg_260");
static_assert(offsetof(GPAudio, value_264) == 0x264, "GPAudio::value_264");
static_assert(offsetof(GPAudio, flag_266) == 0x266, "GPAudio::flag_266");
static_assert(offsetof(GPAudio, flag_267) == 0x267, "GPAudio::flag_267");
static_assert(offsetof(GPAudio, flag_268) == 0x268, "GPAudio::flag_268");
static_assert(offsetof(GPAudio, flag_269) == 0x269, "GPAudio::flag_269");
static_assert(offsetof(GPAudio, flag_26a) == 0x26a, "GPAudio::flag_26a");
static_assert(offsetof(GPAudio, flag_26b) == 0x26b, "GPAudio::flag_26b");
static_assert(offsetof(GPAudio, count_26c) == 0x26c, "GPAudio::count_26c");
static_assert(sizeof(GPAudio) == 0x270, "sizeof GPAudio");

#endif  // GP4_TYPES_GPAUDIO_H
