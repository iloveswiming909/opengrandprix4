#include <gp4/gp4.h>
#include <gp4/x87.h>

// Stores the first argument at +0x24; +0x28 gets the first argument when the float second argument equals the
// constant at 0x005f0420, otherwise the second argument. edx leaves holding the first argument on the equal path.
// FUNCTION: GP4 0x00472d60
void __cdecl FUN_00472d60(gp4::Regs* r, int32_t value, float other) {
    uint8_t* self = reinterpret_cast<uint8_t*>(r->ecx);
    float limit = GP4_GLOBAL(float, 0x005f0420);
    *reinterpret_cast<int32_t*>(self + 0x24) = value;
    uint32_t sw = gp4::x87::fcom(gp4::x87::ext_f32(other), gp4::x87::ext_f32(limit));
    // test ah,0x44 ; jp: not taken only when exactly one of C3/C2 is set
    bool c3 = (sw & 0x4000) != 0, c2 = (sw & 0x400) != 0;
    if (c3 != c2) {
        *reinterpret_cast<int32_t*>(self + 0x28) = value;
        r->edx = static_cast<uint32_t>(value);
        return;
    }
    *reinterpret_cast<float*>(self + 0x28) = other;
}
GP4_IMPL(0x00472d60, FUN_00472d60, "regs(ecx:ptr[0x100]:bytes, edx:u32, arg0:i32, arg1:f32{=0.0,1.0,-1.0,0.5,2.0,10.0,100.0,0.001,3.14159,60.0,255.0}) -> (eax, edx); pop=8")
