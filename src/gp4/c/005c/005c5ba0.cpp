#include <gp4/gp4.h>
#include <gp4/types/Class_005fa228.h>

// Stores value at +0x74[which] (and +0x54[which] when keep is set), then refreshes what depends on it.
// FUNCTION: GP4 0x005c5ba0
void __fastcall FUN_005c5ba0(Class_005fa228* self, void* /*edx*/, int32_t which, uint32_t value, uint8_t keep) {
    if (keep) {
        self->field_54[which] = value;
    }
    self->field_74[which] = value;
    switch (which) {
    case 3: {
        int32_t result = gp4::thiscall_<0x005ce2b0, int32_t>(self, self->field_54[3], 0.4f);
        GP4_FIELD(int32_t, self, 0x258) = result;
        gp4::thiscall_<0x005ce020, void>(&self->member_168, result);
        gp4::thiscall_<0x005bc7f0, void>(&self->member_1a8, self->field_54[3]);
        gp4::thiscall_<0x005bc7f0, void>(&self->member_1d4, self->field_54[3]);
        gp4::thiscall_<0x005bc7f0, void>(&self->member_200, self->field_54[3]);
        gp4::thiscall_<0x005bc7f0, void>(&self->member_22c, self->field_54[3]);
        break;
    }
    case 1: {
        GP4_FIELD(int32_t, self, 0x25c) = gp4::thiscall_<0x005ce2b0, int32_t>(self, self->field_54[1], 0.5f);
        gp4::thiscall_<0x005bc7f0, void>(&self->member_260, self->field_54[1]);
        for (uint8_t* node = GP4_FIELD(uint8_t*, self, 0x104); node; node = GP4_FIELD(uint8_t*, node, 0x3c)) {
            gp4::thiscall_<0x0050a060, void>(node, self);
        }
        gp4::thiscall_<0x005c69b0, void>(self, 0);
        gp4::thiscall_<0x005c69b0, void>(self, 1);
        break;
    }
    case 0:
        gp4::thiscall_<0x005ce020, void>(&self->member_128, self->field_74[0]);
        break;
    }
}
GP4_IMPL(0x005c5ba0, FUN_005c5ba0, "thiscall(ptr[0x400]:{0:u32{=0x005fa228}, 0x54*8/4:u32[0..3],0x104:nptr[0x40]:{0x3c:nptr[0x40]:{0x3c:u32{=0}}}, 0x128:u32{=0}, 0x28c:u32{=0}, 0x290:u32{=0}, 0x3cc:u8{=1}, 0x168:u32{=0}, 0x1a8:i32[-1..1], 0x1c8:nptr[16]:com=IDirect3DVertexBuffer8, 0x1d4:i32[-1..1], 0x1f4:nptr[16]:com=IDirect3DVertexBuffer8, 0x200:i32[-1..1], 0x220:nptr[16]:com=IDirect3DVertexBuffer8, 0x22c:i32[-1..1], 0x24c:nptr[16]:com=IDirect3DVertexBuffer8, 0x260:i32[-1..1], 0x280:nptr[16]:com=IDirect3DVertexBuffer8}, i32{=0,1,2,3}, u32[0..3], u8{=0,1}) -> void")
