#include <gp4/gp4.h>
#include <gp4/x87.h>

static inline bool Below(float a, float b) {
    return (gp4::x87::fcom(gp4::x87::ext_f32(a), gp4::x87::ext_f32(b)) & 0x100) != 0;
}

// With a zero mode copies +0x3d4 to +0x3dc; otherwise scales +0x3d0 into +0x3d8 by a factor chosen from +0x2b4.
// FUNCTION: GP4 0x005c68e0
void __fastcall FUN_005c68e0(uint8_t* self, void* /*edx*/, int32_t mode) {
    if (mode == 0) {
        GP4_FIELD(uint32_t, self, 0x3dc) = GP4_FIELD(uint32_t, self, 0x3d4);
        return;
    }
    if (Below(GP4_FIELD(float, self, 0x2b4), GP4_GLOBAL(float, 0x005fa2e4))) {
        GP4_FIELD(float, self, 0x3d8) = GP4_FIELD(float, self, 0x3d0) * GP4_GLOBAL(float, 0x005fa2a8);
        return;
    }
    if (Below(GP4_FIELD(float, self, 0x2b4), GP4_GLOBAL(float, 0x005fa2e0))) {
        GP4_FIELD(float, self, 0x3d8) = GP4_FIELD(float, self, 0x3d0) * GP4_GLOBAL(float, 0x005fa2dc);
        return;
    }
    if (Below(GP4_FIELD(float, self, 0x2b4), GP4_GLOBAL(float, 0x005fa2d8))) {
        GP4_FIELD(float, self, 0x3d8) = GP4_FIELD(float, self, 0x3d0) * GP4_GLOBAL(float, 0x005fa218);
        return;
    }
    if (Below(GP4_FIELD(float, self, 0x2b4), GP4_GLOBAL(float, 0x005fa2d4))) {
        GP4_FIELD(float, self, 0x3d8) = GP4_FIELD(float, self, 0x3d0) * GP4_GLOBAL(float, 0x005fa0cc);
        return;
    }
    GP4_FIELD(uint32_t, self, 0x3d8) = GP4_FIELD(uint32_t, self, 0x3d0);
}
GP4_IMPL(0x005c68e0, FUN_005c68e0, "thiscall(ptr[0x400]:{*bytes, 0x2b4:f32{=-1.0,0.0,0.1,0.2,0.3,0.4,0.5,0.6,0.7,0.8,0.9,1.0,2.0,5.0,10.0,20.0,50.0,100.0,200.0,1000.0}, 0x3d0:f32[-1000..1000]}, i32{=0,1}) -> void")
