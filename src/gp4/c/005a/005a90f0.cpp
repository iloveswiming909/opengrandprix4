#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005a90f0 {
    uint32_t* Vtable;
    uint8_t Unknown04[0xb4];
    uint32_t Value[12];
};
#pragma pack(pop)

// FUNCTION: GP4 0x005a90f0
int32_t __fastcall FUN_005a90f0(Unknown_005a90f0* self, void* /*edx*/, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8, uint32_t a9, uint32_t a10, uint32_t a11) {
    self->Value[0] = a0;
    self->Value[1] = a1;
    self->Value[2] = a2;
    self->Value[3] = a3;
    self->Value[4] = a4;
    self->Value[5] = a5;
    self->Value[6] = a6;
    self->Value[7] = a7;
    self->Value[8] = a8;
    self->Value[9] = a9;
    self->Value[10] = a10;
    self->Value[11] = a11;
    ((void(__fastcall*)(Unknown_005a90f0*, void*))self->Vtable[0xd8 / 4])(self, nullptr);
    return 0;
}
GP4_IMPL(0x005a90f0, FUN_005a90f0, "thiscall(ptr[0x100]:{0:ptr[0x100]:{0xd8:u32{=0x005cb680}}}, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32) -> i32")
