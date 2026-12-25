#include <gp4/gp4.h>

// Asks the object in slot 0xbc of the table at 0x00b471c4 for a selection (virtual slot +0x44) and passes
// the matching factor (1.3, 0.15, 0.38, 0.61) to 0x005b57b0; then runs 0x005bc880 if the byte at +0x30 is set.
// FUNCTION: GP4 0x005b5700
void __fastcall FUN_005b5700(uint8_t* self) {
    int32_t selection = static_cast<int32_t>(reinterpret_cast<intptr_t>(self));
    void* obj = reinterpret_cast<void*>(
        gp4::thiscall_<0x005bcd00, int32_t>(reinterpret_cast<void*>(GP4_GLOBAL(uint32_t, 0x00b471c4)), 0xbc));
    typedef void(__fastcall * Slot44)(void*, void*, int32_t*);
    (*reinterpret_cast<Slot44**>(obj))[0x44 / 4](obj, 0, &selection);
    switch (selection) {
    case 0:
        gp4::thiscall_<0x005b57b0, void>(self, 0x3fa66666, 0);
        break;
    case 1:
        gp4::thiscall_<0x005b57b0, void>(self, 0x3e19999a, 0);
        break;
    case 2:
        gp4::thiscall_<0x005b57b0, void>(self, 0x3ec28f5c, 0);
        break;
    case 3:
        gp4::thiscall_<0x005b57b0, void>(self, 0x3f1c28f6, 0);
        break;
    }
    if (self[0x30] != 0) {
        gp4::thiscall_<0x005bc880, void>(self);
    }
}
GP4_IMPL(0x005b5700, FUN_005b5700, "thiscall(ptr[0x40]:{0:i32[-1..4], 4:f32[-100..100], 8:f32[-100..100], 0x20:nptr[16]:com=IDirect3DVertexBuffer8, 0x24:i32[0..3], 0x30:u8{=0,1}}) -> void; globals=layout=d3ddev_00b2e808; gfields={0x00b471c4:ptr[0x400]:{0x300:ptr[0x80]:{0:ptr[0x80]:{0x44:u32{=0x005d0910}}, 0x10:u32{=0x1d,0x1d,0x1d,1}, 0x18:u32{=0,1,2,3,4}}}}; comfail=off")
