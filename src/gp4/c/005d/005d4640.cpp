#include <gp4/gp4.h>
#include <gp4/types/Class_005fa8cc.h>

#define g_apGuiScreenById GP4_ARRAY(uint8_t*, 0x00b35afc)
#define g_apGuiControlById GP4_ARRAY(uint8_t*, 0x00b3d52c)

// Vtable slot 17 of Class_005fa8cc: refreshes the gadget (slot 12), resolves the two linked controls
// (+0x168, +0x16c), recomputes the split rectangles and sets up the two embedded members.
// FUNCTION: GP4 0x005d4640
float __fastcall FUN_005d4640(Class_005fa8cc* self, void* /*edx*/) {
    typedef void (__fastcall* Slot30)(Class_005fa8cc*, void*);
    (*reinterpret_cast<Slot30* const*>(self))[0x30 / 4](self, 0);

    int32_t link = GP4_FIELD(int32_t, self, 0x168);
    GP4_FIELD(int32_t, self, 0x174) = 0;
    if (link != 0) {
        if (self->field_170 == 1) {
            GP4_FIELD(uint32_t, self, 0x1b4) = GP4_FIELD(uint32_t, g_apGuiControlById[link], 0x8c);
            GP4_FIELD(uint32_t, self, 0x1b8) = GP4_FIELD(
                uint32_t, g_apGuiScreenById[GP4_FIELD(int32_t, g_apGuiControlById[link], 0xfc)], 0x24);
        } else {
            GP4_FIELD(uint32_t, self, 0x1b4) = GP4_FIELD(uint32_t, g_apGuiControlById[link], 0x90);
            GP4_FIELD(uint32_t, self, 0x1b8) = GP4_FIELD(
                uint32_t, g_apGuiScreenById[GP4_FIELD(int32_t, g_apGuiControlById[link], 0xfc)], 0x28);
        }
        GP4_FIELD(uint8_t*, self, 0x160) = g_apGuiControlById[link];
    }
    int32_t other = GP4_FIELD(int32_t, self, 0x16c);
    if (other != 0) {
        GP4_FIELD(uint8_t*, self, 0x164) = g_apGuiControlById[other];
    }

    gp4::thiscall_<0x005d5140, void>(self);  // Gadget_SplitRect
    gp4::thiscall_<0x005d50e0, void>(self);

    gp4::thiscall_<0x005cd2c0, int>(&self->member_0e0, 0, self->field_54[4], self->field_54[5],
                                    self->field_54[6], self->field_54[7], self->field_54[0],
                                    self->field_178, self->field_17c, 1, 1);
    gp4::thiscall_<0x005cd6f0, int>(&self->member_0e0, self->field_18c);

    gp4::thiscall_<0x005cd2c0, int>(&self->member_120, 0, GP4_FIELD(uint32_t, self, 0x198),
                                    GP4_FIELD(uint32_t, self, 0x19c), GP4_FIELD(uint32_t, self, 0x1a0),
                                    GP4_FIELD(uint32_t, self, 0x1a4), self->field_54[1],
                                    self->field_180, self->field_184, 1, 1);
    gp4::thiscall_<0x005cd6f0, int>(&self->member_120, self->field_194);

    return gp4::thiscall_<0x005ced80, float>(self);  // result stays in st0
}
GP4_IMPL(0x005d4640, FUN_005d4640, "thiscall(ptr[0x1dc]:{0:u32{=0x005fa8cc}, 0x54*8/4:i32[0..3], 0x84:f32, 0x88:f32, 0x8c:f32, 0x90:f32, 0x168:i32{=0,1,2}, 0x16c:i32{=0,1,2}, 0x170:i32{=0,1}, 0x174:f32, 0x178:i32{=0}, 0x17c:i32[0..3], 0x180:i32{=0}, 0x184:i32[0..3], 0x18c:i32{=0}, 0x194:i32{=0}, 0x198*4/4:i32[0..3], 0xe0:u32{=0}, 0x100:f32{=0.25,0.5,1.0}, 0x104:f32{=0.25,0.5,1.0}, 0x108:u32{=0}, 0x120:u32{=0}, 0x140:f32{=0.25,0.5,1.0}, 0x144:f32{=0.25,0.5,1.0}, 0x148:u32{=0}, 0x1a8:f32, 0x1ac:f32, 0x1b4:f32, 0x1b8:f32}) -> f32; gfields={0x00b3d52c*3/4:ptr[0x200]:{0x8c:f32, 0x90:f32, 0xfc:u32{=0,1}}, 0x00b35afc*2/4:ptr[0x40]:{0x24:f32, 0x28:f32}}; globals=layout=d3ddev_00b2e808; comfail=off:IDirect3DVertexBuffer8::Lock")
