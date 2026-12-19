// Class_005f0548: shared type, adopted 2026-12-19 by the desktop (laptop sessions 32-36 re-adoption) from the laptop's proposal include/gp4/types/proposed/Class_005f0548.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop session 21).
// Base of 3 derived classes (vtables 0x005f0464, 0x005f060c, 0x005f0524). All four are built by the factory 0x00450cb0
// (todo, HeapAlloc of 0x298 / 0x2fc / 0x2a8 / 0x354). It holds a mode at +0x18, an owner object at +0x1ac and an array
// of 0x1cc-byte objects at +0x1f0 (methods index it 0..7).
//   constructor          0x00454370 todo (ret 8): +0x1ac = the first argument, +0x18 = the second; stores 0x005f0548;
//                        the four dwords +0x22c..+0x238 = 3; +0x224 and +0x280 = 1.0f; +0x294 = 1; clears the
//                        other members below (no call, no base class)
//   deleting destructor  0x00454480 todo (slot 2): stores 0x005f0548, runs 0x004545e0, HeapFree on bit 0
//   destructor body      0x004544b0 (excluded: an 11-byte compiler stub) stores 0x005f0548, jumps to 0x004545e0
//   cleanup              0x004545e0 todo: deletes +0x1f0 through its slot 0 with 3 (a vector delete); when +0x1b0
//                        is set, deletes +0x1b4 the same way and frees the seven blocks +0x1b8..+0x1d0, and clears
//                        +0x294; when +0x1d4 / +0x1dc are set, deletes +0x1d8 / +0x1e0; frees +0x1e4; pops the
//                        lists +0x20c (count +0x208; entries -1 skipped, others passed to 0x00451220 on the object at
//                        owner +0x4) and +0x204 (count +0x200; 0x00451370), then frees both; frees the two chains
//                        +0x210 and +0x214 (next pointer at +0x4)
// Each derived constructor runs 0x00454370 first and then stores its own vtable at +0x0 (no secondary vtable);
// each derived destructor body is an 11-byte stub that stores its vtable and jumps to 0x004544b0. Derived header
// (session 21): Class_005f0524.h, the one with an accepted method that uses a field of its own. 0x005f0464 and
// 0x005f060c have none yet (owner answer 2026-12-10 (11.1); notes in docs/types/README.md).
// Name: none. No string names the class (AGENTS.md rule 8); the name is the vtable address.
// Evidence: tools/laptop_class_scan.py V0x005f0548 --vtable 0x005f0548 and the three derived scans
// (build/types/classes/); tools/laptop_ctor_stores.py 0x005f0548.
//
// Size 0x298: the factory 0x00450cb0 allocates the base object with 0x298 (tools/laptop_vtable_coverage.py), the
// constructor's farthest store is the byte at +0x294, and the derived constructors 0x0045f150 (0x005f060c) and
// 0x004522b0 (0x005f0524) store their first own fields at +0x298.
//
// VTABLE: GP4 0x005f0548 (7 slots). 0 and 1 0x00448f80 (accepted, shared: an empty stdcall `ret 0x14`); 2 0x00454480
//   (todo, deleting destructor; 0x00448f90 / 0x0045f190 / 0x00452330 accepted in the derived tables); 3 0x00456650
//   (todo, shared by 0x005f0464); 4 0x00457060 (todo, shared by 0x005f0464 and 0x005f0524; 0x005f060c overrides it
//   with 0x0045f900, which calls it); 5 0x00458850 (todo, shared by 0x005f0464 and 0x005f060c); 6 0x004596b0
//   (accepted, shared by 0x005f0464 and 0x005f060c; 0x00454290 in 0x005f0524).
// SIZE 0x298
#ifndef GP4_TYPES_CLASS_005F0548_H
#define GP4_TYPES_CLASS_005F0548_H

#include <stddef.h>
#include <stdint.h>

#pragma pack(push, 1)
struct Class_005f0548 {
    const void* vtable;         // 0x000 provisional: stored by the constructor 0x00454370 (todo) | vtable 0x005f0548 (or a derived one)
    uint8_t pad_004[0x14];
    int32_t mode;               // 0x018 confirmed: 0x004596b0 (r) | the constructor's second argument; slot 6 0x004596b0 writes 0x15 for 1, 0x25 for 2, else 5
    uint32_t field_01c;         // 0x01c provisional: cleared by the constructor 0x00454370 (todo)
    uint8_t pad_020[0x80];
    uint8_t field_0a0;          // 0x0a0 provisional: cleared by the constructor
    uint8_t pad_0a1[0x103];
    uint32_t field_1a4;         // 0x1a4 provisional: cleared by the constructor
    uint32_t field_1a8;         // 0x1a8 provisional: cleared by the constructor
    void* owner;                // 0x1ac provisional: the constructor's first argument | the cleanup reads the object at its +0x4
    uint32_t group_1b0;         // 0x1b0 provisional: cleared by the constructor | when set, the cleanup releases +0x1b4..+0x1d0 and clears +0x294
    void* object_1b4;           // 0x1b4 provisional: cleared by the constructor | deleted by the cleanup through slot 0 with 3
    union {
        struct {
            void* blocks_1b8[7];        // 0x1b8 provisional: freed by the cleanup 0x004545e0 (todo); the constructor does not store them
        };
        struct {
            void* pad_1b8_alias[2];
            uint8_t* unk_1c0;  // byte-block view of blocks_1b8[2]; record access by 0x00457060
            void* pad_1c4_alias[4];
        };
    };
    uint32_t flag_1d4;          // 0x1d4 provisional: cleared by the constructor | when set, the cleanup deletes +0x1d8
    void* object_1d8;           // 0x1d8 provisional: cleared by the constructor | deleted through slot 0 with 3
    uint32_t flag_1dc;          // 0x1dc provisional: cleared by the constructor | when set, the cleanup deletes +0x1e0
    void* object_1e0;           // 0x1e0 provisional: cleared by the constructor | deleted through slot 0 with 3
    void* block_1e4;            // 0x1e4 provisional: cleared by the constructor | freed by the cleanup
    uint32_t unk_1e8;             // 0x1e8 confirmed: 0x00457060 (r) | count of block_1e4 dwords cleared when its index argument is -1
    uint32_t field_1ec;         // 0x1ec provisional: cleared by the constructor
    uint8_t* records;           // 0x1f0 confirmed: 0x00454290 (r) via Class_005f0524, 0x00457060 (r), 0x004596b0 (r) | cleared by the constructor; an array of 0x1cc-byte objects, deleted with a vector delete (slot 0 with 3)
    uint32_t field_1f4;         // 0x1f4 provisional: cleared by the constructor
    uint8_t field_1f8;          // 0x1f8 provisional: cleared by the constructor
    uint8_t pad_1f9[0x3];
    uint32_t field_1fc;         // 0x1fc provisional: cleared by the constructor
    uint32_t count_200;         // 0x200 provisional: cleared by the constructor | entries in +0x204
    uint32_t* list_204;         // 0x204 provisional: cleared by the constructor | popped by the cleanup (0x00451370 on each), then freed
    uint32_t count_208;         // 0x208 provisional: cleared by the constructor | entries in +0x20c
    int32_t* list_20c;          // 0x20c provisional: cleared by the constructor | popped by the cleanup (-1 skipped, 0x00451220 on the others), then freed
    void* chain_210;            // 0x210 provisional: cleared by the constructor | a heap chain (next at +0x4) freed by the cleanup
    void* chain_214;            // 0x214 provisional: cleared by the constructor | a heap chain (next at +0x4) freed by the cleanup
    uint8_t flag_218;           // 0x218 provisional: written by 0x00454800 (todo, out argument) and read by the loader slot 0x00456650 (todo) | passed on to 0x004664d0 per record
    uint8_t pad_219[0x3];
    void* loader_21c;           // 0x21c provisional: stored and read by the loader slot 0x00456650 (todo) | its argument: the parser object ([arg+8] is the GP4MESH file name)
    uint32_t field_220;         // 0x220 provisional: cleared by the constructor
    float scale_224;            // 0x224 provisional: 1.0f from the constructor
    uint32_t field_228;         // 0x228 provisional: cleared by the constructor
    int32_t values_22c[4];      // 0x22c provisional: each 3 from the constructor
    uint8_t flag_23c;           // 0x23c confirmed: 0x004523d0 (r) via Class_005f0524, 0x00454290 (r) via Class_005f0524 | cleared by the constructor; when set, 0x005f0524's slot 0 records 16-byte entries and its slot 6 sets record bits
    uint8_t pad_23d[0x17];
    uint32_t field_254;         // 0x254 provisional: cleared by the constructor
    uint32_t field_258;         // 0x258 provisional: cleared by the constructor
    uint8_t pad_25c[0x24];
    float scale_280;            // 0x280 provisional: 1.0f from the constructor
    uint32_t field_284;         // 0x284 provisional: cleared by the constructor
    uint8_t pad_288[0x4];
    uint32_t field_28c;         // 0x28c provisional: cleared by the constructor
    uint32_t field_290;         // 0x290 provisional: cleared by the constructor
    uint8_t flag_294;           // 0x294 provisional: 1 from the constructor | the cleanup clears it with +0x1b0
    uint8_t pad_295[0x3];
};
#pragma pack(pop)

static_assert(offsetof(Class_005f0548, vtable) == 0x0, "Class_005f0548::vtable");
static_assert(offsetof(Class_005f0548, mode) == 0x18, "Class_005f0548::mode");
static_assert(offsetof(Class_005f0548, field_01c) == 0x1c, "Class_005f0548::field_01c");
static_assert(offsetof(Class_005f0548, field_0a0) == 0xa0, "Class_005f0548::field_0a0");
static_assert(offsetof(Class_005f0548, field_1a4) == 0x1a4, "Class_005f0548::field_1a4");
static_assert(offsetof(Class_005f0548, field_1a8) == 0x1a8, "Class_005f0548::field_1a8");
static_assert(offsetof(Class_005f0548, owner) == 0x1ac, "Class_005f0548::owner");
static_assert(offsetof(Class_005f0548, group_1b0) == 0x1b0, "Class_005f0548::group_1b0");
static_assert(offsetof(Class_005f0548, object_1b4) == 0x1b4, "Class_005f0548::object_1b4");
static_assert(offsetof(Class_005f0548, blocks_1b8) == 0x1b8, "Class_005f0548::blocks_1b8");
static_assert(offsetof(Class_005f0548, flag_1d4) == 0x1d4, "Class_005f0548::flag_1d4");
static_assert(offsetof(Class_005f0548, object_1d8) == 0x1d8, "Class_005f0548::object_1d8");
static_assert(offsetof(Class_005f0548, flag_1dc) == 0x1dc, "Class_005f0548::flag_1dc");
static_assert(offsetof(Class_005f0548, object_1e0) == 0x1e0, "Class_005f0548::object_1e0");
static_assert(offsetof(Class_005f0548, block_1e4) == 0x1e4, "Class_005f0548::block_1e4");
static_assert(offsetof(Class_005f0548, unk_1e8) == 0x1e8, "Class_005f0548::unk_1e8");
static_assert(offsetof(Class_005f0548, field_1ec) == 0x1ec, "Class_005f0548::field_1ec");
static_assert(offsetof(Class_005f0548, records) == 0x1f0, "Class_005f0548::records");
static_assert(offsetof(Class_005f0548, field_1f4) == 0x1f4, "Class_005f0548::field_1f4");
static_assert(offsetof(Class_005f0548, field_1f8) == 0x1f8, "Class_005f0548::field_1f8");
static_assert(offsetof(Class_005f0548, field_1fc) == 0x1fc, "Class_005f0548::field_1fc");
static_assert(offsetof(Class_005f0548, count_200) == 0x200, "Class_005f0548::count_200");
static_assert(offsetof(Class_005f0548, list_204) == 0x204, "Class_005f0548::list_204");
static_assert(offsetof(Class_005f0548, count_208) == 0x208, "Class_005f0548::count_208");
static_assert(offsetof(Class_005f0548, list_20c) == 0x20c, "Class_005f0548::list_20c");
static_assert(offsetof(Class_005f0548, chain_210) == 0x210, "Class_005f0548::chain_210");
static_assert(offsetof(Class_005f0548, chain_214) == 0x214, "Class_005f0548::chain_214");
static_assert(offsetof(Class_005f0548, flag_218) == 0x218, "Class_005f0548::flag_218");
static_assert(offsetof(Class_005f0548, loader_21c) == 0x21c, "Class_005f0548::loader_21c");
static_assert(offsetof(Class_005f0548, field_220) == 0x220, "Class_005f0548::field_220");
static_assert(offsetof(Class_005f0548, scale_224) == 0x224, "Class_005f0548::scale_224");
static_assert(offsetof(Class_005f0548, field_228) == 0x228, "Class_005f0548::field_228");
static_assert(offsetof(Class_005f0548, values_22c) == 0x22c, "Class_005f0548::values_22c");
static_assert(offsetof(Class_005f0548, flag_23c) == 0x23c, "Class_005f0548::flag_23c");
static_assert(offsetof(Class_005f0548, field_254) == 0x254, "Class_005f0548::field_254");
static_assert(offsetof(Class_005f0548, field_258) == 0x258, "Class_005f0548::field_258");
static_assert(offsetof(Class_005f0548, scale_280) == 0x280, "Class_005f0548::scale_280");
static_assert(offsetof(Class_005f0548, field_284) == 0x284, "Class_005f0548::field_284");
static_assert(offsetof(Class_005f0548, field_28c) == 0x28c, "Class_005f0548::field_28c");
static_assert(offsetof(Class_005f0548, field_290) == 0x290, "Class_005f0548::field_290");
static_assert(offsetof(Class_005f0548, flag_294) == 0x294, "Class_005f0548::flag_294");
static_assert(sizeof(Class_005f0548) == 0x298, "sizeof Class_005f0548");

#endif  // GP4_TYPES_CLASS_005F0548_H
