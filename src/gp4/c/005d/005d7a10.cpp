#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005d7a10_Sub { const uint32_t* Vptr00; };
#pragma pack(pop)

typedef int32_t(__thiscall* Slot_1c)(void* self);

// Runs 0x005cd720 on the sub-object at +0xe0, then calls virtual method +0x1c of the object at +0x120.
// FUN_005d7a10 returns what that method leaves in eax.
// FUNCTION: GP4 0x005d7a10
int32_t __fastcall FUN_005d7a10(uint8_t* self, void* /*edx*/) {
    gp4::thiscall_<0x005cd720, void>(self + 0xe0);
    Unknown_005d7a10_Sub* sub = reinterpret_cast<Unknown_005d7a10_Sub*>(self + 0x120);
    return ((Slot_1c)sub->Vptr00[0x1c / 4])(sub);
}
GP4_IMPL(0x005d7a10, FUN_005d7a10, "thiscall(ptr[0x200]:{0xe0:nptr[16]:com=IDirect3DVertexBuffer8, 0xf4:u32{=0,1}, 0x120:ptr[0x40]:{0x1c:u32{=0x005cb680}}}) -> i32; globals=layout=d3ddev_00b2e808; comfail=off")
