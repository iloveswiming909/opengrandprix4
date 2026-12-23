#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_4d80e0_Target {
    uint8_t Unknown00[0x14];
    int32_t Count14;
};
struct Unknown_4d80e0 {
    uint8_t Unknown00[0x244];
    Unknown_4d80e0_Target* Target244;
    uint8_t Unknown248[0x260 - 0x248];
    int8_t* Levels260;
};
#pragma pack(pop)

// Turns one of the level bytes (scaled by the master level) into 2000 * log10(level) (the factor is
// the float at 0x005f0f60), or the float at 0x005f0774 for a zero level; returns the low word of the
// truncated value.
static __forceinline int32_t Attenuation_4d80e0(int8_t level, float master) {
    using namespace gp4::x87;
    const Ext product = ext_i32(level) * ext_f32(GP4_GLOBAL(float, 0x005f04e4)) * ext_f32(master);
    const float stored = narrow_f32(product);
    Ext result;
    if ((fcom(product, ext_f32(GP4_GLOBAL(float, 0x005f0420))) & 0x4400) != 0x4000) {
        result = ext(gp4::cdecl_<0x005a7a40, double>(stored)) * ext_f32(GP4_GLOBAL(float, 0x005f0f60));
    } else {
        result = ext_f32(GP4_GLOBAL(float, 0x005f0774));
    }
    gp4::Regs regs = {};
    regs.st_in = 1;
    set_in_st(regs, 0, result);
    gp4::call_regs(0x005daabc, regs);
    return static_cast<int32_t>(regs.eax & 0xffff);
}

static __forceinline void SetCell_4d80e0(Unknown_4d80e0* self, int32_t record, int32_t cell, int32_t value) {
    gp4::thiscall_<0x005aee40, void>(self->Target244, record, cell, value);
}


// For every record of the object at +0x244, assigns each cell its group number and stores the nine
// group levels (bytes at +0x260: a master level followed by one per group).
// FUNCTION: GP4 0x004d80e0
int32_t __fastcall FUN_004d80e0(Unknown_4d80e0* self) {
    using namespace gp4::x87;
    uint8_t index = 0;
    if (self->Target244->Count14 > 0) {
        do {
            const int32_t record = index;
            const float master = narrow_f32(ext_i32(self->Levels260[0]) * ext_f32(GP4_GLOBAL(float, 0x005f04e4)));
            SetCell_4d80e0(self, record, 1, 0);
            SetCell_4d80e0(self, record, 2, 0);
            SetCell_4d80e0(self, record, 3, 0);
            SetCell_4d80e0(self, record, 4, 0);
            SetCell_4d80e0(self, record, 0x10, 0);
            SetCell_4d80e0(self, record, 0x11, 0);
            SetCell_4d80e0(self, record, 0x12, 0);
            SetCell_4d80e0(self, record, 0x18, 0);
            SetCell_4d80e0(self, record, 0x19, 0);
            SetCell_4d80e0(self, record, 0x1a, 0);
            SetCell_4d80e0(self, record, 0x1b, 0);
            gp4::thiscall_<0x005aee60, void>(self->Target244, record, 0, Attenuation_4d80e0(self->Levels260[1], master));
            SetCell_4d80e0(self, record, 5, 1);
            SetCell_4d80e0(self, record, 6, 1);
            gp4::thiscall_<0x005aee60, void>(self->Target244, record, 1, Attenuation_4d80e0(self->Levels260[2], master));
            SetCell_4d80e0(self, record, 7, 2);
            gp4::thiscall_<0x005aee60, void>(self->Target244, record, 2, Attenuation_4d80e0(self->Levels260[3], master));
            SetCell_4d80e0(self, record, 9, 3);
            SetCell_4d80e0(self, record, 0xa, 3);
            SetCell_4d80e0(self, record, 0xb, 3);
            gp4::thiscall_<0x005aee60, void>(self->Target244, record, 3, Attenuation_4d80e0(self->Levels260[4], master));
            SetCell_4d80e0(self, record, 0xd, 4);
            SetCell_4d80e0(self, record, 0xe, 4);
            SetCell_4d80e0(self, record, 0xf, 4);
            gp4::thiscall_<0x005aee60, void>(self->Target244, record, 4, Attenuation_4d80e0(self->Levels260[5], master));
            SetCell_4d80e0(self, record, 0x13, 6);
            SetCell_4d80e0(self, record, 0x14, 6);
            SetCell_4d80e0(self, record, 0x15, 6);
            SetCell_4d80e0(self, record, 0x16, 6);
            SetCell_4d80e0(self, record, 0x1c, 6);
            gp4::thiscall_<0x005aee60, void>(self->Target244, record, 6, Attenuation_4d80e0(self->Levels260[6], master));
            SetCell_4d80e0(self, record, 8, 7);
            SetCell_4d80e0(self, record, 0xc, 7);
            gp4::thiscall_<0x005aee60, void>(self->Target244, record, 7, Attenuation_4d80e0(self->Levels260[7], master));
            SetCell_4d80e0(self, record, 0x17, 8);
            SetCell_4d80e0(self, record, 0x1d, 8);
            gp4::thiscall_<0x005aee60, void>(self->Target244, record, 8, Attenuation_4d80e0(self->Levels260[8], master));
            index++;
        } while (index < self->Target244->Count14);
    }
    return 0;
}
GP4_IMPL(0x004d80e0, FUN_004d80e0, "thiscall(ptr[0x268]:{0x244:ptr[0x40]:{0x14:i32[0..3], 0x20:ptr[0x40]:{4*4/0x10:ptr[0x80]:bytes, 8*4/0x10:ptr[0x40]:bytes}}, 0x260:ptr[0x10]:u8{=0,1,2,50,100,127}}) -> i32")
