// CReflectedScene: shared type, adopted 2026-12-10 by the desktop (phase 3) from the laptop's proposal include/gp4/types/proposed/CReflectedScene.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop session 30).
// Root class (no base: the constructor stores the vtable itself at +0x0; single-slot vtable 0x005f0b48 =
// the deleting destructor). Built once by 0x00495f00 (D3D_MenuToGameInit, todo): the memory-section tag
// "CReflectedScene" (0x0064a538, 0x0046b080) wraps exactly the `push 0x13c` HeapAlloc + this constructor,
// the way the parallel tags in the same function name their allocations ("LOD manager", "Haze manager",
// "CGP4Vdu"); the result is stored in the global 0x00a519e8, copied to 0x00a4d68c by the callers of the
// table-0xa51fd8 methods 0x0048a7a0 / 0x0048a880 and into the render manager's per-record arrays, and
// deleted through slot 0 by 0x00497d10 (todo, `call [vtab](1)`).
//   constructor          0x004af130 todo (ret 0x14): +0x4 = arg1 (owner, the 0x00a4dc28 object; every
//                        method calls through it to the config functions 0x0044c970, 0x0044ad60,
//                        0x0044cb20, 0x0044c4c0, 0x0044c980, 0x0044d290, 0x0044f0a0); +0x64 = arg2 (mode,
//                        dispatched 0..5); +0x54 = byte arg3; flag_008 when arg4 is 0x14/0x15/0x16;
//                        creates the +0xc edi*edi texture (0x005608f2) and the mode-dependent +0x30..+0x38
//                        interfaces (0x00464b20), fills both D3DVIEWPORT8s, calls 0x004afbd0 and
//                        0x004af720, sets dirty_0fc and flags_068
//   destructor body      0x004b00a0 accepted: frees the seven heap blocks, releases the six interfaces,
//                        unlinks both list nodes (0x0044f350 through owner+4) and updates the owner flags
//   deleting destructor  0x004af6f0 accepted (slot 0): runs 0x004b00a0, HeapFree(this) on bit 0; ret 4
//   method               0x004afbd0 todo: walks the node_058 list and calls the nodes' [vt+0x2c] virtual;
//                        reads view_03c.Width/Height (+0x44/+0x48) as ints when flag_054 is set
//   method               0x004af720 todo: rebuilds the node_0f0 list from a 6-dword record argument
//                        (0x00499f50's output when absent); updates count_0f4 / count_0f8
//   method               0x004b09f0 todo: no-op when mode_064 is 0 or 5 or iface_00c is null; sets
//                        dirty_0fc when the cached +0x10c/+0x110 differ from the current 0x00499f50
//                        values, then calls 0x004af720 and clears it; writes config key 0x1c
//   method               0x004b01e0 todo (ret 4): field_138 = arg1, writes field_06c, fills buf_070 /
//                        buf_0b0
//   method               0x004b04b0 todo: uses iface_00c, flag_008, buf_070, buf_0b0
//   method               0x004b06c0 todo (ret 4): dispatches on mode_064 (1 and 4 vs 2 and 3)
//   method               0x004b0cf0 todo: reads the owner nine times
//   method               0x004b13b0 todo (ret 0x1c): reads config key 0x8b on the owner, scales its RGB
//                        by the float argument, builds a stack Class_005f0b44 (Class_005f0b44.h) and runs
//                        its 0x004aed60 (gather + sort) and 0x004aee80 (issue) passes; this is the
//                        reflection draw entry, called by the render manager's 0x00488ed0 with ecx =
//                        0x00a4d68c or a per-record pointer
// Name: `CReflectedScene`, medium (docs/names/classes.in.tsv): the memory-section tag names the single
// allocation inside it. Evidence: tools/laptop_class_scan.py V0x005f0b48 --vtable 0x005f0b48 plus the
// methods above.
//
// Size 0x13c: `push 0x13c` at 0x004968b5 (HeapAlloc(GetProcessHeap(), 0, n)) in 0x00495f00; the farthest
// field is field_138.
//
// VTABLE: GP4 0x005f0b48 (1 slot). 0 0x004af6f0 (accepted, deleting destructor). The excluded 0x004b00a7
//   is a second entry 7 bytes into the destructor body (same vtable store).
// SIZE 0x13c
#ifndef GP4_TYPES_CREFLECTEDSCENE_H
#define GP4_TYPES_CREFLECTEDSCENE_H

#include <stddef.h>
#include <stdint.h>

#include <gp4/d3d8.h>

struct IUnknown_;

#pragma pack(push, 1)
struct CReflectedScene {
    const void* vtable;          // 0x000 confirmed: 0x004b00a0 (w, decl Vtable00) | vtable 0x005f0b48
    void* owner_004;             // 0x004 confirmed: 0x004b00a0 (r, decl Owner04) | ctor arg1, the
                                 //   0x00a4dc28 object; owner+4 is the list owner for the unlink calls
    uint8_t flag_008;            // 0x008 provisional: set by 0x004af130 (todo): 1 when arg4 is
                                 //   0x14/0x15/0x16 and on the 0x4af5b2 path; read by 0x004b04b0 (todo)
    uint8_t pad_009[0x3];
    IDirect3DTexture8* tex_00c;  // 0x00c confirmed: 0x004b00a0 (r, decl Object0c) | created by the
                                 //   ctor's 0x005608f2 call as an edi*edi texture (spec:
                                 //   com=IDirect3DTexture8); released in the destructor
    IUnknown_* iface_010;        // 0x010 confirmed: 0x004b00a0 (r, decl Object10) | released;
                                 //   non-null gates 0x004b09f0 (spec: com=IDirect3DTexture8)
    IUnknown_* iface_014;        // 0x014 confirmed: 0x004b00a0 (r, decl Object14) | obtained through a
                                 //   virtual call ([vt+0x14]) on tex_00c in the ctor (spec:
                                 //   com=IDirect3DTexture8); released
    D3DVIEWPORT8 view_018;       // 0x018 provisional: written whole by 0x004af130 (todo): X = Y =
                                 //   MinZ = 0, Width/Height = args, MaxZ = 1.0f
    IDirect3DTexture8* tex_030;  // 0x030 confirmed: 0x004b00a0 (r, decl Object30) | created by the
                                 //   ctor's 0x005608f2 call (spec: com=IDirect3DTexture8); released
    IUnknown_* iface_034;        // 0x034 confirmed: 0x004b00a0 (r, decl Object34) | filled by the
                                 //   ctor's 0x00464b20 calls per mode (spec: com=IDirect3DTexture8);
                                 //   released
    IUnknown_* iface_038;        // 0x038 confirmed: 0x004b00a0 (r, decl Object38) | as iface_034;
                                 //   released
    D3DVIEWPORT8 view_03c;       // 0x03c provisional: written whole by 0x004af130 (todo): X = Y =
                                 //   MinZ = 0, MaxZ = 1.0f; Width/Height (+0x44/+0x48) read as ints
                                 //   by 0x004afbd0 (todo)
    uint8_t flag_054;            // 0x054 provisional: byte arg3 of 0x004af130 (todo); compared to 1
                                 //   by 0x004afbd0 (todo)
    uint8_t pad_055[0x3];
    void* node_058;              // 0x058 confirmed: 0x004b00a0 (a/r, decl Slot58) | intrusive list
                                 //   node pointer: 0x004afbd0 calls the node's [vt+0x2c]; unlinked
                                 //   through 0x0044f350(owner+4, &node_058) in the destructor
    uint32_t field_05c;          // 0x05c provisional: copied from DAT_00ae6620 by 0x004af130 (todo);
                                 //   shifted >>3 for a count there
    uint32_t field_060;          // 0x060 provisional: copied from DAT_00ae6624 by 0x004af130 (todo)
    int32_t mode_064;            // 0x064 provisional: arg2 of 0x004af130 (todo); 0 and 5 disable
                                 //   0x004b09f0; 0x004b06c0 branches 1,4 vs 2,3; forced to 1 on the
                                 //   ctor's 0x4af56f path
    uint32_t flags_068;          // 0x068 provisional: set to 0x80005 by 0x004af130 (todo)
    uint32_t field_06c;          // 0x06c provisional: written by 0x004b01e0 (todo), read by
                                 //   0x004b13b0 (todo: the count argument of 0x004aed60)
    uint8_t buf_070[0x40];       // 0x070 provisional: embedded record, its address passed to
                                 //   0x004aed60 by 0x004b13b0 and used by 0x004b01e0 / 0x004b04b0
                                 //   (all todo); ends at buf_0b0
    uint8_t buf_0b0[0x40];       // 0x0b0 provisional: embedded record, its address used by
                                 //   0x004b01e0 / 0x004b04b0 (todo); ends at node_0f0
    void* node_0f0;              // 0x0f0 confirmed: 0x004b00a0 (a/r, decl Slotf0) | second intrusive
                                 //   list node; non-null gates 0x004af720 / 0x004b09f0; unlinked
                                 //   through 0x0044f350(owner+4, &node_0f0) in the destructor
    uint32_t count_0f4;          // 0x0f4 provisional: set by 0x004af130 (todo); rw by 0x004af720 /
                                 //   0x004b09f0 (the node_0f0 list's size)
    uint32_t count_0f8;          // 0x0f8 provisional: set by 0x004af130 (todo); rw by 0x004af720 /
                                 //   0x004b09f0
    uint8_t dirty_0fc;           // 0x0fc provisional: set to 1 at the end of 0x004af130 and by
                                 //   0x004b09f0 when the cached pair diverges; cleared after the
                                 //   rebuild (all todo)
    uint8_t pad_0fd[0x3];
    void* block_100;             // 0x100 confirmed: 0x004b00a0 (r, decl Block100) | the ctor's
                                 //   0x005dbeed allocation of edi*edi*8 bytes (the packed reflection
                                 //   buffer); freed
    uint32_t cache_104[6];       // 0x104 provisional: zeroed by 0x004af130's `rep stosd` (todo);
                                 //   0x004b09f0 (todo) compares +0x10c/+0x110 against the current
                                 //   0x00499f50 record to set dirty_0fc
    uint32_t field_11c;          // 0x11c provisional: zeroed by 0x004af130 (todo); never freed, so a
                                 //   plain field rather than a block
    void* block_120[6];          // 0x120 confirmed: 0x004b00a0 (r, decl Block120..Block134) | six
                                 //   heap blocks, each freed
    uint32_t field_138;          // 0x138 provisional: 0x004b01e0 (todo) stores its arg1
};
#pragma pack(pop)

static_assert(offsetof(CReflectedScene, vtable) == 0x0, "CReflectedScene::vtable");
static_assert(offsetof(CReflectedScene, owner_004) == 0x4, "CReflectedScene::owner_004");
static_assert(offsetof(CReflectedScene, flag_008) == 0x8, "CReflectedScene::flag_008");
static_assert(offsetof(CReflectedScene, tex_00c) == 0xc, "CReflectedScene::tex_00c");
static_assert(offsetof(CReflectedScene, iface_010) == 0x10, "CReflectedScene::iface_010");
static_assert(offsetof(CReflectedScene, iface_014) == 0x14, "CReflectedScene::iface_014");
static_assert(offsetof(CReflectedScene, view_018) == 0x18, "CReflectedScene::view_018");
static_assert(offsetof(CReflectedScene, tex_030) == 0x30, "CReflectedScene::tex_030");
static_assert(offsetof(CReflectedScene, iface_034) == 0x34, "CReflectedScene::iface_034");
static_assert(offsetof(CReflectedScene, iface_038) == 0x38, "CReflectedScene::iface_038");
static_assert(offsetof(CReflectedScene, view_03c) == 0x3c, "CReflectedScene::view_03c");
static_assert(offsetof(CReflectedScene, flag_054) == 0x54, "CReflectedScene::flag_054");
static_assert(offsetof(CReflectedScene, node_058) == 0x58, "CReflectedScene::node_058");
static_assert(offsetof(CReflectedScene, field_05c) == 0x5c, "CReflectedScene::field_05c");
static_assert(offsetof(CReflectedScene, field_060) == 0x60, "CReflectedScene::field_060");
static_assert(offsetof(CReflectedScene, mode_064) == 0x64, "CReflectedScene::mode_064");
static_assert(offsetof(CReflectedScene, flags_068) == 0x68, "CReflectedScene::flags_068");
static_assert(offsetof(CReflectedScene, field_06c) == 0x6c, "CReflectedScene::field_06c");
static_assert(offsetof(CReflectedScene, buf_070) == 0x70, "CReflectedScene::buf_070");
static_assert(offsetof(CReflectedScene, buf_0b0) == 0xb0, "CReflectedScene::buf_0b0");
static_assert(offsetof(CReflectedScene, node_0f0) == 0xf0, "CReflectedScene::node_0f0");
static_assert(offsetof(CReflectedScene, count_0f4) == 0xf4, "CReflectedScene::count_0f4");
static_assert(offsetof(CReflectedScene, count_0f8) == 0xf8, "CReflectedScene::count_0f8");
static_assert(offsetof(CReflectedScene, dirty_0fc) == 0xfc, "CReflectedScene::dirty_0fc");
static_assert(offsetof(CReflectedScene, block_100) == 0x100, "CReflectedScene::block_100");
static_assert(offsetof(CReflectedScene, cache_104) == 0x104, "CReflectedScene::cache_104");
static_assert(offsetof(CReflectedScene, field_11c) == 0x11c, "CReflectedScene::field_11c");
static_assert(offsetof(CReflectedScene, block_120) == 0x120, "CReflectedScene::block_120");
static_assert(offsetof(CReflectedScene, field_138) == 0x138, "CReflectedScene::field_138");
static_assert(sizeof(CReflectedScene) == 0x13c, "sizeof CReflectedScene");

#endif  // GP4_TYPES_CREFLECTEDSCENE_H
