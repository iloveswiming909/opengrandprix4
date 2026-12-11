#include <gp4/gp4.h>
#include <gp4/types/Class_005fa228.h>

// Destructor body of Class_005fa228 (SEH-protected): stores the vtable, frees the two singly linked lists
// of nodes (heads at +0x28c / +0x290, next pointer at node+0x30; each node is cleaned by 0x005c43e0 and
// freed by 0x00446a60), then tears down the members in reverse order and runs the base destructor body
// 0x005ce1a0. Fields the header leaves as padding are reached with GP4_FIELD.
// FUNCTION: GP4 0x005c4fb0
void __fastcall FUN_005c4fb0(Class_005fa228* self, void* /*edx*/) {
    self->vtable = reinterpret_cast<const void*>(0x005fa228);
    uint8_t* node = GP4_FIELD(uint8_t*, self, 0x28c);
    while (node != nullptr) {
        uint8_t* next = GP4_FIELD(uint8_t*, node, 0x30);
        gp4::thiscall_<0x005c43e0, int>(node);
        gp4::cdecl_<0x00446a60, int>(node);
        node = next;
    }
    node = GP4_FIELD(uint8_t*, self, 0x290);
    while (node != nullptr) {
        uint8_t* next = GP4_FIELD(uint8_t*, node, 0x30);
        gp4::thiscall_<0x005c43e0, int>(node);
        gp4::cdecl_<0x00446a60, int>(node);
        node = next;
    }
    gp4::thiscall_<0x005c6400, int>(self);
    GP4_FIELD(uint8_t, self, 0x378) = 0;
    gp4::cdecl_<0x005ae990, void>();
    gp4::stdcall_<0x005dbbb0, int>(reinterpret_cast<uint8_t*>(self) + 0x2e4, 0xc, 9, 0x005ae990);
    gp4::thiscall_<0x005bc2f0, int>(&self->member_260);
    gp4::thiscall_<0x005bc2f0, int>(&self->member_22c);
    gp4::thiscall_<0x005bc2f0, int>(&self->member_200);
    gp4::thiscall_<0x005bc2f0, int>(&self->member_1d4);
    gp4::thiscall_<0x005bc2f0, int>(&self->member_1a8);
    gp4::thiscall_<0x005ae990, int>(&self->member_168);
    gp4::thiscall_<0x005ae990, int>(&self->member_128);
    gp4::thiscall_<0x005ce1a0, void>(self);
}
#define P_ "nptr[0x40]:{0:ptr[0x40]:{0:u32{=0x0046b3c0}, 0x1c:u32{=0x005cb680}}}"
#define L_ "nptr[0x40]:{0x2c:u32{=0}, 0x30:u32{=0}}"
#define H_ "nptr[0x40]:{0x2c:u32{=0}, 0x30:" L_ "}"
GP4_IMPL(0x005c4fb0, FUN_005c4fb0, "thiscall(ptr[0x3e0]:{0xd0*4/4:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, 0x104:nptr[0x80]:{0:nptr[0x80]:{8:u32{=0}}, 0x3c:nptr[0x80]:{0:nptr[0x80]:{8:u32{=0}}, 0x3c:u32{=0}}}, 0x28c:" H_ ", 0x290:" H_ ", 0x2e4:" P_ ", 0x2e8:" P_ ", 0x2f0:" P_ ", 0x2f4:" P_ ", 0x2fc:" P_ ", 0x300:" P_ ", 0x308:" P_ ", 0x30c:" P_ ", 0x314:" P_ ", 0x318:" P_ ", 0x320:" P_ ", 0x324:" P_ ", 0x32c:" P_ ", 0x330:" P_ ", 0x338:" P_ ", 0x33c:" P_ ", 0x344:" P_ ", 0x348:" P_ "}) -> void; globals=layout=d3ddev_00b2e808; comfail=off")
