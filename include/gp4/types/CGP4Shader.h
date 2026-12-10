// CGP4Shader: shared type, adopted 2026-12-10 by the desktop (phase 3) from the laptop's proposal include/gp4/types/proposed/CGP4Shader.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt @ c4c3b27. Extents, callers, allocation
// sites and vtable slots: frozen ledger, 2026-12-08.
// The base class of the renderer's shader objects (audit cluster 2 of session 7: 18 R2 files that
// all declare +0x0:4 +0x4:1 +0x5:1 +0x8:4 +0xc:4 +0x10:4 +0x14:4). One type, tied by class: the
// base constructor 0x0045eeb0 stores the vtable 0x005f05f4, and each of the 17 other files is a
// derived constructor that calls 0x0045eeb0 first, then stores its own vtable.
// Name: confirmed. Each constructor stores at +0x14 a pointer to its own class-name string. The
// base stores 0x0063f328, "CGP4Shader[Shaded, untextured]"; the bracketed part describes the
// shader.
//   constructor          0x0045eeb0 accepted: vtable, +0x4/+0x5 = 0, +0x8 = 0x220, +0xc = 0x52,
//                        +0x10 = 0x1c, name, +0x18..+0x54 = 16 x 0xffffffff, +0x58 = 0, +0x5c = 1
//   destructor body      0x0045ef30 accepted: stores the vtable 0x005f05f4 (called by the 18
//                        derived destructors, 0x00446b20 .. 0x0046a6a0)
//   deleting destructor  0x0045ef00 accepted (slot 2): stores the vtable, HeapFree(GetProcessHeap())
//                        when bit 0 of the argument is set; ret 4
//   factory              0x0045e7e0 todo: zeroes the 20-pointer table at 0x009fb3f8, then
//                        allocates each shader with HeapAlloc(GetProcessHeap(), 0, size) and
//                        constructs it (the base inline, at 0x0045e849)
// Evidence: tools/laptop_class_scan.py CGP4Shader --vtable 0x005f05f4 (build/types/classes/).
//
// Size 0x60: `push 0x60; push 0; call esi (GetProcessHeap); push eax; call ebp (HeapAlloc)` before
// the inline base construction in 0x0045e7e0.
//
// Derived classes (constructor, vtable, HeapAlloc size in 0x0045e7e0, name string at +0x14). Their
// own fields start at +0x60 (+0x5c..+0x68 are written with different meanings, so no derived
// layout is proposed here):
//   0x00446a80 0x005f0430 0x6c CGP4AdvancedCarShader  | 0x00448090 0x005f044c 0x68 CGP4CarShader
//   0x00448fd0 0x005f0488 0x64 CGP4CarShadowShader    | 0x00449380 0x005f04a0 0x64 CGP4CockpitShader
//   0x0044e0a0 0x005f04c0 0x64 CGP4HeatShader         | 0x0044e750 0x005f04ec 0x64 CGP4LightMapShader
//   0x0045a6e0 0x005f058c 0x60 CGP4MultiTextureShader | 0x0045ac90 0x005f05a4 0x60 CGP4NullShader
//   0x0045d930 0x005f05d8 0x68 CGP4ReflectionShader   | 0x0045fa70 0x005f0644 0x68 CGP4ShadowShader
//   0x00460100 0x005f0664 0x64 CGP4SingleTextureShader| 0x00460860 0x005f067c 0x64 CGP4SteeringWheelShader
//   0x00460e80 0x005f0694 0x64 CGP4TexGenShader       | 0x00463ae0 0x005f06c0 0x70 CGP4TrackShader
//   0x004688a0 0x005f06f8 0x64 CGP4VertexBlendShader  | 0x00468e60 0x005f0710 0x60 CGP4VisorShader
//   0x0046a610 0x005f0740 0x6c CGP4WorldShader        | 0x004694d0 0x005f0728 0xc4 CGP4WheelShader (todo)
//
// VTABLE: GP4 0x005f05f4 (6 slots). Slot 0 (+0x0) 0x0045ef40 (stdcall, 1 argument, returns 0);
// slot 1 (+0x4) 0x005ae990 (empty `ret`); slot 2 (+0x8) 0x0045ef00 (deleting destructor); slot 3
// (+0xc) 0x005a83b0 (returns 1); slot 4 (+0x10) 0x0045ef50 (stdcall, 3 arguments, returns false);
// slot 5 (+0x14) 0x0045ef60 (todo; compares its third argument's low byte with +0x5c).
#ifndef GP4_TYPES_CGP4SHADER_H
#define GP4_TYPES_CGP4SHADER_H

#include <stddef.h>
#include <stdint.h>

#pragma pack(push, 1)
// SIZE 0x60
struct CGP4Shader {
    const void* vtable;     // 0x000 confirmed: 0x0045eeb0 (w), 0x0045ef00 (w), 0x0045ef30 (w)
    uint8_t unk_04;         // 0x004 confirmed: 0x0045eeb0 (w) | derived constructors write 3, 1 or 2
    uint8_t unk_05;         // 0x005 confirmed: 0x0045eeb0 (w)
    uint8_t pad_06[2];
    uint32_t unk_08;        // 0x008 confirmed: 0x0045eeb0 (w) | 0x220 in every constructor
    uint32_t unk_0c;        // 0x00c confirmed: 0x0045eeb0 (w)
    uint32_t unk_10;        // 0x010 confirmed: 0x0045eeb0 (w)
    const char* name;       // 0x014 confirmed: 0x0045eeb0 (w) | the class-name string, "CGP4Shader[...]"
    uint32_t unk_18[16];    // 0x018 confirmed: 0x0045eeb0 (w) | all 0xffffffff after construction
    uint32_t unk_58;        // 0x058 confirmed: 0x0045eeb0 (w)
    uint32_t unk_5c;        // 0x05c confirmed: 0x0045eeb0 (w) | 1 in the base; read by slot 5 (todo) as a bound
};
#pragma pack(pop)

static_assert(offsetof(CGP4Shader, vtable) == 0x0, "CGP4Shader::vtable");
static_assert(offsetof(CGP4Shader, unk_04) == 0x4, "CGP4Shader::unk_04");
static_assert(offsetof(CGP4Shader, unk_05) == 0x5, "CGP4Shader::unk_05");
static_assert(offsetof(CGP4Shader, unk_08) == 0x8, "CGP4Shader::unk_08");
static_assert(offsetof(CGP4Shader, unk_0c) == 0xc, "CGP4Shader::unk_0c");
static_assert(offsetof(CGP4Shader, unk_10) == 0x10, "CGP4Shader::unk_10");
static_assert(offsetof(CGP4Shader, name) == 0x14, "CGP4Shader::name");
static_assert(offsetof(CGP4Shader, unk_18) == 0x18, "CGP4Shader::unk_18");
static_assert(offsetof(CGP4Shader, unk_58) == 0x58, "CGP4Shader::unk_58");
static_assert(offsetof(CGP4Shader, unk_5c) == 0x5c, "CGP4Shader::unk_5c");
static_assert(sizeof(CGP4Shader) == 0x60, "sizeof CGP4Shader");

#endif  // GP4_TYPES_CGP4SHADER_H
