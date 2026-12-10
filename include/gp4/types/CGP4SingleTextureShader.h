// CGP4SingleTextureShader: shared type, adopted 2026-12-10 by the desktop (phase 3) from the laptop's proposal include/gp4/types/proposed/CGP4SingleTextureShader.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt @ c4c3b27. Extents, callers, allocation
// sites and vtable slots: frozen ledger, 2026-12-08.
// Derived-header rule as amended by the owner on 2026-12-09 (4): the constructor counts, so its writes
// are confirmed evidence. Of the accepted code, only the constructor touches the extra fields.
// Name: confirmed. The constructor stores at +0x14 a pointer to the name string "CGP4SingleTextureShader[...]".
//   constructor          0x00460100 accepted: runs the CGP4Shader constructor 0x0045eeb0, stores
//                        the vtable 0x005f0664 and the name
//   destructor           0x00460180 accepted (stores the vtable, then runs 0x0045ef30)
// Evidence: tools/laptop_class_scan.py CGP4SingleTextureShader --vtable 0x005f0664 (build/types/classes/).
//
// Size 0x64: `push 0x64; push 0; call esi (GetProcessHeap); push eax; call ebp (HeapAlloc)` before
// `call 0x00460100` in the shader factory 0x0045e7e0.
#ifndef GP4_TYPES_CGP4SINGLETEXTURESHADER_H
#define GP4_TYPES_CGP4SINGLETEXTURESHADER_H

#include <stddef.h>
#include <stdint.h>

#include "CGP4Shader.h"

#pragma pack(push, 1)
// SIZE 0x64
struct CGP4SingleTextureShader : CGP4Shader {
    uint8_t field_60;       // 0x060 confirmed: 0x00460100 (w)
    uint8_t pad_61[3];  // no accepted code touches these bytes
};
#pragma pack(pop)

static_assert(offsetof(CGP4SingleTextureShader, field_60) == 0x60, "CGP4SingleTextureShader::field_60");
static_assert(sizeof(CGP4SingleTextureShader) == 0x64, "sizeof CGP4SingleTextureShader");

#endif  // GP4_TYPES_CGP4SINGLETEXTURESHADER_H
