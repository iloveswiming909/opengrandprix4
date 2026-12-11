#include <gp4/gp4.h>

// Destructor body: stamps the vptr, releases the two owned objects at +4 (slot 0x18) and +8 (slot 0x28),
// clearing each pointer, then runs the base body.
// FUNCTION: GP4 0x005b1990
void __fastcall FUN_005b1990(uint8_t* self, void* /*edx*/) {
    *(uint32_t*)self = 0x005f9e7c;
    uint8_t* a = *(uint8_t**)(self + 4);
    if (a != 0) {
        (*(void(__fastcall**)(void*, void*, int))(*(uint8_t**)a + 0x18))(a, 0, 1);
        *(uint32_t*)(self + 4) = 0;
    }
    uint8_t* b = *(uint8_t**)(self + 8);
    if (b != 0) {
        (*(void(__fastcall**)(void*, void*, int))(*(uint8_t**)b + 0x28))(b, 0, 1);
        *(uint32_t*)(self + 8) = 0;
    }
    gp4::thiscall_<0x005b4290, void>(self);
}
GP4_IMPL(0x005b1990, FUN_005b1990, "thiscall(ptr[0x20]:{4:nptr[0x10]:{0:ptr[0x40]:{0x18:u32{=0x0046b3c0}}}, 8:nptr[0x10]:{0:ptr[0x40]:{0x28:u32{=0x0046b3c0}}}, 0xc:nptr[0x10]:{0:ptr[0x40]:{0x2c:u32{=0x0046b3c0}}}}) -> void")
