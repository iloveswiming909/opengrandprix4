// Class_005f05bc: shared type, adopted 2026-12-19 by the desktop (laptop sessions 32-36 re-adoption) from the laptop's proposal include/gp4/types/proposed/Class_005f05bc.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop session 32).
// Root class (no base: the constructor stores the vtable itself at +0x0; single-slot vtable 0x005f05bc =
// one vector/scalar deleting destructor).
// A view element of the array the owner object keeps at +0x1b4 (count +0x1b0), built by two loaders:
// 0x00455200 (todo) and 0x00456ad0 (todo) both vector-construct it through 0x005dbb2e (ctor 0x0045afb0,
// dtor 0x0045afe0, size 0x34) and then call the accepted method 0x0045afc0 on each element with
// (owner, &owner's +0x1b8 block, index). The +0x1b8 block is seven parallel arrays allocated beside it
// (element strides 0x14, 0x3c, 0x94, 0xc, 0x10, 0x24, 0x88); the accepted 0x0045ad10 writes through them
// at this element's index. A dword bitmap of (count+31)/32 entries sits at the owner's +0x1e4.
//   constructor          0x0045afb0 accepted (ret 0): +0x4 = 0
//   destructor body      0x0045afe0 accepted: stores the vtable, frees the +0x18 pointer when set
//   deleting destructor  0x00455ce0 accepted (the slot): vector path element size 0x34; scalar path calls
//                        0x0045afe0; HeapFree on bit 0
//   method               0x0045afc0 accepted (ret 0xc): +0x4 = owner (arg1), +0x8 = &owner's +0x1b8
//                        array block (arg2), +0xc = the element index (arg3); tail-calls 0x0045ad10
//                        (accepted), which writes this element's slots inside the seven arrays
// Fields +0x10..+0x17 and +0x1c..+0x30 are only reached by open methods (for example 0x0045b4c0, todo).
// Name: none (no string; AGENTS.md rule 8). Evidence: tools/laptop_class_scan.py V0x005f05bc --vtable
// 0x005f05bc (build/types/classes/) plus the loaders' disassembly (fresh extents: their bodies are past
// the frozen ledger's extents, disassembled from GP4.exe directly).
//
// Size 0x34: the element size of the accepted deleting destructor 0x00455ce0 and both loaders'
// vector-constructor arguments agree.
//
// VTABLE: GP4 0x005f05bc (1 slot). 0 0x00455ce0 (accepted, vector/scalar deleting destructor).
// SIZE 0x34
#ifndef GP4_TYPES_CLASS_005F05BC_H
#define GP4_TYPES_CLASS_005F05BC_H

#include <stddef.h>
#include <stdint.h>

#pragma pack(push, 1)
struct Class_005f05bc {
    const void* vtable;     // 0x000 confirmed: 0x00455ce0 (r), 0x0045afb0 (w), 0x0045afe0 (w); also another width: 0x00455ce0 (a) | vtable 0x005f05bc
    void* owner_04;         // 0x004 confirmed: 0x0045afb0 (w), 0x0045afc0 (w) | cleared by the
                            //   constructor; 0x0045afc0 stores the owning object (arg1)
    void* aux_08;           // 0x008 confirmed: 0x0045ad10 (r), 0x0045afc0 (w) | the owner's +0x1b8
                            //   block: seven parallel arrays this element indexes
    uint32_t index_0c;      // 0x00c confirmed: 0x0045ad10 (r), 0x0045afc0 (w) | the element index
                            //   (arg3), used to index the seven arrays
    uint8_t pad_010[0x8];
    void* owned_18;         // 0x018 confirmed: 0x0045ad10 (w), 0x0045afe0 (r) | a heap block freed by the destructor
                            //   body (null-safe)
    uint8_t pad_01c[0x18];
};
#pragma pack(pop)

static_assert(offsetof(Class_005f05bc, vtable) == 0x0, "Class_005f05bc::vtable");
static_assert(offsetof(Class_005f05bc, owner_04) == 0x4, "Class_005f05bc::owner_04");
static_assert(offsetof(Class_005f05bc, aux_08) == 0x8, "Class_005f05bc::aux_08");
static_assert(offsetof(Class_005f05bc, index_0c) == 0xc, "Class_005f05bc::index_0c");
static_assert(offsetof(Class_005f05bc, owned_18) == 0x18, "Class_005f05bc::owned_18");
static_assert(sizeof(Class_005f05bc) == 0x34, "sizeof Class_005f05bc");

#endif  // GP4_TYPES_CLASS_005F05BC_H
