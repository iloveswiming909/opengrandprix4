// CGP4CarShadowShader: proposed shared type (laptop draft, not yet compiled; see docs/types/README.md).
// Function states (accepted, todo, ...): state per progress/ledger.txt @ c4c3b27. Extents, callers, allocation
// sites and vtable slots: frozen ledger, 2026-12-08.
// The only derived shader class that meets the owner's rule of 2026-12-09 (3) for a derived header:
// a size, and an accepted method other than the constructor that uses the extra field.
// Name: confirmed. The constructor stores at +0x14 a pointer to
// "CGP4CarShadowShader[Shadow (single texture, unlit, no colour...)]".
//   constructor          0x00448fd0 accepted: runs the CGP4Shader constructor 0x0045eeb0, stores
//                        the vtable 0x005f0488, +0x4/+0x5 = 1, +0x8 = 0x220, +0xc = 0x102,
//                        +0x10 = 0x14, the name, +0x60 = 0xffffffff
//   destructor           0x00449060 accepted (stores the vtable, then runs 0x0045ef30)
// Evidence: tools/laptop_class_scan.py CGP4CarShadowShader --vtable 0x005f0488 (build/types/classes/).
//
// Size 0x64: `push 0x64; push 0; call esi (GetProcessHeap); push eax; call ebp (HeapAlloc)` before
// `call 0x00448fd0` in the shader factory 0x0045e7e0.
//
// VTABLE: GP4 0x005f0488 (6 slots). Slot 0 (+0x0) 0x0045ef40 (CGP4Shader's); slot 1 (+0x4)
// 0x00449050 (accepted: stores -1 at +0x60); slot 2 (+0x8) 0x00449020 (deleting destructor); slot 3
// (+0xc) 0x00449010; slot 4 (+0x10) 0x0045ef50 (CGP4Shader's); slot 5 (+0x14) 0x00449070 (todo).
#ifndef GP4_TYPES_PROPOSED_CGP4CARSHADOWSHADER_H
#define GP4_TYPES_PROPOSED_CGP4CARSHADOWSHADER_H

#include <stddef.h>
#include <stdint.h>

#include "CGP4Shader.h"

#pragma pack(push, 1)
// SIZE 0x64
struct CGP4CarShadowShader : CGP4Shader {
    int32_t unk_60;  // 0x060 confirmed: 0x00448fd0 (w), 0x00449050 (w) | -1 after construction and after slot 1
};
#pragma pack(pop)

static_assert(offsetof(CGP4CarShadowShader, unk_60) == 0x60, "CGP4CarShadowShader::unk_60");
static_assert(sizeof(CGP4CarShadowShader) == 0x64, "sizeof CGP4CarShadowShader");

#endif  // GP4_TYPES_PROPOSED_CGP4CARSHADOWSHADER_H
