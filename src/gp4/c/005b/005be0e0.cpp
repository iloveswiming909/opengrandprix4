#include <gp4/gp4.h>
#include <gp4/types/Class_005fa138.h>

// Vtable slot 7 of Class_005fa138: releases the two owned objects (when +0x15c is set), frees the
// list at +0x170, copies +0x5c4 from the parent at +0x5cc and releases the font at +0x138.
// FUNCTION: GP4 0x005be0e0
int32_t __fastcall FUN_005be0e0(Class_005fa138* self, void* /*edx*/) {
    self->field_14c = 0;
    if (GP4_FIELD(uint8_t, self, 0x15c) != 0) {
        void* obj = GP4_FIELD(void*, self, 0x150);
        if (obj != 0) {
            gp4::thiscall_<0x005cd720, int>(obj);
            void* o = GP4_FIELD(void*, self, 0x150);
            if (o != 0) {
                gp4::thiscall_<0x005ae990, int>(o);
                gp4::cdecl_<0x00446a60, void>(o);
            }
            GP4_FIELD(void*, self, 0x150) = 0;
        }
        obj = self->field_154;
        if (obj != 0) {
            gp4::thiscall_<0x005cd720, int>(obj);
            void* o = self->field_154;
            if (o != 0) {
                gp4::thiscall_<0x005ae990, int>(o);
                gp4::cdecl_<0x00446a60, void>(o);
            }
            self->field_154 = 0;
        }
    }
    uint8_t* node = GP4_FIELD(uint8_t*, self, 0x170);
    while (node != 0) {
        GP4_FIELD(uint32_t, self, 0x170) = *(uint32_t*)(node + 0x20);
        gp4::thiscall_<0x005cf6b0, int>(node);
        gp4::cdecl_<0x00446a60, void>(node);
        node = GP4_FIELD(uint8_t*, self, 0x170);
    }
    GP4_FIELD(uint32_t, self, 0x170) = 0;
    uint8_t* parent = (uint8_t*)self->field_5cc;
    if (parent == 0)
        GP4_FIELD(uint32_t, self, 0x5c4) = 0;
    else
        GP4_FIELD(uint32_t, self, 0x5c4) = *(uint32_t*)(parent + 0x5c4);
    uint32_t font = GP4_FIELD(uint32_t, self, 0x138);
    if (font != 0)
        gp4::thiscall_<0x0050a060, int>((void*)0x00b2ec28, font);
    return gp4::thiscall_<0x005cf590, int>((uint8_t*)self + 0xf4);
}
GP4_IMPL(0x005be0e0, FUN_005be0e0, "thiscall(ptr[0x5e0]:{0x138:u32[0..3], 0x150:nptr[0x40]:{0*4/4:nptr[16]:com=IDirect3DVertexBuffer8, 0x14:i32[0..3]}, 0x154:nptr[0x40]:{0*4/4:nptr[16]:com=IDirect3DVertexBuffer8, 0x14:i32[0..3]}, 0x15c:u8{=0,1}, 0x170:nptr[0x40]:{0x20:nptr[0x40]:{0x20:u32{=0}}}, 0x5cc:nptr[0x5d0]:bytes}) -> i32; globals=layout=d3ddev_00b2e808; comfail=off")
