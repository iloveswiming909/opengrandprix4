#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005c8d90 {
    uint8_t* Items00;
    uint8_t Unknown04[0xc];
    int32_t Count10;
};
#pragma pack(pop)

// Calls 0x005d27a0 (a jump through vtable slot +8) on each of the Count10 records (stride 0x5e4) of the array
// at +0; returns the count. Test records carry vptr -> table whose slot +8 is the no-argument stub 0x005cb680.
// FUNCTION: GP4 0x005c8d90
int32_t __fastcall FUN_005c8d90(Unknown_005c8d90* self, void* /*edx*/) {
    int32_t i = 0;
    int32_t count = self->Count10;
    if (count > 0) {
        int32_t offset = 0;
        do {
            gp4::thiscall_<0x005d27a0, void>(self->Items00 + offset);
            count = self->Count10;
            i++;
            offset += 0x5e4;
        } while (i < count);
    }
    return count;
}
GP4_IMPL(0x005c8d90, FUN_005c8d90, "thiscall(ptr[0x20]:{0:ptr[0x1800]:{0:ptr[0x40]:{8:u32{=0x005cb680}}, 0x5e4:ptr[0x40]:{8:u32{=0x005cb680}}, 0xbc8:ptr[0x40]:{8:u32{=0x005cb680}}}, 0x10:i32[-1..3]}) -> i32")
