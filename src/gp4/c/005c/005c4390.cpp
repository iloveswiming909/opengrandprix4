#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005c4390 { uint8_t Unknown00[0xc]; uint8_t* First0c; };
#pragma pack(pop)

// Runs 0x005bc880 on the sub-object at +0x10, then runs 0x005c3e90 on every node of the list that starts at
// +0xc (next link at +0x630).
// FUNCTION: GP4 0x005c4390
void __fastcall FUN_005c4390(Unknown_005c4390* self, void* /*edx*/) {
    gp4::thiscall_<0x005bc880, void>((uint8_t*)self + 0x10);
    uint8_t* node = self->First0c;
    while (node != 0) {
        gp4::thiscall_<0x005c3e90, void>(node);
        node = *(uint8_t**)(node + 0x630);
    }
}
GP4_IMPL(0x005c4390, FUN_005c4390, "thiscall(ptr[0x40]:{0xc:nptr[0x640]:{0x630:nptr[0x640]:{0x630:u32{=0}}}}) -> void; globals=layout=d3ddev_00b2e808; comfail=off")
