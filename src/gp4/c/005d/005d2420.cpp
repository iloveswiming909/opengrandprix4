#include <gp4/gp4.h>

// Sets (replace != 0) or adds to the angle at +0x3b4, optionally copies it to +0x3c0, then applies the
// three angles to the transform object at +0xe0.
// No caller reads eax or edx afterwards; both are what 0x005d9eb0 left and match the original.
// FUNCTION: GP4 0x005d2420
void __cdecl FUN_005d2420(gp4::Regs* r, uint32_t replace, float value, uint32_t copy) {
    uint8_t* self = reinterpret_cast<uint8_t*>(r->ecx);
    if (static_cast<uint8_t>(replace)) {
        GP4_FIELD(float, self, 0x3b4) = value;
    } else {
        GP4_FIELD(float, self, 0x3b4) = value + GP4_FIELD(float, self, 0x3b4);
    }
    if (static_cast<uint8_t>(copy)) {
        GP4_FIELD(uint32_t, self, 0x3c0) = GP4_FIELD(uint32_t, self, 0x3b4);
    }
    const uint64_t left = gp4::thiscall_<0x005d9eb0, uint64_t>(self + 0xe0, GP4_FIELD(int32_t, self, 0x3ac),
                                               GP4_FIELD(int32_t, self, 0x3b4), GP4_FIELD(int32_t, self, 0x3b0));
    r->eax = static_cast<uint32_t>(left);
    r->edx = static_cast<uint32_t>(left >> 32);
}
GP4_IMPL(0x005d2420, FUN_005d2420, "regs(ecx:ptr[0x400]:{0xe0:nptr[0x2a0]:{0x1b0:u32[0..3], 0x1b4:ptr[0xd8]:{8*3/0x34:ptr[0x10]:{4:ptr[0x200]:bytes, 8:ptr[0x400]:bytes}, 0xc*3/0x34:i32[0..3]}, 0x1c4:ptr[0x40]:{0*3/0xc:i32{=-1,0}}, 0x1f8:u8{=0,1}, 0x1fc:i32[0..2]}, 0x110:u8{=0,1}, 0x3ac:f32, 0x3b0:f32, 0x3b4:f32}, arg0:u32{=0,1,0x100,0x2ff}, arg1:f32, arg2:u32{=0,1,0x100,0x2ff}) -> (eax, edx); pop=12; globals=layout=d3ddev_00b2e808")
