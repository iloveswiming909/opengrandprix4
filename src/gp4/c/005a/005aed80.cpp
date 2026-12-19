#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005aed80 {
    uint8_t Unknown00[4];
    int32_t Mode4;
    int32_t Count8;
    uint8_t Unknown0C[0xc];
    int32_t** Tables18;
    uint8_t Unknown1C[0xc];
    uint8_t* Flags28;
    uint8_t* Flags2C;
};
#pragma pack(pop)

// FUNCTION: GP4 0x005aed80
int32_t __fastcall FUN_005aed80(Unknown_005aed80* self, void* /*edx*/, int32_t index, int32_t acc) {
    if (self->Count8 <= index) return acc;
    int32_t* t = (int32_t*)self->Tables18;
    uint8_t* a = (uint8_t*)(t[0] + index * 5);
    uint8_t f = (self->Mode4 == 1) ? self->Flags28[index * 2] : a[3];
    if (f == 1) return 10000;
    int8_t next = (int8_t)a[2];
    acc += a[0] * 50;
    if (a[2] != 0xff) {
        uint8_t* b = (uint8_t*)(t[1] + next * 4);
        f = (self->Mode4 == 1) ? self->Flags2C[next * 2] : b[2];
        if (f == 1) return 10000;
        acc += b[0] * 50;
        if (b[1] != 0xff) acc += *(uint8_t*)(t[2] + (int8_t)b[1]) * 50;
    }
    return acc;
}
GP4_IMPL(0x005aed80, FUN_005aed80, "thiscall(ptr[0x40]:{4:u32{=0,1,2}, 8:i32[0..6], 0x18:ptr[0x10]:{0:ptr[0x400]:bytes, 4:ptr[0x400]:bytes, 8:ptr[0x400]:bytes}, 0x28:ptr[0x400]:bytes, 0x2c:ptr[0x400]:bytes}, i32[0..8], i32) -> i32")
