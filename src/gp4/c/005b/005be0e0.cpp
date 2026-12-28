#include <gp4/gp4.h>
#include <gp4/types/Class_005fa138.h>

// Vtable slot 7 of Class_005fa138: releases the two owned objects (when +0x15c is set), frees the
// list at +0x170, copies +0x5c4 from the parent at +0x5cc and releases the font at +0x138.
// Callers can read edx after the call, so edx is passed along every call and returned with the result.
// FUNCTION: GP4 0x005be0e0
uint64_t __fastcall FUN_005be0e0(Class_005fa138* self, uint32_t edx) {
    self->field_14c = 0;
    if (self->field_15c != 0) {
        void* obj = self->field_150;
        if (obj != 0) {
            edx = static_cast<uint32_t>(reinterpret_cast<uint64_t(__fastcall*)(void*, uint32_t)>(0x005cd720)(obj, edx) >> 32);
            void* o = self->field_150;
            if (o != 0) {
                edx = static_cast<uint32_t>(reinterpret_cast<uint64_t(__fastcall*)(void*, uint32_t)>(0x005ae990)(o, edx) >> 32);
                edx = static_cast<uint32_t>(gp4::cdecl_<0x00446a60, uint64_t>(o) >> 32);
            }
            self->field_150 = 0;
        }
        obj = self->field_154;
        if (obj != 0) {
            edx = static_cast<uint32_t>(reinterpret_cast<uint64_t(__fastcall*)(void*, uint32_t)>(0x005cd720)(obj, edx) >> 32);
            void* o = self->field_154;
            if (o != 0) {
                edx = static_cast<uint32_t>(reinterpret_cast<uint64_t(__fastcall*)(void*, uint32_t)>(0x005ae990)(o, edx) >> 32);
                edx = static_cast<uint32_t>(gp4::cdecl_<0x00446a60, uint64_t>(o) >> 32);
            }
            self->field_154 = 0;
        }
    }
    uint8_t* node = static_cast<uint8_t*>(self->field_170);
    while (node != 0) {
        self->field_170 = *reinterpret_cast<void**>(node + 0x20);
        edx = static_cast<uint32_t>(reinterpret_cast<uint64_t(__fastcall*)(void*, uint32_t)>(0x005cf6b0)(node, edx) >> 32);
        edx = static_cast<uint32_t>(gp4::cdecl_<0x00446a60, uint64_t>(node) >> 32);
        node = static_cast<uint8_t*>(self->field_170);
    }
    self->field_170 = nullptr;
    const Class_005fa138* parent = static_cast<const Class_005fa138*>(self->field_5cc);
    if (parent == 0)
        self->field_5c4 = 0;
    else
        self->field_5c4 = parent->field_5c4;
    uint32_t font = self->field_138;
    if (font != 0)
        edx = static_cast<uint32_t>(reinterpret_cast<uint64_t(__fastcall*)(void*, uint32_t, uint32_t)>(0x0050a060)(reinterpret_cast<void*>(0x00b2ec28), edx, font) >> 32);
    return reinterpret_cast<uint64_t(__fastcall*)(void*, uint32_t)>(0x005cf590)(&self->member_0f4, edx);
}
GP4_IMPL(0x005be0e0, FUN_005be0e0, "thiscall(ptr[0x5e0]:{0x138:u32[0..3], 0x150:nptr[0x40]:{0*4/4:nptr[16]:com=IDirect3DVertexBuffer8, 0x14:i32[0..3]}, 0x154:nptr[0x40]:{0*4/4:nptr[16]:com=IDirect3DVertexBuffer8, 0x14:i32[0..3]}, 0x15c:u8{=0,1}, 0x170:nptr[0x40]:{0x20:nptr[0x40]:{0x20:u32{=0}}}, 0x5cc:nptr[0x5d0]:bytes}) -> i32; globals=layout=d3ddev_00b2e808; comfail=off")
