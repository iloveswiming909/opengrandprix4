#include <gp4/gp4.h>
#include <gp4/x87.h>

#define DAT_005fa0c4 GP4_GLOBAL(float, 0x005fa0c4)

static __forceinline int32_t Truncate(float value) {
    gp4::Regs c = {};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, gp4::x87::ext_f32(value));
    gp4::call_regs(0x005daabc, c);
    return static_cast<int32_t>(c.eax);
}

static __forceinline uint32_t FractionAbove(float value, int32_t whole) {
    return (gp4::x87::fcom(gp4::x87::ext_f32(value) - gp4::x87::ext_i32(whole),
                           gp4::x87::ext_f32(DAT_005fa0c4)) & 0x4100) == 0 ? 1 : 0;
}

// Stores the truncated x/y coordinates, whether each fraction exceeds the constant at 0x005fa0c4, five
// further dwords and three bytes picked from the last argument.
// FUNCTION: GP4 0x005c7df0
void __cdecl FUN_005c7df0(gp4::Regs* r, float x, float y, uint32_t a2, uint32_t a3, uint32_t a4,
                          uint32_t a5, uint32_t a6, const uint8_t* bytes) {
    uint8_t* self = reinterpret_cast<uint8_t*>(r->ecx);
    int32_t ix = Truncate(x);
    *reinterpret_cast<int32_t*>(self + 0x88) = ix;
    int32_t iy = Truncate(y);
    *reinterpret_cast<int32_t*>(self + 0x8c) = iy;
    *reinterpret_cast<uint32_t*>(self + 0x90) = a6;
    *reinterpret_cast<uint32_t*>(self + 0x70) = FractionAbove(x, ix);
    *reinterpret_cast<uint32_t*>(self + 0x74) = FractionAbove(y, iy);
    *reinterpret_cast<uint32_t*>(self + 0x78) = a2;
    *reinterpret_cast<uint32_t*>(self + 0x80) = a4;
    *reinterpret_cast<uint32_t*>(self + 0x7c) = a3;
    *reinterpret_cast<uint32_t*>(self + 0x84) = a5;
    self[0x94] = bytes[0];
    self[0x95] = bytes[6];
    self[0x96] = bytes[9];
    r->eax = reinterpret_cast<uint32_t>(bytes);
    r->ecx = (a5 & ~0xffu) | bytes[6];
    r->edx = (a3 & ~0xffu) | bytes[9];
}
GP4_IMPL(0x005c7df0, FUN_005c7df0, "regs(ecx:ptr[0x100]:bytes, arg0:f32{=0.0,0.25,1.5,-2.75,100.001,7.0}, arg1:f32{=0.0,0.5,-0.5,3.25,1000.0001,12.0}, arg2:u32, arg3:u32, arg4:u32, arg5:u32, arg6:u32, arg7:ptr[0x40]:bytes) -> (eax, ecx, edx); pop=32")
