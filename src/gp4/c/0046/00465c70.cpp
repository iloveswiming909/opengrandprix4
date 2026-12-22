#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00465c70 {
    uint8_t  Unknown00[0xc];
    uint32_t Field0c;
    uint32_t Field10;
    uint32_t Field14;
    uint32_t Field18;
    uint32_t Field1c;
    uint32_t Field20;
    uint32_t Field24;
    uint32_t Field28;
    uint32_t Array2c[0x40];
    uint8_t  Unknown12c[0x3c];
    uint32_t Shader168;
    uint8_t  Flag16c;
};
#pragma pack(pop)

// FUNCTION: GP4 0x00465c70
uint32_t __fastcall ShaderParams_SetShader(Unknown_00465c70* self, void* /*edx*/, int32_t shaderIndex) {
    self->Field28 = 0;
    uint32_t shader = gp4::cdecl_<0x0045ee70, uint32_t>(shaderIndex);   // GetShader
    uint32_t format = *reinterpret_cast<uint32_t*>(shader + 0xc);
    self->Field0c = format;
    for (int i = 0; i < 0x40; ++i) {
        self->Array2c[i] = 0;
    }
    self->Field0c = format;
    self->Field24 = gp4::stdcall_<0x00560b5a, uint32_t>(format);        // FUN_00560b5a (library)
    shader = gp4::cdecl_<0x0045ee70, uint32_t>(shaderIndex);            // GetShader
    uint32_t nibble = (self->Field0c >> 8) & 0xf;
    self->Field14 = *reinterpret_cast<uint8_t*>(shader + 5);
    self->Field10 = nibble;
    self->Field18 = self->Field0c;
    self->Field1c = nibble;
    self->Field20 = self->Field14;
    shader = gp4::cdecl_<0x0045ee70, uint32_t>(shaderIndex);            // GetShader
    self->Shader168 = shader;
    self->Flag16c = 0;
    return shader;
}
GP4_IMPL(0x00465c70, ShaderParams_SetShader, "thiscall(ptr[0x174]:bytes, i32[14..14]) -> i32; globals=layout=obj_004a4660")
