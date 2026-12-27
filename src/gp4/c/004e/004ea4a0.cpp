#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Object_004ea4a0 {
    uint32_t param_00;
    uint8_t pad_04[0x14];
    uint32_t init_18;
    uint32_t mode_1c;
    uint32_t parent_20;
    uint8_t pad_24[8];
    uint8_t param_2c;
    uint8_t pad_2d[3];
    uint32_t param_30;
    uint32_t param_34;
    uint32_t param_38;
    uint8_t pad_3c[0x893c];
    uint32_t init_8978;
    uint8_t pad_897c[8];
    uint32_t transform_8984[17];
    uint8_t pad_89c8[0x20];
    uint32_t vertexRecord_89e8;
    uint32_t indexBuffer_89ec;
};
#pragma pack(pop)

#define g_bCrewSys_TeamPitCrewMode GP4_GLOBAL(uint8_t, 0x00aa1b54)

typedef void (__stdcall *OutputDebugStringA_t)(const char* text);

// FUNCTION: GP4 0x004ea4a0
int32_t __fastcall FUN_004ea4a0(Object_004ea4a0* self, void* /*edx*/, uint32_t arg0, uint32_t arg1,
                                uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5) {
    self->vertexRecord_89e8 = 0;
    self->indexBuffer_89ec = 0;
    self->init_18 = 0;
    self->init_8978 = 0;
    self->param_30 = arg5;
    self->mode_1c = (g_bCrewSys_TeamPitCrewMode == 0) ? 1 : 0;
    self->param_00 = arg0;
    self->parent_20 = arg1;
    self->param_38 = arg3;
    self->param_34 = arg2;
    self->param_2c = static_cast<uint8_t>(arg4);
    for (int i = 0; i < 0x11; ++i) {
        self->transform_8984[i] = 0;
    }
    self->transform_8984[0] = 0x3f800000u;
    self->transform_8984[1] = 0x3f800000u;
    self->transform_8984[2] = 0x3f800000u;
    self->transform_8984[3] = 0x3f800000u;
    self->transform_8984[4] = 0x3f4ccccdu;
    self->transform_8984[5] = 0x3f4ccccdu;
    self->transform_8984[6] = 0x3f4ccccdu;
    self->transform_8984[7] = 0x3f4ccccdu;

    if (gp4::thiscall_<0x004eedf0, int32_t>(self) != 0) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x00664880));
        return static_cast<int32_t>(0x80004005u);
    }
    if (gp4::thiscall_<0x004edc30, int32_t>(self) == 0) {
        return 0;
    }
    GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x00664858));
    return static_cast<int32_t>(0x80004005u);
}
GP4_IMPL(0x004ea4a0, FUN_004ea4a0, "thiscall(ptr[0x8a00]:bytes, i32, ptr[0x10]:{4:ptr[0xbb0]:{4:ptr[0x10]:{8:ptr[0x10]:com=IDirect3DDevice8}, 0xb80:u32{=2}, 0xb84:u32{=2}, 0xb90:ptr[0x18]:{8:u32{=0,1}}@heap, 0xb94:ptr[0x18]:{8:u32{=0,1}, 0x14:u32{=0,1}}@heap, 0xb98:i32{=-1,0,1}, 0xb9c:i32{=-1,0,1}}}, i32, i32, i32, i32) -> i32; gfields={0x00aa1b54:u8{=0,1}, 0x00a539bc:ptr[0x190]:{*bytes, 0x183:u8{=0,1}, 0x188:ptr[0x40]:{0x38:ptr[0x300]:f32}}}; allocfail=1; comfail=off:IDirect3DIndexBuffer8::Lock")
