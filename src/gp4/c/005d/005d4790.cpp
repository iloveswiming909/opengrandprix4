#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa8cc.h>

#define DAT_009ed5b8 GP4_GLOBAL(int32_t, 0x009ed5b8)
#define DAT_009ed5bc GP4_GLOBAL(int32_t, 0x009ed5bc)

typedef void(__fastcall* Slot12Fn)(Class_005fa8cc* self, void* edx);

// Sets up the object from 17 arguments, derives the two margins (argument 13 over each screen dimension),
// lays it out (vtable slot 12, then the split and position helpers) and initialises the two embedded images.
// FUNCTION: GP4 0x005d4790
void __fastcall FUN_005d4790(Class_005fa8cc* self, void* /*edx*/, uint32_t a0, uint32_t a1, uint32_t a2,
                             uint32_t a3, uint32_t a4, uint32_t a5, int32_t a6, uint32_t a7, int32_t a8,
                             uint32_t a9, int32_t a10, uint32_t a11, uint32_t a12, int32_t a13, uint32_t a14,
                             uint32_t a15, uint8_t a16) {
    using namespace gp4::x87;
    GP4_FIELD(uint32_t, self, 0x2c) = a0;
    self->field_28 = a1;
    self->field_170 = a6;
    self->field_54[4] = a2;
    self->field_54[5] = a3;
    self->field_54[6] = a4;
    self->field_54[7] = a5;
    self->field_178 = a7;
    self->field_17c = a8;
    self->field_180 = a9;
    self->field_184 = a10;
    GP4_FIELD(float, self, 0x1a8) = narrow_f32(ext_i32(a13) / ext_i32(DAT_009ed5b8));
    GP4_FIELD(int32_t, self, 0x1c4) = a13;
    GP4_FIELD(uint32_t, self, 0x1b4) = a11;
    GP4_FIELD(uint32_t, self, 0x1b8) = a12;
    self->field_54[0] = a14;
    GP4_FIELD(uint8_t, self, 0x1d9) = a16;
    GP4_FIELD(uint32_t, self, 0x174) = 0;
    GP4_FIELD(uint32_t, self, 0x1c0) = 1;
    self->field_54[1] = a15;
    GP4_FIELD(float, self, 0x1ac) = narrow_f32(ext_i32(a13) / ext_i32(DAT_009ed5bc));
    (*reinterpret_cast<Slot12Fn* const*>(self))[12](self, nullptr);
    gp4::thiscall_<0x005d5140, void>(self);
    gp4::thiscall_<0x005d50e0, void>(self);
    gp4::thiscall_<0x005cd2c0, int32_t>(&self->member_0e0, 0, self->field_54[4], self->field_54[5],
                                        self->field_54[6], self->field_54[7], self->field_54[0],
                                        self->field_178, self->field_17c, 1, 1);
    gp4::thiscall_<0x005cd6f0, int32_t>(&self->member_0e0, self->field_18c);
    gp4::thiscall_<0x005cd2c0, int32_t>(&self->member_120, 0, GP4_FIELD(uint32_t, self, 0x198),
                                        GP4_FIELD(uint32_t, self, 0x19c), GP4_FIELD(uint32_t, self, 0x1a0),
                                        GP4_FIELD(uint32_t, self, 0x1a4), self->field_54[1],
                                        self->field_180, self->field_184, 1, 1);
    gp4::thiscall_<0x005cd6f0, int32_t>(&self->member_120, self->field_194);
}
// The image ids (arguments 7 and 9) are pinned to 0: the callee 0x005cd2c0's resource-cache path is not exercised.
GP4_IMPL(0x005d4790, FUN_005d4790, "thiscall(ptr[0x200]:{*bytes, 0:u32{=0x005fa8cc}, 0xe0:u32{=0}, 0x100:f32{=0.25,0.5,1.0}, 0x104:f32{=0.25,0.5,1.0}, 0x108:u32{=0}, 0x120:u32{=0}, 0x140:f32{=0.25,0.5,1.0}, 0x144:f32{=0.25,0.5,1.0}, 0x148:u32{=0}}, u32, u32, f32{=-1.0,0.5,1.0,10.0}, f32{=-1.0,0.5,1.0,10.0}, f32{=-1.0,0.5,1.0,10.0}, f32{=-1.0,0.5,1.0,10.0}, i32{=0,1}, i32{=0}, i32[-2..5], i32{=0}, i32[-2..5], f32{=-1.0,0.5,1.0,10.0}, f32{=0.5,1.0,2.0}, i32[-64..64], u32{0,0xff000000,0xffffffff}, u32{0,0xff000000,0xffffffff}, i32) -> void; globals=layout=d3ddev_00b2e808; gfields={0x009ed5b8:i32{=640,800,1024,1600}, 0x009ed5bc:i32{=480,600,768,1200}}; comfail=off:IDirect3DVertexBuffer8::Lock")
