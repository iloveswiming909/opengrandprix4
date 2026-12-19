// Class_005f0b44: shared type, adopted 2026-12-10 by the desktop (phase 3) from the laptop's proposal include/gp4/types/proposed/Class_005f0b44.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop session 30).
// Root class (no base: the constructor stores the vtable itself at +0x0; single-slot vtable 0x005f0b44 =
// the deleting destructor). A stack-only temporary: its constructor is called exactly once, on the
// CReflectedScene method 0x004b13b0's frame (object at esp+0x20 there), and the frame's SEH funclet
// 0x005ed8b0 tail-jumps to the destructor body 0x004aed10; that body is unlisted code between the
// extents of 0x004aed01 and 0x004aed60 (functions.tsv), reached only from the funclet.
//   constructor          0x004ae740 todo (ret 0x10): +0x4 = arg1 (an owner whose +0x1b0 is the element
//                        count), +0x8 = arg2, +0xc = byte arg3; +0x10 = owner+0x1b0 (forced to 1 when the
//                        byte is set and the count is non-zero); allocates the four arrays at +0x18/+0x1c/
//                        +0x20/+0x24 (count*0x40, count*4, count*1, count*0xc bytes) and fills them through
//                        owner calls (CollisionMesh_QueryPoint 0x00453330, 0x00453630, 0x00453ab0,
//                        0x00457710, 0x00457b80, 0x00457f60 and the excluded matrix helpers 0x0055c3ee,
//                        0x0055ccbb, 0x0055cd4b, 0x0055d884)
//   destructor body      0x004aed10 unlisted (unreached except by the funclet): stores the vtable and
//                        frees the four arrays; the same body is inlined in the deleting destructor
//   deleting destructor  0x004aeca0 accepted (slot 0): as the body, then HeapFree(this) on bit 0; ret 4
//   method               0x004aed60 todo (ret 8): early-outs with emit_028 = 1 when mode_00c; walks the
//                        count, keeps elements whose flags8_020 byte is set, runs 0x00457b80 + 0x00446620
//                        + 0x0055bd51 per element and appends a 12-byte record (item index at +4, float
//                        key at +8) to items12_024, then qsorts items12_024 by key descending
//                        (CRT qsort 0x005daeba, comparator 0x004aa920 accepted)
//   method               0x004aee80 todo (ret 4): when mode_00c and emit_028 are set, walks the owner's
//                        +0x1b0/+0x1b4 record table (+0x4c/+0x8c fields) and issues virtual calls —
//                        the draw pass for the collected records; uses items64_018 and items12_024
// Name: none (no string; AGENTS.md rule 8). The class exists only inside CReflectedScene::0x004b13b0.
// Evidence: tools/laptop_class_scan.py V0x005f0b44 --vtable 0x005f0b44 --method 0x004aed60 --method 0x004aee80.
//
// Size 0x2c: the farthest field is emit_028 at +0x28 and the object is the stack slot used in 0x004b13b0
// (esp+0x20..+0x48); its accepted destructor's spec instance is ptr[0x30] rounded up.
//
// VTABLE: GP4 0x005f0b44 (1 slot). 0 0x004aeca0 (accepted, deleting destructor).
// SIZE 0x2c
#ifndef GP4_TYPES_CLASS_005F0B44_H
#define GP4_TYPES_CLASS_005F0B44_H

#include <stddef.h>
#include <stdint.h>

#pragma pack(push, 1)
struct Class_005f0b44 {
    const void* vtable;      // 0x000 confirmed: 0x004aeca0 (w, decl Vtable00) | vtable 0x005f0b44
    void* owner_004;         // 0x004 provisional: ctor arg1 (0x004ae740, todo); every method calls through
                             //   it (0x004aed60: this for 0x00457b80; 0x004aee80 reads its +0x1b0/+0x1b4
                             //   record table); the count comes from owner+0x1b0
    void* arg_008;           // 0x008 provisional: ctor arg2 (0x004ae740, todo); only stored
    uint8_t mode_00c;        // 0x00c provisional: byte arg3 of 0x004ae740 (todo); selects the filled path;
                             //   gates 0x004aed60's early-out (emit_028 = 1) and 0x004aee80's body
    uint8_t pad_00d[0x3];
    int32_t count_010;       // 0x010 confirmed: 0x004aeca0 (r, decl Flag10) | element count = owner+0x1b0
                             //   (0x004ae740, todo: forced to 1 when mode_00c and the count is non-zero);
                             //   non-zero gates the four frees in the destructor and bounds the loops
    uint32_t cursor_014;     // 0x014 provisional: read by 0x004ae740 (todo) at 0x004aeb37 as a byte
                             //   offset added to a local write pointer
    void* items64_018;       // 0x018 confirmed: 0x004aeca0 (r, decl Buffer18) | HeapAlloc(count << 6) in
                             //   0x004ae740 (todo): 64-byte records (transform-size) filled in its loop
    void* items4_01c;        // 0x01c confirmed: 0x004aeca0 (r, decl Buffer1c) | HeapAlloc(count * 4)
    void* flags8_020;        // 0x020 confirmed: 0x004aeca0 (r, decl Buffer20) | HeapAlloc(count): the
                             //   per-element flag byte 0x004aed60 (todo) tests at 0x004aedc9
    void* items12_024;       // 0x024 confirmed: 0x004aeca0 (r, decl Buffer24) | HeapAlloc(count * 12):
                             //   {dword pad, int32 index at +4, float key at +8} records appended by
                             //   0x004aed60 and qsorted descending on key (comparator 0x004aa920)
    int32_t emit_028;        // 0x028 provisional: the appended-element count 0x004aed60 writes and
                             //   passes to qsort; 0x004aee80 (todo) reads it; never set by the
                             //   constructor's stored fields
};
#pragma pack(pop)

static_assert(offsetof(Class_005f0b44, vtable) == 0x0, "Class_005f0b44::vtable");
static_assert(offsetof(Class_005f0b44, owner_004) == 0x4, "Class_005f0b44::owner_004");
static_assert(offsetof(Class_005f0b44, arg_008) == 0x8, "Class_005f0b44::arg_008");
static_assert(offsetof(Class_005f0b44, mode_00c) == 0xc, "Class_005f0b44::mode_00c");
static_assert(offsetof(Class_005f0b44, count_010) == 0x10, "Class_005f0b44::count_010");
static_assert(offsetof(Class_005f0b44, cursor_014) == 0x14, "Class_005f0b44::cursor_014");
static_assert(offsetof(Class_005f0b44, items64_018) == 0x18, "Class_005f0b44::items64_018");
static_assert(offsetof(Class_005f0b44, items4_01c) == 0x1c, "Class_005f0b44::items4_01c");
static_assert(offsetof(Class_005f0b44, flags8_020) == 0x20, "Class_005f0b44::flags8_020");
static_assert(offsetof(Class_005f0b44, items12_024) == 0x24, "Class_005f0b44::items12_024");
static_assert(offsetof(Class_005f0b44, emit_028) == 0x28, "Class_005f0b44::emit_028");
static_assert(sizeof(Class_005f0b44) == 0x2c, "sizeof Class_005f0b44");

#endif  // GP4_TYPES_CLASS_005F0B44_H
