#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005cb4d0 {
    uint8_t Unknown00[4];
    int32_t Value04;
    int32_t Index08;
    uint8_t Unknown0c[0xc];
    int32_t Capacity18;
    int32_t Length1c;
    uint8_t Unknown20[4];
    uint16_t* Text24;
};
#pragma pack(pop)

// Copies a wide string from the table at 0x00b36ac0 (length 0x005b90c0, data 0x005b8f60), clipped to the capacity at
// +0x18, into the buffer at +0x24, terminates it and hands the buffer to 0x005b7bf0 with code 9.
// FUNCTION: GP4 0x005cb4d0
int32_t __fastcall FUN_005cb4d0(Unknown_005cb4d0* self, void* /*edx*/, int32_t key, int32_t unused)
{
    int32_t len = gp4::thiscall_<0x005b90c0, int32_t>(reinterpret_cast<void*>(0x00b36ac0), key);
    if (len > self->Capacity18) {
        len = self->Capacity18;
    }
    self->Length1c = len;
    const uint8_t* src = reinterpret_cast<const uint8_t*>(gp4::thiscall_<0x005b8f60, int32_t>(reinterpret_cast<void*>(0x00b36ac0), key));
    uint8_t* dst = reinterpret_cast<uint8_t*>(self->Text24);
    for (int32_t i = 0; i < len * 2; ++i) {
        dst[i] = src[i];
    }
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(self->Text24) + len * 2) = 0;
    return gp4::stdcall_<0x005b7bf0, int32_t>(9, self->Index08, &self->Text24,
                                              GP4_ARRAY(int32_t, 0x00b2f494)[self->Index08], self->Value04);
}
GP4_IMPL(0x005cb4d0, FUN_005cb4d0, "thiscall(ptr[0x40]:{0x4:u32[0..9], 0x8:u32[0..3], 0x18:u32[0..16], 0x24:ptr[0x40]:bytes}, i32[0..3], i32{=1}) -> i32; gfields={0x00b36b0c*4/4:nptr[0x20]:{0:ptr[0x40]:bytes, 8:u32[0..40]}}")
