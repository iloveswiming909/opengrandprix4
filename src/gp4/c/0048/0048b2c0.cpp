#include <gp4/gp4.h>

#define stWheelTextureIndex GP4_GLOBAL(int32_t, 0x00644bbc)
#define stWheelVertexBuffer GP4_GLOBAL(uint32_t, 0x00a4d698)
#define DAT_00a4d69c GP4_GLOBAL(uint32_t, 0x00a4d69c)

#pragma pack(push, 1)
struct Unknown_0048b2c0_Renderer {
    uint8_t Unknown00[0x18];
    uint32_t Flags18;
};

struct Unknown_0048b2c0 {
    uint32_t Unknown00;
    Unknown_0048b2c0_Renderer* Renderer;
};
#pragma pack(pop)

// Creates the steering wheel vertex and index buffers and loads the wheel texture from .\cars\.
// FUNCTION: GP4 0x0048b2c0
void __cdecl InitCarSteeringWheels(Unknown_0048b2c0* self) {
    const char* const where = GP4_ARRAY(const char, 0x00644f00);  // "HW_CAR.CPP (InitCarSteeringWheels)"
    if (gp4::thiscall_<0x0044f0a0, int>(self->Renderer, 0x39c0, 0x208, 0x142, 0, &stWheelVertexBuffer, where) < 0) {
        return;
    }
    if (gp4::thiscall_<0x0044f220, int>(self->Renderer, 0x738, 0x208, 0x65, 0, &DAT_00a4d69c, where) < 0) {
        gp4::thiscall_<0x0044f350, void>(self->Renderer, &stWheelVertexBuffer);
        stWheelVertexBuffer = 0;
        return;
    }
    uint32_t flags = self->Renderer->Flags18;
    self->Renderer->Flags18 = 0;
    gp4::thiscall_<0x0044f5c0, void>(self->Renderer);
    gp4::thiscall_<0x0044f4f0, void>(self->Renderer, GP4_ARRAY(const char, 0x00644ef8));  // ".\cars"
    stWheelTextureIndex = gp4::thiscall_<0x00450710, int>(self->Renderer, GP4_ARRAY(const char, 0x00644eec),
                                                          2, 0x7fffffff, 0x7fffffff, 0, 0, 0);
    gp4::thiscall_<0x0044f5e0, void>(self->Renderer);
    self->Renderer->Flags18 = flags & 0x38;
}
GP4_IMPL(0x0048b2c0, InitCarSteeringWheels,
         "cdecl(ptr[8]:{4:ptr[0x1000]:{4:ptr[0xc]:{8:ptr[0x10]:com=IDirect3DDevice8}, 0x18:u32, 0xb80:u32{=3}, 0xb84:u32{=2}, 0xb90:ptr[0x40]:{8:u32{=0}}@heap, 0xb94:ptr[0x18]:{8:u32{=0,1}, 0x14:u32{=0,1}}@heap, 0xb98:i32{=-1,0,1}, 0xb9c:i32{=-1,0,1}}}) -> void; gfields={0x00a4d698:u32{=0}, 0x00a4d69c:u32{=0}}; emu=skip:win32 GetFullPathNameA")
