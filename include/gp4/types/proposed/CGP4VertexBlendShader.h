// CGP4VertexBlendShader: proposed shared type (laptop draft, not yet compiled; see docs/types/README.md).
// Function states (accepted, todo, ...): state per progress/ledger.txt @ c4c3b27. Extents, callers, allocation
// sites and vtable slots: frozen ledger, 2026-12-08.
// Derived-header rule as amended by the owner on 2026-12-09 (4): the constructor counts, so its writes
// are confirmed evidence. Of the accepted code, only the constructor touches the extra fields.
// Name: confirmed. The constructor stores at +0x14 a pointer to the name string "CGP4VertexBlendShader[...]".
//   constructor          0x004688a0 accepted: runs the CGP4Shader constructor 0x0045eeb0, stores
//                        the vtable 0x005f06f8 and the name
//   destructor           0x00468920 accepted (stores the vtable, then runs 0x0045ef30)
// Evidence: tools/laptop_class_scan.py CGP4VertexBlendShader --vtable 0x005f06f8 (build/types/classes/).
//
// Size 0x64: `push 0x64; push 0; call esi (GetProcessHeap); push eax; call ebp (HeapAlloc)` before
// `call 0x004688a0` in the shader factory 0x0045e7e0.
#ifndef GP4_TYPES_PROPOSED_CGP4VERTEXBLENDSHADER_H
#define GP4_TYPES_PROPOSED_CGP4VERTEXBLENDSHADER_H

#include <stddef.h>
#include <stdint.h>

#include "CGP4Shader.h"

#pragma pack(push, 1)
// SIZE 0x64
struct CGP4VertexBlendShader : CGP4Shader {
    uint8_t field_60;       // 0x060 confirmed: 0x004688a0 (w)
    uint8_t pad_61[3];  // no accepted code touches these bytes
};
#pragma pack(pop)

static_assert(offsetof(CGP4VertexBlendShader, field_60) == 0x60, "CGP4VertexBlendShader::field_60");
static_assert(sizeof(CGP4VertexBlendShader) == 0x64, "sizeof CGP4VertexBlendShader");

#endif  // GP4_TYPES_PROPOSED_CGP4VERTEXBLENDSHADER_H
