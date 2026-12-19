// Class_005f0584: shared type, adopted 2026-12-19 by the desktop (laptop sessions 32-36 re-adoption) from the laptop's proposal include/gp4/types/proposed/Class_005f0584.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop session 32).
// Root class (no base: the constructor stores the vtable itself at +0x0; single-slot vtable 0x005f0584 =
// one deleting destructor).
// The head of an intrusive chain with a constructor argument: the destructors walk +0x4 freeing each
// node and advance through the node's +0x68 until null. Its code sits among the script-reader methods
// 0x0045axxx (the parser object of the scene loader's +0x21c); no construction site is known (no call
// or push reaches either constructor and no function stores the vtable elsewhere — dead code or fully
// inlined member construction).
//   constructor          0x00459990 accepted (ret 4): +0xc = the argument; +0x4 = +0x8 = 0
//   destructor body      0x00459a00 accepted: stores the vtable, walks and frees the +0x4 chain
//   deleting destructor  0x004599b0 accepted (the slot): the same walk, then HeapFree on bit 0
// Name: none (no string; AGENTS.md rule 8). Evidence: tools/laptop_class_scan.py V0x005f0584 --vtable
// 0x005f0584 (build/types/classes/).
//
// Size: at least 0x10 (the constructor's farthest store is +0xc). No allocation site exists to bound it.
//
// VTABLE: GP4 0x005f0584 (1 slot). 0 0x004599b0 (accepted, scalar deleting destructor).
#ifndef GP4_TYPES_CLASS_005F0584_H
#define GP4_TYPES_CLASS_005F0584_H

#include <stddef.h>
#include <stdint.h>

#pragma pack(push, 1)
struct Class_005f0584 {
    const void* vtable;     // 0x000 confirmed: 0x00459990 (w), 0x004599b0 (w), 0x00459a00 (w)
                            //   vtable 0x005f0584
    void* head_04;          // 0x004 confirmed: 0x00459990 (w), 0x004599b0 (rw), 0x00459a00 (rw)
                            //   cleared by the constructor; the destructors free each node and
                            //   advance through the node's +0x68
    uint32_t field_08;      // 0x008 confirmed: 0x00459990 (w) | cleared by the constructor
    uint32_t arg_0c;        // 0x00c confirmed: 0x00459990 (w) | the constructor's stack argument
};
#pragma pack(pop)

static_assert(offsetof(Class_005f0584, vtable) == 0x0, "Class_005f0584::vtable");
static_assert(offsetof(Class_005f0584, head_04) == 0x4, "Class_005f0584::head_04");
static_assert(offsetof(Class_005f0584, field_08) == 0x8, "Class_005f0584::field_08");
static_assert(offsetof(Class_005f0584, arg_0c) == 0xc, "Class_005f0584::arg_0c");

#endif  // GP4_TYPES_CLASS_005F0584_H
