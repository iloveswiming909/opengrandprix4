// Class_005f04b8: shared type, adopted 2026-12-19 by the desktop (laptop sessions 32-36 re-adoption) from the laptop's proposal include/gp4/types/proposed/Class_005f04b8.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop session 31).
// Root class (no base: the constructor stores the vtable itself at +0x0; single-slot vtable 0x005f04b8 =
// the deleting destructor). The renderer's device-state manager: the object created at the top of
// D3D_Init() (0x00498220, todo; `push 0x2ba0` HeapAlloc, constructor arg = the IDirect3DDevice8 at
// 0x00a6c0fc), stored in the global 0x00a4dc28 (~53 referencing functions), deleted through slot 0 by
// 0x00497d10 (D3D_GameToMenuUnInit, todo). Its methods queue render-state and texture-stage-state writes
// into pending lists and replay them through the device; the ledger already names its accepted methods
// DeviceQueueRenderState / DeviceGetRenderState / DeviceDiagnosticsDump.
//   constructor          0x0044a310 deferred (ret 4): +0x8 = arg1 (the device, the 0x00a6c0fc object);
//                        calls device->GetDirect3D (vt+0x18) into +0xc; allocates the +0x4 member
//                        (HeapAlloc 0xbb0, constructor 0x0044ed00 of Class_005f0504); zeroes the eight
//                        lightEnabled_534 slots calling device->LightEnable(i, 0) (vt+0xb8); allocates
//                        queueBlock_24b0 (0x16000 bytes) and queueIndex_24b4 (cap_24ac * 4); then runs the
//                        state reset 0x0044acb0 (todo) under a "CONSTRUCTOR" scope tag (0x0044d190, the
//                        DeviceDiagnosticsDump logger)
//   destructor body      0x0044a5b0 todo: replays every pending state write through the device
//                        (SetRenderState vt+0xc8, SetTexture vt+0xf4, SetTextureStageState vt+0xfc,
//                        SetMaterial vt+0xa8, SetRenderTarget(0,0) vt+0x7c), unlinks node_2ac8 through
//                        handles_004 (0x0044f350), runs 0x0044acb0 + 0x0044cc80 + member methods
//                        0x00450ff0 / 0x0045ebc0, deletes handles_004 through its slot 0, releases
//                        d3d_00c (IUnknown::Release, vt+8) and frees both queue blocks
//   deleting destructor  0x0044a4c0 todo (slot 0): runs 0x0044a5b0, HeapFree(this) on bit 0; ret 4
//   method               0x0044acb0 todo: the state reset: stateFlags_434 = 0x80, stateSlot_574 = 0xff,
//                        tssFlags_1278 = 0x80, tssSlot_1378 = -1, both counts = 0, textureFlags_1f9c =
//                        0x80, materialDirty_1fac = 0x80, field_1fd0/1fd4/24a0 = 0, field_1fc0[4] = -1
//   method               0x0044ad60 todo (ret 4): the flush: walks statePending_674 and tssPending_1778,
//                        issues the device calls for the changed entries, clears the lists and ends in
//                        device->EndScene (vt+0x88) when flag_24a4 / the argument ask
//   method               0x0044cc80 todo: the defaults pass: clears stageTexture_1f7c / textureFlags_1f9c
//                        and queues the stock render-state set through DeviceQueueRenderState 0x0044d290
//                        (indices 0x07,0x0e,0x0f,0x17,0x1a..0x1d,0x28,0x34,0x80..0x88,0x8e,0x97,0x98,
//                        0xa7, 0x2f, 0x89 ...) and the stock stage-state set through 0x0044d310
//   method               0x0044c970 accepted: flag_24b9 = 1        0x0044c980 accepted: flag_24b9 = 0
//   method               0x0044cad0 accepted: stores viewport_01c and calls device->SetViewport (vt+0xa0)
//   method               0x0044cb20 accepted: forwards six stack args to device->Clear (vt+0x90)
//   method               0x0044d280 accepted: device->ResourceManagerDiscardBytes(0)
//   method               0x0044cfd0 accepted: the 4-dword setter writing field_55c..field_568
//   method               0x0044d290 accepted = DeviceQueueRenderState;  0x0044d3b0 accepted =
//                        DeviceGetRenderState;  0x0044d310 todo = the texture-stage-state queue twin;
//                        0x0044d3f0 accepted = its lookup twin
//   method               0x0044d440 accepted = D3DStateCache_Flush (regs): replays statePending_674 and
//                        tssPending_1778 through the device, clears both lists and the dirty flags
//   method               0x0044d190 provisional DeviceDiagnosticsDump: the scope-tag logger the
//                        constructor/destructor wrap themselves in ("CONSTRUCTOR"/"DESTRUCTOR")
// Name: none (no string, no community entry; AGENTS.md rule 8). The per-file names in accepted code
// (g_Renderer, Manager_0046e000, Handles04) are only worker placeholders.
// Evidence: tools/laptop_class_scan.py V0x005f04b8 --vtable 0x005f04b8 (0 field rows: the extractor ties
// fields only to vtable-stamping methods, and every stamper here is open) plus the disassembly and the
// accepted uses above; `confirmed` marks cite those accepted files by hand (tools/laptop_class_status.py
// prints them provisional if re-run — the known extractor gap).
//
// Size 0x2ba0: `push 0x2ba0` at 0x00498251 (HeapAlloc) and at 0x005b508d (through 0x00446a40, the other
// creation path, stored in 0x00b2e810); the farthest field is node_2ac8.
//
// VTABLE: GP4 0x005f04b8 (1 slot). 0 0x0044a4c0 (todo, deleting destructor).
// SIZE 0x2ba0
#ifndef GP4_TYPES_CLASS_005F04B8_H
#define GP4_TYPES_CLASS_005F04B8_H

#include <stddef.h>
#include <stdint.h>

#include <gp4/d3d8.h>

#include "Class_005f04b8_members.h"

struct Class_005f0504;

#pragma pack(push, 1)
struct Class_005f04b8 {
    const void* vtable;                     // 0x000 provisional: 0x0044a310 (deferred, w) and 0x0044a5b0
                                            //   (todo, w) | vtable 0x005f04b8
    Class_005f0504* handles_004;            // 0x004 confirmed: 0x0045e740 (r), 0x0046e000 (r), 0x004c86d0 (r)
                                            //   Handles04) | the handle/file manager, HeapAlloc 0xbb0 +
                                            //   ctor 0x0044ed00 in 0x0044a310; unlinks node_2ac8 and the
                                            //   CReflectedScene list nodes through 0x0044f350; deleted
                                            //   through slot 0 in the destructor
    IDirect3DDevice8* device_008;           // 0x008 confirmed: 0x0044cad0 (r), 0x0044cb20 (r), 0x0044d280 (r), 0x0044d440 (r) +1
                                            //   Device08), 0x0044d440 (r, Device), 0x004c86d0 (r,
                                            //   Device08), 0x00495ee0 (r, Sub), 0x00488c60 (r, Device) |
                                            //   ctor arg1, the 0x00a6c0fc object; spec
                                            //   com=IDirect3DDevice8
    IDirect3D8* d3d_00c;                    // 0x00c provisional: device->GetDirect3D (vt+0x18) writes it in
                                            //   0x0044a310 (deferred); released through vt+8 in 0x0044a5b0
                                            //   (todo)
    uint32_t field_010;                     // 0x010 provisional: 1 from 0x0044a310 (deferred)
    uint32_t field_014;                     // 0x014 provisional: 0x40 from 0x0044a310 (deferred)
    uint32_t field_018;                     // 0x018 provisional: 0 from 0x0044a310 (deferred)
    D3DVIEWPORT8 viewport_01c;              // 0x01c confirmed: 0x0044cb00 (r), 0x0045e740 (r) | the cached
                                            //   viewport; applied by device->SetViewport
    int32_t stateCurrent_034[0x100];        // 0x034 confirmed: 0x0044cb50 (r), 0x0044d290 (r), 0x0044d3b0 (r), 0x0044d440 (rw) +2; also another width: 0x0045e740 (a), 0x004c86d0 (ar)
                                            //   Table34), 0x0044d440 (rw, StateValue) | the applied value
                                            //   per D3DRENDERSTATETYPE
    int8_t stateFlags_434[0x100];           // 0x434 confirmed: 0x0044cb50 (r), 0x0044d440 (rw); multi-field: variable index by 0x0044d290 (int8_t[0x140] at +0x434); multi-field: variable index by 0x0044d3b0 (int8_t[0x140] at +0x434)
                                            //   Flags434), 0x0044d440 (rw, StateFlags) | <0 = unknown;
                                            //   0x0044acb0 (todo) fills 0x80; the accepted per-file arrays
                                            //   declared 0x140 but only 0x100 bytes are touched
    uint32_t lightEnabled_534[8];           // 0x534 provisional: no accepted use or declaration | per-light
                                            //   enabled state, 8 slots (0x0044a310's LightEnable(i,0)
                                            //   loop; count provisional)
    uint32_t field_554;                     // 0x554 provisional: 3 from 0x0044a310 (deferred)
    uint8_t pad_558[1];
    uint8_t stageCount_559;                 // 0x559 provisional: the texture-stage count bounding
                                            //   0x0044cc80's reset loop (todo)
    uint8_t pad_55a[2];
    uint32_t field_55c;                     // 0x55c confirmed: 0x0044cfd0 (w); multi-field: variable index by 0x0044d290 (int8_t[0x140] at +0x434); multi-field: variable index by 0x0044d3b0 (int8_t[0x140] at +0x434) | 2 from
                                            //   0x0044a310; the stage-state 0x11 default 0x0044cc80
                                            //   (todo) queues
    uint32_t field_560;                     // 0x560 confirmed: 0x0044cfd0 (w); multi-field: variable index by 0x0044d290 (int8_t[0x140] at +0x434); multi-field: variable index by 0x0044d3b0 (int8_t[0x140] at +0x434) | 2 from
                                            //   0x0044a310; the stage-state 0x10 default 0x0044cc80
                                            //   (todo) queues
    uint32_t field_564;                     // 0x564 confirmed: 0x0044cfd0 (w); multi-field: variable index by 0x0044d290 (int8_t[0x140] at +0x434); multi-field: variable index by 0x0044d3b0 (int8_t[0x140] at +0x434) | 1 from
                                            //   0x0044a310 (deferred)
    uint32_t field_568;                     // 0x568 confirmed: 0x0044cfd0 (w); multi-field: variable index by 0x0044d290 (int8_t[0x140] at +0x434); multi-field: variable index by 0x0044d3b0 (int8_t[0x140] at +0x434) | 1 from
                                            //   0x0044a310 (deferred)
    uint8_t pad_56c[4];
    int32_t field_570;                      // 0x570 provisional: -1 from 0x0044a310 (deferred)
    uint8_t stateSlot_574[0x100];           // 0x574 confirmed: 0x0044cb50 (rw), 0x0044d290 (rw), 0x0044d3b0 (r), 0x0044d440 (w)
                                            //   Slot574), 0x0044d440 (w, StateSeen) | state ->
                                            //   pending-record index, 0xff = none; 0x0044acb0 (todo)
                                            //   fills 0xff
    PendingRenderState_005f04b8 statePending_674[0x100]; // 0x674 confirmed: 0x0044d290 (r), 0x0044d3b0 (r), 0x0044d440 (a)
                                            //   0x0044d3b0 (r, Entries674), 0x0044d440 (r, StateQueue) |
                                            //   the queued SetRenderState list
    uint8_t statePendingCount_e74;          // 0xe74 confirmed: 0x0044d290 (rw), 0x0044d440 (rw)
                                            //   StateQueued) | its length
    uint8_t pad_e75[3];
    int32_t tssCurrent_e78[0x100];          // 0xe78 confirmed: 0x0044d310 (r), 0x0044d3f0 (r), 0x0044d440 (rw)
                                            //   StageValue) | the applied value per stage*0x20 + type
    int8_t tssFlags_1278[0x100];            // 0x1278 confirmed: 0x0044d310 (r), 0x0044d3f0 (r), 0x0044d440 (rw)
                                            //   StageFlags) | <0 = unknown; 0x0044acb0 (todo) fills 0x80
    int32_t tssSlot_1378[0x100];            // 0x1378 confirmed: 0x0044d310 (rw), 0x0044d3f0 (r), 0x0044d440 (w)
                                            //   StageSlot) | index -> pending record, -1 = none;
                                            //   0x0044acb0 (todo) fills -1
    PendingStageState_005f04b8 tssPending_1778[0x100]; // 0x1778 confirmed: 0x0044d310 (r), 0x0044d3f0 (r), 0x0044d440 (a)
                                            //   0x0044d440 (r, StageQueue) | the queued
                                            //   SetTextureStageState list
    uint8_t tssPendingCount_1f78;           // 0x1f78 confirmed: 0x0044d310 (rw), 0x0044d440 (rw) | its length
    uint8_t pad_1f79[3];
    IDirect3DBaseTexture8* stageTexture_1f7c[8]; // 0x1f7c confirmed: 0x0044d440 (r) | the bound
                                            //   texture per stage, passed to device->SetTexture (vt+0xf4)
    int8_t textureFlags_1f9c[8];            // 0x1f9c confirmed: 0x0044d440 (rw) | per-stage
                                            //   dirty flag; 0x0044acb0 fills 0x80, 0x0044cc80 rewrites
                                            //   (all todo)
    uint8_t texturesDirty_1fa4;             // 0x1fa4 confirmed: 0x0044d440 (rw) | gates the
                                            //   stageTexture_1f7c pass
    uint8_t pad_1fa5[3];
    const D3DMATERIAL8* material_1fa8;      // 0x1fa8 confirmed: 0x0044d440 (r) | the material
                                            //   pointer passed to device->SetMaterial (vt+0xa8)
    int8_t materialDirty_1fac;              // 0x1fac confirmed: 0x0044d440 (rw) | <0 or &1
                                            //   gates the SetMaterial; 0x0044acb0 (todo) sets 0x80
    uint8_t pad_1fad[3];
    uint32_t field_1fb0[4];                 // 0x1fb0 provisional: zeroed by 0x0044acb0 (todo)
    int32_t field_1fc0[4];                  // 0x1fc0 provisional: -1 by 0x0044acb0 (todo)
    uint32_t field_1fd0;                    // 0x1fd0 provisional: 0 by 0x0044acb0 (todo)
    uint32_t field_1fd4;                    // 0x1fd4 provisional: 0 by 0x0044acb0 (todo)
    uint8_t pad_1fd8[0x100];
    uint8_t lightCached_20d8;               // 0x20d8 provisional: no accepted use or declaration
                                            //   (rw, LightCached20d8) | light0_20e0 is in sync with the
                                            //   device
    uint8_t pad_20d9[7];
    D3DLIGHT8 light0_20e0;                  // 0x20e0 provisional: no accepted use or declaration
                                            //   copy) | the cached light 0
    uint8_t pad_2148[0x358];
    uint32_t field_24a0;                    // 0x24a0 provisional: 0 by 0x0044acb0 (todo)
    uint8_t flag_24a4;                      // 0x24a4 provisional: gates 0x0044ad60's flush (todo); 0 by
                                            //   0x0044a310
    uint8_t pad_24a5[3];
    uint32_t field_24a8;                    // 0x24a8 provisional: 0 by 0x0044a310 and the end of
                                            //   0x0044ad60's flush (todo)
    uint32_t queueCap_24ac;                 // 0x24ac provisional: 0x400 from 0x0044a310 (deferred);
                                            //   queueIndex_24b4's capacity (queueBlock_24b0's 0x16000 =
                                            //   0x400 * 0x58 records)
    void* queueBlock_24b0;                  // 0x24b0 provisional: HeapAlloc 0x16000 in 0x0044a310, freed in
                                            //   0x0044a5b0 (both open)
    uint32_t* queueIndex_24b4;              // 0x24b4 provisional: HeapAlloc/ReAlloc of queueCap_24ac * 4
                                            //   in 0x0044a310, freed in 0x0044a5b0 (both open)
    uint8_t flag_24b8;                      // 0x24b8 provisional: set to 1 at the end of 0x0044ad60's
                                            //   flush (todo); 0 by 0x0044a310
    uint8_t flag_24b9;                      // 0x24b9 confirmed: 0x0044c970 (w), 0x0044c980 (w)
                                            //   (w, Flag24b9 = 0), 0x0045e740 (r through a child
                                            //   pointer)
    uint8_t flag_24ba;                      // 0x24ba provisional: cleared at the end of 0x0044ad60 (todo)
    uint8_t pad_24bb[1];
    int32_t field_24bc;                     // 0x24bc provisional: -1 from 0x0044a310 (deferred)
    uint32_t field_24c0;                    // 0x24c0 provisional: 0 from 0x0044a310 (deferred)
    uint8_t pad_24c4[0x600];
    uint8_t flag_2ac4;                      // 0x2ac4 provisional: 0 by 0x0044a310 (deferred)
    uint8_t flag_2ac5;                      // 0x2ac5 provisional: 0 by 0x0044a310 (deferred)
    uint8_t pad_2ac6[2];
    uint32_t node_2ac8;                     // 0x2ac8 provisional: this object's handle in handles_004's
                                            //   list; non-null makes 0x0044a5b0 (todo) unlink it through
                                            //   0x0044f350(handles_004, &node_2ac8); 0 by 0x0044a310
    uint8_t pad_2acc[0xd4];
};
#pragma pack(pop)

static_assert(offsetof(Class_005f04b8, vtable) == 0x0, "Class_005f04b8::vtable");
static_assert(offsetof(Class_005f04b8, handles_004) == 0x4, "Class_005f04b8::handles_004");
static_assert(offsetof(Class_005f04b8, device_008) == 0x8, "Class_005f04b8::device_008");
static_assert(offsetof(Class_005f04b8, d3d_00c) == 0xc, "Class_005f04b8::d3d_00c");
static_assert(offsetof(Class_005f04b8, field_010) == 0x10, "Class_005f04b8::field_010");
static_assert(offsetof(Class_005f04b8, field_014) == 0x14, "Class_005f04b8::field_014");
static_assert(offsetof(Class_005f04b8, field_018) == 0x18, "Class_005f04b8::field_018");
static_assert(offsetof(Class_005f04b8, viewport_01c) == 0x1c, "Class_005f04b8::viewport_01c");
static_assert(offsetof(Class_005f04b8, stateCurrent_034) == 0x34, "Class_005f04b8::stateCurrent_034");
static_assert(offsetof(Class_005f04b8, stateFlags_434) == 0x434, "Class_005f04b8::stateFlags_434");
static_assert(offsetof(Class_005f04b8, lightEnabled_534) == 0x534, "Class_005f04b8::lightEnabled_534");
static_assert(offsetof(Class_005f04b8, field_554) == 0x554, "Class_005f04b8::field_554");
static_assert(offsetof(Class_005f04b8, stageCount_559) == 0x559, "Class_005f04b8::stageCount_559");
static_assert(offsetof(Class_005f04b8, field_55c) == 0x55c, "Class_005f04b8::field_55c");
static_assert(offsetof(Class_005f04b8, field_560) == 0x560, "Class_005f04b8::field_560");
static_assert(offsetof(Class_005f04b8, field_564) == 0x564, "Class_005f04b8::field_564");
static_assert(offsetof(Class_005f04b8, field_568) == 0x568, "Class_005f04b8::field_568");
static_assert(offsetof(Class_005f04b8, field_570) == 0x570, "Class_005f04b8::field_570");
static_assert(offsetof(Class_005f04b8, stateSlot_574) == 0x574, "Class_005f04b8::stateSlot_574");
static_assert(offsetof(Class_005f04b8, statePending_674) == 0x674, "Class_005f04b8::statePending_674");
static_assert(offsetof(Class_005f04b8, statePendingCount_e74) == 0xe74, "Class_005f04b8::statePendingCount_e74");
static_assert(offsetof(Class_005f04b8, tssCurrent_e78) == 0xe78, "Class_005f04b8::tssCurrent_e78");
static_assert(offsetof(Class_005f04b8, tssFlags_1278) == 0x1278, "Class_005f04b8::tssFlags_1278");
static_assert(offsetof(Class_005f04b8, tssSlot_1378) == 0x1378, "Class_005f04b8::tssSlot_1378");
static_assert(offsetof(Class_005f04b8, tssPending_1778) == 0x1778, "Class_005f04b8::tssPending_1778");
static_assert(offsetof(Class_005f04b8, tssPendingCount_1f78) == 0x1f78, "Class_005f04b8::tssPendingCount_1f78");
static_assert(offsetof(Class_005f04b8, stageTexture_1f7c) == 0x1f7c, "Class_005f04b8::stageTexture_1f7c");
static_assert(offsetof(Class_005f04b8, textureFlags_1f9c) == 0x1f9c, "Class_005f04b8::textureFlags_1f9c");
static_assert(offsetof(Class_005f04b8, texturesDirty_1fa4) == 0x1fa4, "Class_005f04b8::texturesDirty_1fa4");
static_assert(offsetof(Class_005f04b8, material_1fa8) == 0x1fa8, "Class_005f04b8::material_1fa8");
static_assert(offsetof(Class_005f04b8, materialDirty_1fac) == 0x1fac, "Class_005f04b8::materialDirty_1fac");
static_assert(offsetof(Class_005f04b8, field_1fb0) == 0x1fb0, "Class_005f04b8::field_1fb0");
static_assert(offsetof(Class_005f04b8, field_1fc0) == 0x1fc0, "Class_005f04b8::field_1fc0");
static_assert(offsetof(Class_005f04b8, field_1fd0) == 0x1fd0, "Class_005f04b8::field_1fd0");
static_assert(offsetof(Class_005f04b8, field_1fd4) == 0x1fd4, "Class_005f04b8::field_1fd4");
static_assert(offsetof(Class_005f04b8, lightCached_20d8) == 0x20d8, "Class_005f04b8::lightCached_20d8");
static_assert(offsetof(Class_005f04b8, light0_20e0) == 0x20e0, "Class_005f04b8::light0_20e0");
static_assert(offsetof(Class_005f04b8, field_24a0) == 0x24a0, "Class_005f04b8::field_24a0");
static_assert(offsetof(Class_005f04b8, flag_24a4) == 0x24a4, "Class_005f04b8::flag_24a4");
static_assert(offsetof(Class_005f04b8, field_24a8) == 0x24a8, "Class_005f04b8::field_24a8");
static_assert(offsetof(Class_005f04b8, queueCap_24ac) == 0x24ac, "Class_005f04b8::queueCap_24ac");
static_assert(offsetof(Class_005f04b8, queueBlock_24b0) == 0x24b0, "Class_005f04b8::queueBlock_24b0");
static_assert(offsetof(Class_005f04b8, queueIndex_24b4) == 0x24b4, "Class_005f04b8::queueIndex_24b4");
static_assert(offsetof(Class_005f04b8, flag_24b8) == 0x24b8, "Class_005f04b8::flag_24b8");
static_assert(offsetof(Class_005f04b8, flag_24b9) == 0x24b9, "Class_005f04b8::flag_24b9");
static_assert(offsetof(Class_005f04b8, flag_24ba) == 0x24ba, "Class_005f04b8::flag_24ba");
static_assert(offsetof(Class_005f04b8, field_24bc) == 0x24bc, "Class_005f04b8::field_24bc");
static_assert(offsetof(Class_005f04b8, field_24c0) == 0x24c0, "Class_005f04b8::field_24c0");
static_assert(offsetof(Class_005f04b8, flag_2ac4) == 0x2ac4, "Class_005f04b8::flag_2ac4");
static_assert(offsetof(Class_005f04b8, flag_2ac5) == 0x2ac5, "Class_005f04b8::flag_2ac5");
static_assert(offsetof(Class_005f04b8, node_2ac8) == 0x2ac8, "Class_005f04b8::node_2ac8");
static_assert(sizeof(Class_005f04b8) == 0x2ba0, "sizeof Class_005f04b8");

#endif  // GP4_TYPES_CLASS_005F04B8_H
