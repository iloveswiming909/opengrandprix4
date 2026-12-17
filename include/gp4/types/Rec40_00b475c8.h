// Rec40_00b475c8: shared type, written 2026-12-11 by the desktop layout author (task L2) from GP4.exe's disassembly.
// Compile with MSVC 19.44 (x86, /arch:IA32); checked against today's accepted code by tools/check_types.py.
// Changes go through the lead (AGENTS.md rule 5).
//
// The static instance at 0x00b475c8: a stack of saved viewport rectangles (no vtable).
//   constructor      0x005b9de0 accepted: runs the base constructor 0x005cc800 (Member_005cc800: +0x10 = 1.0f,
//                    +0x14..+0x1c = 0), zeroes +0x28..+0x3c and +0x24; returns this
//   destructor       0x005b9e10 accepted (atexit thunk 0x005b53b0): empties the stack (0x005b9e60)
//   Clear            0x005b9e60 accepted (also called from 0x005b7060 with ecx = 0x00b475c8): pops and frees
//                    every node (link +0x18, 0x005ae990 then 0x00446a60), then +0x24 = 0
//   Push             0x005b9ea0 todo (ret 0x1c: x, y, w, h, ox, oy floats, byte flag; 8 callers, all ecx =
//                    0x00b475c8): new 0x1c node (0x00446a40, 0x005b9dc0) = copy of +0x28..+0x3c, linked at +0x24;
//                    clips the new rectangle against 0 (0x005fa0c4) and the saved size, writes +0x28..+0x3c,
//                    then 0x005cc9f0 (flag != 0; writes +0x20, reads +0x10) or 0x005cc820 (SetViewport +
//                    SetTransform through the device 0x00b2e808)
//   Pop              0x005b9fe0 todo (7 callers): restores +0x28..+0x3c from the head node, 0x005cc820, unlinks
//                    and frees the node
//   setters/getters  0x005ba060 accepted (writes +0x28..+0x34; Menu_Load 0x005b5bc0 calls it with ecx =
//                    0x00b475c8), 0x005ba080 accepted (forwards to the base setter 0x005ccbf0: +0x10..+0x1c),
//                    0x005ba0a0 / 0x005ba0b0 accepted (st0 = +0x38 + +0x28 / +0x3c + +0x2c; 0x005d3130 calls
//                    them with ecx = 0x00b475c8)
// Name: none. No string names this object; the name is its size and static address (as Rec300_006380d8).
// The node is a nested record (role name, owner answer 2026-12-10 (5)).
// Status words: confirmed = used with this width by an accepted method tied to the instance (ecx = 0x00b475c8:
//   constructor, destructor, 0x005b9e60, 0x005ba060, 0x005ba0a0, 0x005ba0b0); provisional = no accepted use
//   (disassembly of the todo methods only).
// Emulator input: the globals layout specs/layouts/viewstack_00b475c8.json (with viewnode_00b475c8.json).
//
// Size 0x40: the constructor's last store is +0x3c; the next global any function refers to is 0x00b47608
// (a byte flag read by Menu_Load 0x005b5bc0, 0x005b63ce, 0x005b6fc0 and 0x005b7010).
#ifndef GP4_TYPES_REC40_00B475C8_H
#define GP4_TYPES_REC40_00B475C8_H

#include <stddef.h>
#include <stdint.h>

#include "Class_005fa6b0_members.h"

#pragma pack(push, 1)
// One saved rectangle: new 0x1c bytes in 0x005b9ea0 (`push 0x1c; call 0x00446a40`), constructor 0x005b9dc0
// (accepted, zeroes +0x00..+0x18). +0x00..+0x14 are a copy of Rec40_00b475c8 +0x28..+0x3c.
// SIZE 0x1c
struct Rec40_00b475c8_Node {
    float field_00;                // 0x00 provisional: 0x005b9ea0 (w), 0x005b9fe0 (r) (todo); zeroed by 0x005b9dc0 | gp4: lo=0 hi=100
    float field_04;                // 0x04 provisional: 0x005b9ea0 (w), 0x005b9fe0 (r) (todo) | gp4: lo=0 hi=100
    float field_08;                // 0x08 provisional: 0x005b9ea0 (rw: clip width), 0x005b9fe0 (r) (todo) | gp4: lo=50 hi=800
    float field_0c;                // 0x0c provisional: 0x005b9ea0 (rw: clip height), 0x005b9fe0 (r) (todo) | gp4: lo=50 hi=800
    float field_10;                // 0x10 provisional: 0x005b9ea0 (rw), 0x005b9fe0 (r) (todo) | gp4: lo=-20 hi=100
    float field_14;                // 0x14 provisional: 0x005b9ea0 (rw), 0x005b9fe0 (r) (todo) | gp4: lo=-20 hi=100
    Rec40_00b475c8_Node* field_18; // 0x18 confirmed: 0x005b9e60 (r, decl Next18; chain: 0x005b9e60 loads Rec40_00b475c8.field_24) | list link | gp4: nullable=true
};

// SIZE 0x40
struct Rec40_00b475c8 : Member_005cc800 {
    float field_20;                // 0x20 provisional: 0x005cc9f0 (w then r, todo): screen aspect, 0x3faaaaab (4/3) when wide
    Rec40_00b475c8_Node* field_24; // 0x24 confirmed: 0x005b9de0 (w), 0x005b9e60 (rw) | stack head | gp4: nullable=true
    float field_28;                // 0x28 confirmed: 0x005b9de0 (w), 0x005ba060 (w), 0x005ba0a0 (r) | also used as uint32_t | gp4: lo=0 hi=100
    float field_2c;                // 0x2c confirmed: 0x005b9de0 (w), 0x005ba060 (w), 0x005ba0b0 (r) | also used as uint32_t | gp4: lo=0 hi=100
    float field_30;                // 0x30 confirmed: 0x005b9de0 (w), 0x005ba060 (w) | also used as uint32_t | gp4: lo=50 hi=800
    float field_34;                // 0x34 confirmed: 0x005b9de0 (w), 0x005ba060 (w) | also used as uint32_t | gp4: lo=50 hi=800
    float field_38;                // 0x38 confirmed: 0x005b9de0 (w), 0x005ba0a0 (r) | also used as uint32_t | gp4: lo=-20 hi=100
    float field_3c;                // 0x3c confirmed: 0x005b9de0 (w), 0x005ba0b0 (r) | also used as uint32_t | gp4: lo=-20 hi=100
};
#pragma pack(pop)

static_assert(offsetof(Rec40_00b475c8_Node, field_00) == 0x0, "Rec40_00b475c8_Node::field_00");
static_assert(offsetof(Rec40_00b475c8_Node, field_04) == 0x4, "Rec40_00b475c8_Node::field_04");
static_assert(offsetof(Rec40_00b475c8_Node, field_08) == 0x8, "Rec40_00b475c8_Node::field_08");
static_assert(offsetof(Rec40_00b475c8_Node, field_0c) == 0xc, "Rec40_00b475c8_Node::field_0c");
static_assert(offsetof(Rec40_00b475c8_Node, field_10) == 0x10, "Rec40_00b475c8_Node::field_10");
static_assert(offsetof(Rec40_00b475c8_Node, field_14) == 0x14, "Rec40_00b475c8_Node::field_14");
static_assert(offsetof(Rec40_00b475c8_Node, field_18) == 0x18, "Rec40_00b475c8_Node::field_18");
static_assert(sizeof(Rec40_00b475c8_Node) == 0x1c, "sizeof Rec40_00b475c8_Node");

static_assert(offsetof(Rec40_00b475c8, field_20) == 0x20, "Rec40_00b475c8::field_20");
static_assert(offsetof(Rec40_00b475c8, field_24) == 0x24, "Rec40_00b475c8::field_24");
static_assert(offsetof(Rec40_00b475c8, field_28) == 0x28, "Rec40_00b475c8::field_28");
static_assert(offsetof(Rec40_00b475c8, field_2c) == 0x2c, "Rec40_00b475c8::field_2c");
static_assert(offsetof(Rec40_00b475c8, field_30) == 0x30, "Rec40_00b475c8::field_30");
static_assert(offsetof(Rec40_00b475c8, field_34) == 0x34, "Rec40_00b475c8::field_34");
static_assert(offsetof(Rec40_00b475c8, field_38) == 0x38, "Rec40_00b475c8::field_38");
static_assert(offsetof(Rec40_00b475c8, field_3c) == 0x3c, "Rec40_00b475c8::field_3c");
static_assert(sizeof(Rec40_00b475c8) == 0x40, "sizeof Rec40_00b475c8");

#endif  // GP4_TYPES_REC40_00B475C8_H
