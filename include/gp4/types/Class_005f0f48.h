// Class_005f0f48: shared type, adopted 2026-12-19 by the desktop (laptop sessions 32-36 re-adoption) from the laptop's proposal include/gp4/types/proposed/Class_005f0f48.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop session 32).
// Root class (no base: the constructor stores the vtable itself at +0x0; single-slot vtable 0x005f0f48 =
// one deleting destructor).
// A scoped guard on another object's code byte: the constructor takes a vtable'd target
// ([[0x00b1d3d8]+0x04]+0x238 in both callers), saves the target's +0x70 byte (0x005a9d80) at +0xe and
// clears it (0x005a9d70). The destructor restores the byte and — only when +0x131 is set — runs the
// target's virtual slot+0x74 and then deletes it through slot+0x18(1). The constructor clears +0x131
// when a target is given, so the armed teardown must be requested by a later method (the open
// 0x004d5030 / 0x004d5140, both todo). Both construction sites are stack objects in 0x158-byte frames:
// 0x00509ca0 (todo) and 0x00509d80 (todo) build it at esp+8, call 0x004d5140/0x004d5030 and destruct it.
//   constructor          0x004d4f20 accepted (ret 4): +0x8 = 0; +0x131 = 1; +0x14c = 0; with a target:
//                        +0x131 = 0, +0x14c = target, +0xe = target's saved +0x70, target+0x70 = 0
//   destructor body      0x004d4f80 deferred: restores target+0x70 from +0xe; when +0x131 == 1 calls
//                        [target].slot+0x74() then [target].slot+0x18(1)
//   deleting destructor  0x004d4ec0 accepted (the slot): the same body, HeapFree (0x00446a60) on bit 0
// Name: none (no string; AGENTS.md rule 8). Evidence: tools/laptop_class_scan.py V0x005f0f48 --vtable
// 0x005f0f48 (build/types/classes/) plus the callers' disassembly.
//
// Size 0x150 (inferred): constructed at esp+8 inside `sub esp, 0x158` frames, and the highest field
// reached by accepted code ends at +0x150. No heap allocation site is known.
//
// VTABLE: GP4 0x005f0f48 (1 slot). 0 0x004d4ec0 (accepted, scalar deleting destructor).
// SIZE 0x150
#ifndef GP4_TYPES_CLASS_005F0F48_H
#define GP4_TYPES_CLASS_005F0F48_H

#include <stddef.h>
#include <stdint.h>

#pragma pack(push, 1)
struct Class_005f0f48 {
    const void* vtable;     // 0x000 confirmed: 0x004d4ec0 (w), 0x004d4f20 (w), 0x004d4f80 (w)
                            //   vtable 0x005f0f48
    uint8_t pad_04[0x4];
    uint32_t field_08;      // 0x008 confirmed: 0x004d4f20 (w) | cleared by the constructor
    uint8_t pad_0c[0x2];
    uint8_t code_0e;        // 0x00e confirmed: 0x004d4ec0 (r), 0x004d4f20 (w), 0x004d4f80 (r)
                            //   the target's +0x70 byte saved by the constructor, restored by the
                            //   destructor
    uint8_t pad_0f[0x122];
    uint8_t armed_131;      // 0x131 confirmed: 0x004d4ec0 (r), 0x004d4f20 (w), 0x004d4f80 (r)
                            //   1 by the constructor, 0 when a target is given; when 1 at
                            //   destruction the target's slot+0x74 and slot+0x18(1) run
    uint8_t pad_132[0x1a];
    void* target_14c;       // 0x14c confirmed: 0x004d4ec0 (r), 0x004d4f20 (w), 0x004d4f80 (r)
                            //   the constructor's argument: [[0x00b1d3d8]+0x04]+0x238, a vtable'd
                            //   object whose +0x70 byte the guard saves and restores
};
#pragma pack(pop)

static_assert(offsetof(Class_005f0f48, vtable) == 0x0, "Class_005f0f48::vtable");
static_assert(offsetof(Class_005f0f48, field_08) == 0x8, "Class_005f0f48::field_08");
static_assert(offsetof(Class_005f0f48, code_0e) == 0xe, "Class_005f0f48::code_0e");
static_assert(offsetof(Class_005f0f48, armed_131) == 0x131, "Class_005f0f48::armed_131");
static_assert(offsetof(Class_005f0f48, target_14c) == 0x14c, "Class_005f0f48::target_14c");
static_assert(sizeof(Class_005f0f48) == 0x150, "sizeof Class_005f0f48");

#endif  // GP4_TYPES_CLASS_005F0F48_H
