// RenderTextureManager: shared type, adopted 2026-12-19 by the desktop (laptop sessions 32-36 re-adoption) from the laptop's proposal include/gp4/types/proposed/RenderTextureManager.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop session 32).
// Root class (no base: the constructor stores the vtable itself at +0x0; single-slot vtable 0x005f05f0 =
// one deleting destructor).
// The "Render texture manager" object: the memory-section tag 0x0064a02c pushed to 0x0046b080 wraps exactly
// the `push 0x114` HeapAlloc (0x00495c53) and the `call 0x0045df90` in 0x00495c30 (todo), the way the
// "CReflectedScene" tag wraps that class's allocation in 0x00495f00 (CReflectedScene.h precedent). The
// result is stored in the global 0x00a51f9c (which GP4PP's Assets.cpp dereferences as a "valid dynamic
// address", no name). The constructor's argument is the device-state manager (Class_005f04b8, the object
// in the global 0x00a4dc28): its +0x8 is the IDirect3DDevice8 used for GetBackBuffer, its +0x4 the ecx of
// the per-record calls in the destructor.
//   constructor          0x0045df90 accepted (ret 4): +0x4 = the manager argument; +0x8 = 0; +0xc =
//                        HeapAlloc(0xe0); +0x10 = 1; +0x14 = HeapAlloc(+0x10 << 5); +0x18 = +0x1c = 0;
//                        +0x40 = -1; +0x104 = 1; +0x108/+0x10c = the backbuffer size >> 5 through
//                        GetBackBuffer/GetDesc/Release (0x14/0x0f, i.e. 640x480 / 32, when it fails);
//                        +0x110 = HeapAlloc(+0x108 * +0x10c), zeroed (rep stosd/stosb)
//   deleting destructor  0x0045e0a0 accepted (the slot): while +0x8 is not zero, decrements it and hands
//                        record +0x18 of the +0xc block's 0x1c-byte entries to 0x00451220 (accepted,
//                        ecx = the manager's +0x4); then frees +0xc, +0x14 and +0x110; HeapFree on bit 0
// A tile grid over the backbuffer (one byte per 32x32 tile) with a record pool and a small table: the
// book-keeping side of rendering to textures.
// Name: RenderTextureManager (medium), the section-tag rule of CReflectedScene; the class kind row is in
// docs/names/classes.in.tsv. Evidence: tools/laptop_class_scan.py V0x005f05f0 --vtable 0x005f05f0
// (build/types/classes/) plus the disassembly above.
//
// Size 0x114: `push 0x114` (HeapAlloc) at 0x00495c53 before `call 0x0045df90`; the last field ends at +0x114.
//
// VTABLE: GP4 0x005f05f0 (1 slot). 0 0x0045e0a0 (accepted, scalar deleting destructor).
// SIZE 0x114
#ifndef GP4_TYPES_RENDERTEXTUREMANAGER_H
#define GP4_TYPES_RENDERTEXTUREMANAGER_H

#include <stddef.h>
#include <stdint.h>

#include "Class_005f04b8.h"

#pragma pack(push, 1)
struct RenderTextureManager {
    const void* vtable;          // 0x000 confirmed: 0x0045df90 (w), 0x0045e0a0 (w) | vtable 0x005f05f0
    Class_005f04b8* manager_004; // 0x004 confirmed: 0x0045df90 (rw), 0x0045e0a0 (r) | the constructor's argument, the
                                 //   device-state manager at 0x00a4dc28; +0x8 is the IDirect3DDevice8,
                                 //   +0x4 the ecx of the destructor's record calls
    uint32_t count_008;          // 0x008 confirmed: 0x0045df90 (w), 0x0045e0a0 (rw) | live entries in
                                 //   records_00c; cleared by the constructor
    void* records_00c;           // 0x00c confirmed: 0x0045df90 (w), 0x0045e0a0 (r) | HeapAlloc(0xe0):
                                 //   eight 0x1c-byte records; the destructor hands each record's +0x18
                                 //   to 0x00451220 (accepted)
    uint32_t cap_010;            // 0x010 confirmed: 0x0045df90 (rw) | entries of block_014
                                 //   (block_014 = cap_010 * 0x20 bytes)
    void* block_014;             // 0x014 confirmed: 0x0045df90 (w), 0x0045e0a0 (r)
                                 //   HeapAlloc(cap_010 << 5)
    uint32_t field_018;          // 0x018 confirmed: 0x0045df90 (w) | cleared by the constructor
    uint32_t field_01c;          // 0x01c confirmed: 0x0045df90 (w) | cleared by the constructor
    uint8_t pad_020[0x20];
    int32_t field_040;           // 0x040 confirmed: 0x0045df90 (w) | set to -1 by the constructor
    uint8_t pad_044[0xc0];
    uint8_t flag_104;            // 0x104 confirmed: 0x0045df90 (w) | set to 1 by the constructor
    uint8_t pad_105[0x3];
    uint32_t tilesX_108;         // 0x108 confirmed: 0x0045df90 (rw) | backbuffer width >> 5
                                 //   (0x14 = 20 when GetBackBuffer fails)
    uint32_t tilesY_10c;         // 0x10c confirmed: 0x0045df90 (rw) | backbuffer height >> 5
                                 //   (0x0f = 15 on failure)
    uint8_t* cells_110;          // 0x110 confirmed: 0x0045df90 (w), 0x0045e0a0 (r)
                                 //   HeapAlloc(tilesX_108 * tilesY_10c), zeroed: one byte per 32x32 tile
};
#pragma pack(pop)

static_assert(offsetof(RenderTextureManager, vtable) == 0x0, "RenderTextureManager::vtable");
static_assert(offsetof(RenderTextureManager, manager_004) == 0x4, "RenderTextureManager::manager_004");
static_assert(offsetof(RenderTextureManager, count_008) == 0x8, "RenderTextureManager::count_008");
static_assert(offsetof(RenderTextureManager, records_00c) == 0xc, "RenderTextureManager::records_00c");
static_assert(offsetof(RenderTextureManager, cap_010) == 0x10, "RenderTextureManager::cap_010");
static_assert(offsetof(RenderTextureManager, block_014) == 0x14, "RenderTextureManager::block_014");
static_assert(offsetof(RenderTextureManager, field_018) == 0x18, "RenderTextureManager::field_018");
static_assert(offsetof(RenderTextureManager, field_01c) == 0x1c, "RenderTextureManager::field_01c");
static_assert(offsetof(RenderTextureManager, field_040) == 0x40, "RenderTextureManager::field_040");
static_assert(offsetof(RenderTextureManager, flag_104) == 0x104, "RenderTextureManager::flag_104");
static_assert(offsetof(RenderTextureManager, tilesX_108) == 0x108, "RenderTextureManager::tilesX_108");
static_assert(offsetof(RenderTextureManager, tilesY_10c) == 0x10c, "RenderTextureManager::tilesY_10c");
static_assert(offsetof(RenderTextureManager, cells_110) == 0x110, "RenderTextureManager::cells_110");
static_assert(sizeof(RenderTextureManager) == 0x114, "sizeof RenderTextureManager");

#endif  // GP4_TYPES_RENDERTEXTUREMANAGER_H
