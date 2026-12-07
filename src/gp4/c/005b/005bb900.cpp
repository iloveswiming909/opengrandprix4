#include <gp4/gp4.h>

typedef void(__fastcall* Slot1c)(void* self, void* edx);

#pragma pack(push, 1)
struct Unknown_005bb900 {
    uint8_t Unknown00[0x40];
    uint32_t* Vtable40;
    uint8_t Unknown44[0x5f4];
    uint8_t Flag638;
};
#pragma pack(pop)

// When the byte at +0x638 is set, runs 0x005cd720 on the object, calls virtual slot 0x1c of the
// sub-object at +0x40 and clears the byte.
// FUNCTION: GP4 0x005bb900
void __fastcall FUN_005bb900(Unknown_005bb900* self, void* /*edx*/) {
    if (self->Flag638 != 0) {
        gp4::thiscall_<0x005cd720, void>(self);
        ((Slot1c)self->Vtable40[0x1c / 4])((uint8_t*)self + 0x40, 0);
        self->Flag638 = 0;
    }
}
GP4_IMPL(0x005bb900, FUN_005bb900, "thiscall(ptr[0x640]:{0x638:u8{=0,1}, 0*4/4:nptr[16]:com=IDirect3DVertexBuffer8, 0x14:u32{=0}, 0x1c:u32{=0}, 0x40*4/4:ptr[0x100]:{0x1c:u32{=0x005cb680}}}) -> void; globals=layout=d3ddev_00b2e808; comfail=off; gfields={0x00b2e5b4:u32{=0}}")
