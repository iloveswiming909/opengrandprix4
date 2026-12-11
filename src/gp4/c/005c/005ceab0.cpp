#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa228.h>

// Reads the global clock object's value (excluded regs routine 0x005d92a0, ecx = 0x00b47724, result in st0).
static gp4::x87::Ext ReadClock() {
    gp4::Regs r = {};
    r.ecx = 0x00b47724;
    r.st_in = 0;
    r.st_out = 1;
    gp4::call_regs(0x005d92a0, r);
    return gp4::x87::out_st(r, 0);
}

// FUNCTION: GP4 0x005ceab0
void __fastcall FUN_005ceab0(Class_005fa228* self, void* /*edx*/, int mode) {
    using namespace gp4::x87;
    float* nextTime = reinterpret_cast<float*>(&self->field_04);
    float* interval = reinterpret_cast<float*>(&self->field_94);

    if ((fcom(ext_f32(*interval), ext_f32(GP4_GLOBAL(float, 0x005fa0c4))) & 0x4000) == 0) {
        if (mode == 4) {
            uint16_t c = fcom(ReadClock(), ext_f32(*nextTime));
            if (c & 0x4100) return;
            *nextTime = narrow_f32(ReadClock() + ext_f32(*interval));
            goto L0a;
        }
    } else if (mode == 4) {
        return;
    }
    if (mode != 0) {
        if (mode == 2) goto L80;
        goto L3f;
    }
L0a:
    if (self->field_44 == 0) {
        gp4::stdcall_<0x005b7bf0, uint32_t>(0xd, (uint32_t)self->field_28, 0, 0, 0);
        return;
    }
    mode = 1;
    self->field_44 = 0;
L3f:
    if (self->field_30 != 5 && self->field_30 != 7 && self->field_30 != 6) {
        gp4::stdcall_<0x005b7bf0, uint32_t>(2, (uint32_t)self->field_28, 0, 0, 0);
    }
    if (self->field_d0[mode] != 0) {
        gp4::thiscall_<0x005d1fa0, int>(self->field_d0[mode], 0, 1);
    }
    if (mode != 2) return;
L80:
    if (self->field_d0[2] != 0) {
        uint16_t id = GP4_GLOBAL(uint16_t, 0x00b47638);
        gp4::cdecl_<0x005b4500, int>(2, (uint32_t)id, 0, 0, 0);
        int v = gp4::thiscall_<0x005bc220, int>((void*)0x00b30498);
        gp4::cdecl_<0x005b4500, int>(8, (uint32_t)GP4_GLOBAL(uint16_t, 0x00b47638), v, 0, 0);  // arg3/arg4: the two zeros pushed for 0x005bc220
        gp4::cdecl_<0x005b4500, int>(1, (uint32_t)GP4_GLOBAL(uint16_t, 0x00b47638), 0, 0, 0);
        gp4::thiscall_<0x005d1fa0, int>(self->field_d0[2], 0, 0);
    }
}
GP4_IMPL(0x005ceab0, FUN_005ceab0, "thiscall(ptr[0x100]:{0x4:f32{=0.0,100.0,1000000.0}, 0x28:u32[0..3], 0x30:u32{=5,6,7,1}, 0x44:u32{=0,1}, 0x94:f32{=0.0,0.5,2.0}, 0xd0*4/4:nptr[0x40]:{0xc:u32{=0}}}, i32{=0,1,2,3}) -> void")
