// Class_005fa6b0_members: shared type, adopted 2026-12-11 by the desktop (production-1, laptop re-adoption) from the laptop's proposal include/gp4/types/proposed/Class_005fa6b0_members.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Member types embedded in the 31-slot classes (laptop draft, not yet compiled; see docs/types/README.md).
// Function states: state per progress/ledger.txt (tools/laptop_freshness.py). Extents and disassembly: frozen
// ledger, 2026-12-08, and GP4.exe. Written by tools/laptop_gen_class31.py.
// Each type is opaque: only its constructor (called with `lea ecx, [this + off]` by a derived 31-slot
// constructor) and its size are known. Names are the constructor addresses (no string names them).
#ifndef GP4_TYPES_CLASS_005FA6B0_MEMBERS_H
#define GP4_TYPES_CLASS_005FA6B0_MEMBERS_H

#include <stddef.h>
#include <stdint.h>

#pragma pack(push, 1)
// Member_005bb210: constructor 0x005bb210 (accepted); size 0x10: the constructor's last store is +0xc (4 bytes); a lower bound.
//   embedded at 0x005faa50+0xe8
struct Member_005bb210 {
    uint8_t data[0x10];  // 0x000 provisional: opaque (only the constructor is known)
};
static_assert(offsetof(Member_005bb210, data) == 0x0, "Member_005bb210::data");
static_assert(sizeof(Member_005bb210) == 0x10, "sizeof Member_005bb210");

// Member_005bc2e0: constructor 0x005bc2e0 (accepted); size 0x2c: the constructor's last store is +0x28 (4 bytes); consecutive members are 0x2c apart.
//   embedded at 0x005fa228+0x1a8, 0x005fa228+0x1d4, 0x005fa228+0x200, 0x005fa228+0x22c, 0x005fa228+0x260
struct Member_005bc2e0 {
    uint8_t data[0x2c];  // 0x000 provisional: opaque (only the constructor is known)
};
static_assert(offsetof(Member_005bc2e0, data) == 0x0, "Member_005bc2e0::data");
static_assert(sizeof(Member_005bc2e0) == 0x2c, "sizeof Member_005bc2e0");

// Member_005c0250: constructor 0x005c0250 (accepted); size 0x14: its constructor stores nothing; inferred from the spacing to the next member (0x14).
//   embedded at 0x005fa138+0xe0
struct Member_005c0250 {
    uint8_t data[0x14];  // 0x000 provisional: opaque (only the constructor is known)
};
static_assert(offsetof(Member_005c0250, data) == 0x0, "Member_005c0250::data");
static_assert(sizeof(Member_005c0250) == 0x14, "sizeof Member_005c0250");

// Member_005cc800: constructor 0x005cc800 (accepted); size 0x20: the constructor's last store is +0x1c (4 bytes); a lower bound.
//   embedded at 0x005fa228+0x350
struct Member_005cc800 {
    uint8_t data[0x20];  // 0x000 provisional: opaque (only the constructor is known)
};
static_assert(offsetof(Member_005cc800, data) == 0x0, "Member_005cc800::data");
static_assert(sizeof(Member_005cc800) == 0x20, "sizeof Member_005cc800");

// Member_005cd290: constructor 0x005cd290 (accepted); size 0x40: the constructor's last store is +0x3c (4 bytes); consecutive members are 0x40 apart.
//   embedded at 0x005fa228+0x128, 0x005fa228+0x168, 0x005fa2f8+0x120, 0x005fa2f8+0xe0, 0x005fa7d4+0x124, 0x005fa7d4+0x164, 0x005fa7d4+0xe4, 0x005fa8cc+0x120, 0x005fa8cc+0xe0, 0x005fa958+0x120, 0x005fa958+0xe0, 0x005fa9d4+0xe0, 0x005faacc+0xe0
struct Member_005cd290 {
    uint8_t data[0x40];  // 0x000 provisional: opaque (only the constructor is known)
};
static_assert(offsetof(Member_005cd290, data) == 0x0, "Member_005cd290::data");
static_assert(sizeof(Member_005cd290) == 0x40, "sizeof Member_005cd290");

// Member_005ceed0: constructor 0x005ceed0 (accepted); size 0x44: the constructor's last store is +0x40 (4 bytes); a lower bound.
//   embedded at 0x005fa138+0xf4
struct Member_005ceed0 {
    uint8_t data[0x44];  // 0x000 provisional: opaque (only the constructor is known)
};
static_assert(offsetof(Member_005ceed0, data) == 0x0, "Member_005ceed0::data");
static_assert(sizeof(Member_005ceed0) == 0x44, "sizeof Member_005ceed0");

// Member_005d92b0: constructor 0x005d92b0 (todo); size 0xbc: the constructor's last store is +0xb8 (4 bytes); a lower bound.
//   embedded at 0x005fa754+0xe0
struct Member_005d92b0 {
    uint8_t data[0xbc];  // 0x000 provisional: opaque (only the constructor is known)
};
static_assert(offsetof(Member_005d92b0, data) == 0x0, "Member_005d92b0::data");
static_assert(sizeof(Member_005d92b0) == 0xbc, "sizeof Member_005d92b0");

// Member_005d9fe0: constructor 0x005d9fe0 (accepted); size 0x151: the constructor's last store is +0x150 (1 bytes); a lower bound.
//   embedded at 0x005fa850+0xe0
struct Member_005d9fe0 {
    uint8_t data[0x151];  // 0x000 provisional: opaque (only the constructor is known)
};
static_assert(offsetof(Member_005d9fe0, data) == 0x0, "Member_005d9fe0::data");
static_assert(sizeof(Member_005d9fe0) == 0x151, "sizeof Member_005d9fe0");

#pragma pack(pop)

#endif  // GP4_TYPES_CLASS_005FA6B0_MEMBERS_H
