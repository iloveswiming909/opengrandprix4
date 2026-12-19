// Class_005f0504: shared type, adopted 2026-12-10 by the desktop (phase 3) from the laptop's proposal include/gp4/types/proposed/Class_005f0504.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop session 31).
// Root class (no base: the constructor stores the vtable itself at +0x0; single-slot vtable 0x005f0504 =
// the deleting destructor). The Class_005f04b8 manager's +0x4 member: its handle registry and file/path
// service — the `Handles04` accepted code calls it. Allocated by the manager constructor 0x0044a310
// (HeapAlloc 0xbb0 + this constructor); deleted through slot 0 inside the manager destructor 0x0044a5b0
// (`push 1; call [vt]`). Methods 0x00451b20 / 0x00451bb0 / 0x00451c90 (all todo) run at D3D_Init and at
// each menu<->game transition (0x00498220, 0x00495f00); the intrusive-list unlink 0x0044f350 (accepted)
// removes an entry from slots_b90 by the pointer stored at *handle.
//   constructor          0x0044ed00 deferred (ret 4): +0x4 = arg1 (the manager); allocates pool_024
//                        (0x26000, zeroed), pool_028 (0x2a000, zeroed), table_02c (0x1000 = cap_044 dwords,
//                        zeroed) and the three 0xc-byte-record arrays slots_b90 / slots_b94 / slots_ba8
//                        (0x3000 each, zeroed); writes drive_048 (CRT _getdrive + 'A' - 1, ':', NUL) and
//                        dir_04b (the working directory through the CRT, a '\' appended when missing)
//   destructor body      0x00450ff0 todo: frees the six blocks and walks the slot pools releasing their
//                        objects
//   deleting destructor  0x0044ef20 accepted (slot 0): stamps the vtable, runs 0x00450ff0, then
//                        HeapFree(this) on bit 0; ret 4
//   method               0x0044f0a0 todo: allocates an entry in slots_b90: bumps count_b80, reuses
//                        last_b98
//   method               0x0044f350 accepted (regs; pop=4): unlinks the object stored at *handle: finds
//                        the slots_b90 entry whose +8 pointer matches, releases the object through its
//                        vtable slot +8, clears the slot and the handle, remembers the freed index in
//                        last_b98; -1 on null handle / no match
//   method               0x00451b20 todo: walks pool_024 (the menu<->game reload pass)
//   method               0x00451bb0 todo: re-inits the slots_b90 / slots_b94 pools (count/cap pair)
//   method               0x00451c90 todo: re-inits the slots_ba8 pool (cap_ba0)
// Name: none (no string, no community entry; AGENTS.md rule 8). `Handles04` in accepted code is a worker
// placeholder.
// Evidence: tools/laptop_class_scan.py V0x005f0504 --vtable 0x005f0504 plus the disassembly and the
// accepted uses above; `confirmed` marks cite the accepted method 0x0044f350 / stamper 0x0044ef20 by
// hand (tools/laptop_class_status.py prints them provisional if re-run — the known extractor gap).
//
// Size 0xbb0: `push 0xbb0` at 0x0044a372 (HeapAlloc) in the manager constructor 0x0044a310; the farthest
// field is last_bac at +0xbac.
//
// VTABLE: GP4 0x005f0504 (1 slot). 0 0x0044ef20 (accepted, deleting destructor).
// SIZE 0xbb0
#ifndef GP4_TYPES_CLASS_005F0504_H
#define GP4_TYPES_CLASS_005F0504_H

#include <stddef.h>
#include <stdint.h>

#pragma pack(push, 1)
struct Class_005f0504 {
    const void* vtable;             // 0x000 confirmed: 0x0044ef20 (accepted, w) | vtable 0x005f0504
    void* owner_004;                // 0x004 provisional: ctor arg1 (0x0044ed00, deferred), the
                                    //   Class_005f04b8 manager
    uint32_t field_008;             // 0x008 provisional: 0 from 0x0044ed00 (deferred)
    uint32_t field_00c;             // 0x00c provisional: 0 from 0x0044ed00 (deferred); read by 0x00450ff0
                                    //   (todo)
    uint8_t pad_010[4];
    uint8_t flag_014;               // 0x014 provisional: 0 from 0x0044ed00; set to 3 by 0x00495f00 (todo)
    uint8_t pad_015[3];
    uint32_t field_018;             // 0x018 provisional: 0 from 0x0044ed00 (deferred)
    uint8_t cfg_01c[5];             // 0x01c provisional: {0, 1, 7, 0, 1} from 0x0044ed00 (deferred)
    uint8_t pad_021[3];
    void* pool_024;                 // 0x024 provisional: HeapAlloc 0x26000 zeroed (0x0044ed00), freed by
                                    //   0x00450ff0; 0x00451b20 walks it (todo)
    void* pool_028;                 // 0x028 provisional: HeapAlloc 0x2a000 zeroed (0x0044ed00), freed by
                                    //   0x00450ff0
    uint32_t* table_02c;            // 0x02c provisional: HeapAlloc 0x1000 = cap_044 dwords, zeroed
                                    //   (0x0044ed00), freed by 0x00450ff0
    int32_t last_030;               // 0x030 provisional: -1 from 0x0044ed00; read by 0x00450ff0 (todo)
    int32_t last_034;               // 0x034 provisional: -1 from 0x0044ed00; read by 0x00450ff0 (todo)
    int32_t last_038;               // 0x038 provisional: -1 from 0x0044ed00; read by 0x00450ff0 (todo)
    uint32_t cap_03c;               // 0x03c provisional: 0x800 from 0x0044ed00; read by 0x00450ff0 (todo)
    uint32_t cap_040;               // 0x040 provisional: 0x800 from 0x0044ed00; read by 0x00450ff0 (todo)
    uint32_t cap_044;               // 0x044 provisional: 0x400 from 0x0044ed00; table_02c's capacity;
                                    //   read by 0x00450ff0 (todo)
    char drive_048[3];              // 0x048 provisional: "<letter>:\0" from 0x0044ed00: the CRT
                                    //   _getdrive result (0x005db23c, excluded) + 'A' - 1, ':', NUL
    char dir_04b[0xff];             // 0x04b provisional: the working directory from the CRT
                                    //   (0x005db109, excluded, max 0xff) with a '\' appended when
                                    //   missing (0x0044ed00, deferred)
    uint8_t flag_14a;               // 0x14a provisional: 0 from 0x0044ed00 (deferred)
    char buf_14b[0x104];            // 0x14b provisional: a second path buffer; first byte and the byte
                                    //   at +0x24f zeroed by 0x0044ed00 (deferred)
    uint8_t flag_24f;               // 0x24f provisional: 0 from 0x0044ed00 (deferred)
    char buf_250[0x207];            // 0x250 provisional: third path buffer, to path_457
    char path_457[0x80];            // 0x457 provisional: zeroed by 0x0044ed00; 0x00498220 (todo) copies
                                    //   the DAT_009fb2d4 string into it
    char buf_4d7[0x411];            // 0x4d7 provisional: first byte zeroed by 0x0044ed00 (deferred), to
                                    //   field_8e8
    uint32_t field_8e8;             // 0x8e8 provisional: 0 from 0x0044ed00 (deferred)
    uint8_t field_8ec;              // 0x8ec provisional: 8 from 0x0044ed00 (deferred)
    uint8_t pad_8ed[3];
    uint32_t field_8f0;             // 0x8f0 provisional: 0 from 0x0044ed00 (deferred)
    uint32_t field_8f4;             // 0x8f4 provisional: 0x50 from 0x0044ed00 (deferred)
    uint32_t field_8f8;             // 0x8f8 provisional: 4 from 0x0044ed00 (deferred)
    uint8_t pad_8fc[0x280];
    uint8_t flag_b7c;               // 0xb7c provisional: 0 from 0x0044ed00; read by 0x00450ff0 (todo);
                                    //   spec byte of 0x0044ef20's instance
    uint8_t pad_b7d[3];
    uint32_t count_b80;             // 0xb80 confirmed: 0x0044f350 (accepted, r, Count80) | slots_b90's
                                    //   used count; 0x400 from 0x0044ed00 (todo) is its capacity
    uint32_t cap_b84;               // 0xb84 provisional: 0x400 from 0x0044ed00 (deferred); slots_b94's
                                    //   capacity
    uint8_t pad_b88[8];
    void* slots_b90;                // 0xb90 confirmed: 0x0044f350 (accepted, r, Slots90) | the first
                                    //   handle pool: 0xc-byte records, the object pointer at +8;
                                    //   HeapAlloc 0x3000 zeroed (0x0044ed00, deferred)
    void* slots_b94;                // 0xb94 provisional: the second 0xc-byte-record pool; HeapAlloc
                                    //   0x3000 zeroed (0x0044ed00); read by 0x00451bb0 (todo)
    uint32_t last_b98;              // 0xb98 confirmed: 0x0044f350 (accepted, w, Last98) | the last freed
                                    //   slots_b90 index, reused by 0x0044f0a0 (todo); -1 from 0x0044ed00
    int32_t last_b9c;               // 0xb9c provisional: -1 from 0x0044ed00 (deferred); slots_b94's last
                                    //   freed index
    uint32_t cap_ba0;               // 0xba0 provisional: 0x400 from 0x0044ed00 (deferred); slots_ba8's
                                    //   capacity
    uint8_t pad_ba4[4];
    void* slots_ba8;                // 0xba8 provisional: the third 0xc-byte-record pool; HeapAlloc 0x3000
                                    //   zeroed (0x0044ed00); read by 0x00451c90 (todo)
    int32_t last_bac;               // 0xbac provisional: -1 from 0x0044ed00 (deferred); slots_ba8's last
                                    //   freed index
};
#pragma pack(pop)

static_assert(offsetof(Class_005f0504, vtable) == 0x0, "Class_005f0504::vtable");
static_assert(offsetof(Class_005f0504, owner_004) == 0x4, "Class_005f0504::owner_004");
static_assert(offsetof(Class_005f0504, field_008) == 0x8, "Class_005f0504::field_008");
static_assert(offsetof(Class_005f0504, field_00c) == 0xc, "Class_005f0504::field_00c");
static_assert(offsetof(Class_005f0504, flag_014) == 0x14, "Class_005f0504::flag_014");
static_assert(offsetof(Class_005f0504, field_018) == 0x18, "Class_005f0504::field_018");
static_assert(offsetof(Class_005f0504, cfg_01c) == 0x1c, "Class_005f0504::cfg_01c");
static_assert(offsetof(Class_005f0504, pool_024) == 0x24, "Class_005f0504::pool_024");
static_assert(offsetof(Class_005f0504, pool_028) == 0x28, "Class_005f0504::pool_028");
static_assert(offsetof(Class_005f0504, table_02c) == 0x2c, "Class_005f0504::table_02c");
static_assert(offsetof(Class_005f0504, last_030) == 0x30, "Class_005f0504::last_030");
static_assert(offsetof(Class_005f0504, last_034) == 0x34, "Class_005f0504::last_034");
static_assert(offsetof(Class_005f0504, last_038) == 0x38, "Class_005f0504::last_038");
static_assert(offsetof(Class_005f0504, cap_03c) == 0x3c, "Class_005f0504::cap_03c");
static_assert(offsetof(Class_005f0504, cap_040) == 0x40, "Class_005f0504::cap_040");
static_assert(offsetof(Class_005f0504, cap_044) == 0x44, "Class_005f0504::cap_044");
static_assert(offsetof(Class_005f0504, drive_048) == 0x48, "Class_005f0504::drive_048");
static_assert(offsetof(Class_005f0504, dir_04b) == 0x4b, "Class_005f0504::dir_04b");
static_assert(offsetof(Class_005f0504, flag_14a) == 0x14a, "Class_005f0504::flag_14a");
static_assert(offsetof(Class_005f0504, buf_14b) == 0x14b, "Class_005f0504::buf_14b");
static_assert(offsetof(Class_005f0504, flag_24f) == 0x24f, "Class_005f0504::flag_24f");
static_assert(offsetof(Class_005f0504, buf_250) == 0x250, "Class_005f0504::buf_250");
static_assert(offsetof(Class_005f0504, path_457) == 0x457, "Class_005f0504::path_457");
static_assert(offsetof(Class_005f0504, buf_4d7) == 0x4d7, "Class_005f0504::buf_4d7");
static_assert(offsetof(Class_005f0504, field_8e8) == 0x8e8, "Class_005f0504::field_8e8");
static_assert(offsetof(Class_005f0504, field_8ec) == 0x8ec, "Class_005f0504::field_8ec");
static_assert(offsetof(Class_005f0504, field_8f0) == 0x8f0, "Class_005f0504::field_8f0");
static_assert(offsetof(Class_005f0504, field_8f4) == 0x8f4, "Class_005f0504::field_8f4");
static_assert(offsetof(Class_005f0504, field_8f8) == 0x8f8, "Class_005f0504::field_8f8");
static_assert(offsetof(Class_005f0504, flag_b7c) == 0xb7c, "Class_005f0504::flag_b7c");
static_assert(offsetof(Class_005f0504, count_b80) == 0xb80, "Class_005f0504::count_b80");
static_assert(offsetof(Class_005f0504, cap_b84) == 0xb84, "Class_005f0504::cap_b84");
static_assert(offsetof(Class_005f0504, slots_b90) == 0xb90, "Class_005f0504::slots_b90");
static_assert(offsetof(Class_005f0504, slots_b94) == 0xb94, "Class_005f0504::slots_b94");
static_assert(offsetof(Class_005f0504, last_b98) == 0xb98, "Class_005f0504::last_b98");
static_assert(offsetof(Class_005f0504, last_b9c) == 0xb9c, "Class_005f0504::last_b9c");
static_assert(offsetof(Class_005f0504, cap_ba0) == 0xba0, "Class_005f0504::cap_ba0");
static_assert(offsetof(Class_005f0504, slots_ba8) == 0xba8, "Class_005f0504::slots_ba8");
static_assert(offsetof(Class_005f0504, last_bac) == 0xbac, "Class_005f0504::last_bac");
static_assert(sizeof(Class_005f0504) == 0xbb0, "sizeof Class_005f0504");

#endif  // GP4_TYPES_CLASS_005F0504_H
