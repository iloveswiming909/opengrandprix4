// CGP4AdvancedCarShader: shared type, adopted 2026-12-10 by the desktop (phase 3) from the laptop's proposal include/gp4/types/proposed/CGP4AdvancedCarShader.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt @ c4c3b27. Extents, callers, allocation
// sites and vtable slots: frozen ledger, 2026-12-08.
// Derived-header rule as amended by the owner on 2026-12-09 (4): the constructor counts, so its writes
// are confirmed evidence. Of the accepted code, only the constructor touches the extra fields.
// Name: confirmed. The constructor stores at +0x14 a pointer to the name string "CGP4AdvancedCarShader[...]".
//   constructor          0x00446a80 accepted: runs the CGP4Shader constructor 0x0045eeb0, stores
//                        the vtable 0x005f0430 and the name
//   destructor           0x00446b20 accepted (stores the vtable, then runs 0x0045ef30)
// Evidence: tools/laptop_class_scan.py CGP4AdvancedCarShader --vtable 0x005f0430 (build/types/classes/).
//
// Size 0x6c: `push 0x6c; push 0; call esi (GetProcessHeap); push eax; call ebp (HeapAlloc)` before
// `call 0x00446a80` in the shader factory 0x0045e7e0.
#ifndef GP4_TYPES_CGP4ADVANCEDCARSHADER_H
#define GP4_TYPES_CGP4ADVANCEDCARSHADER_H

#include <stddef.h>
#include <stdint.h>

#include "CGP4Shader.h"

#pragma pack(push, 1)
// SIZE 0x6c
struct CGP4AdvancedCarShader : CGP4Shader {
    uint8_t field_60;       // 0x060 confirmed: 0x00446a80 (w) | 0 after construction
    uint8_t field_61;       // 0x061 confirmed: 0x00446a80 (w)
    uint8_t pad_62[2];
    int32_t field_64;       // 0x064 confirmed: 0x00446a80 (w)
    int32_t field_68;       // 0x068 confirmed: 0x00446a80 (w)
};
#pragma pack(pop)

static_assert(offsetof(CGP4AdvancedCarShader, field_60) == 0x60, "CGP4AdvancedCarShader::field_60");
static_assert(offsetof(CGP4AdvancedCarShader, field_61) == 0x61, "CGP4AdvancedCarShader::field_61");
static_assert(offsetof(CGP4AdvancedCarShader, field_64) == 0x64, "CGP4AdvancedCarShader::field_64");
static_assert(offsetof(CGP4AdvancedCarShader, field_68) == 0x68, "CGP4AdvancedCarShader::field_68");
static_assert(sizeof(CGP4AdvancedCarShader) == 0x6c, "sizeof CGP4AdvancedCarShader");

#endif  // GP4_TYPES_CGP4ADVANCEDCARSHADER_H
