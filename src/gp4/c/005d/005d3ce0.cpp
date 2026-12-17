#include <gp4/gp4.h>
#include <gp4/types/Class_005fa7d4.h>

// Releases the three embedded members (0x005cd720), clears the flag at +0x7a8, destroys the element array at
// +0x798 (count at +0x7a0, 0x5e4-byte elements, array-delete cookie at -4) and calls slot 7 (+0x1c) of the +0x1a8 member.
// FUNCTION: GP4 0x005d3ce0
int32_t __fastcall FUN_005d3ce0(Class_005fa7d4* self) {
    gp4::thiscall_<0x005cd720, int32_t>(&self->member_124);
    gp4::thiscall_<0x005cd720, int32_t>(&self->member_0e4);
    gp4::thiscall_<0x005cd720, int32_t>(&self->member_164);
    GP4_FIELD(uint8_t, self, 0x7a8) = 0;
    if (GP4_FIELD(uint32_t, self, 0x798) != 0) {
        for (int i = 0; i < GP4_FIELD(int32_t, self, 0x7a0); i++) {
            gp4::thiscall_<0x005d27b0, int32_t>(reinterpret_cast<uint8_t*>(GP4_FIELD(uint32_t, self, 0x798)) + i * 0x5e4);
        }
        uint32_t arr = GP4_FIELD(uint32_t, self, 0x798);
        if (arr != 0) {
            gp4::stdcall_<0x005dbbb0, int32_t>(arr, 0x5e4, *reinterpret_cast<uint32_t*>(arr - 4), 0x005c8c80);
            gp4::cdecl_<0x00446a60, int32_t>(arr - 4);
        }
        GP4_FIELD(uint32_t, self, 0x798) = 0;
        GP4_FIELD(uint32_t, self, 0x7a0) = 0;
    }
    const uint32_t* vt = *reinterpret_cast<const uint32_t* const*>(&self->member_1a8);
    return reinterpret_cast<int32_t(__fastcall*)(void*, void*)>(vt[7])(&self->member_1a8, nullptr);
}
GP4_IMPL(0x005d3ce0, FUN_005d3ce0, "thiscall(ptr[0x820]:{0xe4:nptr[16]:com=IDirect3DVertexBuffer8, 0xf8:u32{=0}, 0x100:u32{=0}, 0x124:nptr[16]:com=IDirect3DVertexBuffer8, 0x138:u32{=0}, 0x140:u32{=0}, 0x164:nptr[16]:com=IDirect3DVertexBuffer8, 0x178:u32{=0}, 0x180:u32{=0}, 0x1a8:u32{=0x005fa138}, 0x798:nptr[0x1000]+4:{0:u32{=0}, 4:ptr[0x40]:{0x1c:u32{=0x005cb680}}, 0x5e8:ptr[0x40]:{0x1c:u32{=0x005cb680}}}, 0x7a0:u32{=0,1,2}}) -> i32; globals=layout=d3ddev_00b2e808; comfail=off; gfields={0x00b2e5b4:u32{=0}}")
