#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Device_0044a280 {
    uint8_t Unknown00[4];
    void* Parent04;
    uint8_t Unknown08[8];
    int32_t State10;
    int32_t Flags14;
    int32_t Value18;
    uint8_t Unknown1c[0x53c];
    uint8_t Count558;
    uint8_t Count559;
    uint8_t Unknown55a[0x256e];
    int32_t Blit2ac8;
    uint8_t Unknown2acc[0x90];
    uint32_t Limit2b5c;
    uint32_t Limit2b60;
    uint32_t Limit2b64;
};
#pragma pack(pop)

// FUNCTION: GP4 0x0044a280
void __fastcall CGP4DEVICE_RENDERBLIT(Device_0044a280* self, void* /*edx*/, int32_t a, int32_t b, int32_t c) {
    self->State10 = a;
    self->Flags14 = b;
    self->Value18 = c;
    gp4::thiscall_<0x0044a510, int>(self);
    uint32_t n = self->Limit2b64;
    if (n > 8) n = 8;
    self->Count558 = (uint8_t)n;
    n = self->Limit2b60;
    if (n > 8) n = 8;
    self->Count559 = (uint8_t)n;
    gp4::cdecl_<0x0045e7e0, uint32_t>((uint32_t)(uintptr_t)self);
    if (self->Blit2ac8 == 0) {
        gp4::thiscall_<0x0044f0a0, int>(self->Parent04, 0xa8, 0x208, 0x144, 0, &self->Blit2ac8,
                                        &GP4_ARRAY(const char, 0x0063e320)[0]);
    }
}
GP4_IMPL(0x0044a280, CGP4DEVICE_RENDERBLIT, "thiscall(ptr[0x3000]:{4:ptr[0xc00]:{4:ptr[0x20]:{8:ptr[16]:com=IDirect3DDevice8}, 0xb80:u32{=2}, 0xb90:ptr[0x40]:u32{=0}, 0xb98:u32{=0xffffffff}}, 8:ptr[16]:com=IDirect3DDevice8, 0x558:u8[0..8], 0x2b60:u32[0..12], 0x2b64:u32[0..12], 0x2ac8:u32{=0,1}}, u32{=1}, u32{=0x40,0x41}, i32) -> void")
// lead re-verify 2026-12-22 after #156 (GetDeviceCaps mocks)
