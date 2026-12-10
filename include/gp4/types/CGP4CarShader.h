// CGP4CarShader: shared type, adopted 2026-12-10 by the desktop (phase 3) from the laptop's proposal include/gp4/types/proposed/CGP4CarShader.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt @ c4c3b27. Extents, callers, allocation
// sites and vtable slots: frozen ledger, 2026-12-08.
// Derived-header rule as amended by the owner on 2026-12-09 (4): the constructor counts, so its writes
// are confirmed evidence. Of the accepted code, only the constructor touches the extra fields.
// Name: confirmed. The constructor stores at +0x14 a pointer to the name string "CGP4CarShader[...]".
//   constructor          0x00448090 accepted: runs the CGP4Shader constructor 0x0045eeb0, stores
//                        the vtable 0x005f044c and the name
//   destructor           0x00448120 accepted (stores the vtable, then runs 0x0045ef30)
// Evidence: tools/laptop_class_scan.py CGP4CarShader --vtable 0x005f044c (build/types/classes/).
//
// Size 0x68: `push 0x68; push 0; call esi (GetProcessHeap); push eax; call ebp (HeapAlloc)` before
// `call 0x00448090` in the shader factory 0x0045e7e0.
#ifndef GP4_TYPES_CGP4CARSHADER_H
#define GP4_TYPES_CGP4CARSHADER_H

#include <stddef.h>
#include <stdint.h>

#include "CGP4Shader.h"

#pragma pack(push, 1)
// SIZE 0x68
struct CGP4CarShader : CGP4Shader {
    uint8_t field_60;       // 0x060 confirmed: 0x00448090 (w) | 0 after construction
    uint8_t field_61;       // 0x061 confirmed: 0x00448090 (w) | 1 after construction
    uint8_t pad_62[2];
    uint32_t field_64;      // 0x064 confirmed: 0x00448090 (w) | 0xffffffff after construction
};
#pragma pack(pop)

static_assert(offsetof(CGP4CarShader, field_60) == 0x60, "CGP4CarShader::field_60");
static_assert(offsetof(CGP4CarShader, field_61) == 0x61, "CGP4CarShader::field_61");
static_assert(offsetof(CGP4CarShader, field_64) == 0x64, "CGP4CarShader::field_64");
static_assert(sizeof(CGP4CarShader) == 0x68, "sizeof CGP4CarShader");

#endif  // GP4_TYPES_CGP4CARSHADER_H
