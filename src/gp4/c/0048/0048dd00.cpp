#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Car_0048dd00 {
    uint8_t Unknown00[0x1c];
    int32_t CarIndex;
    uint8_t Unknown20[0x15d4 - 0x20];
    uint32_t Matrix15d4[16];
    uint8_t Unknown1614[0x4b60 - 0x1614];
    uint8_t FireActive4b60;
    uint8_t Unknown4b61[3];
    int32_t FireTime4b64;
    uint32_t FirePosition4b68[3];
    uint32_t FireMatrix4b74[16];
};
#pragma pack(pop)

#define DAT_005f09b8 GP4_GLOBAL(float, 0x005f09b8)
#define DAT_00a532f0 GP4_ARRAY(uint32_t, 0x00a532f0)
#define DAT_00a53a80 GP4_GLOBAL(uint32_t, 0x00a53a80)
#define DAT_00a69878 GP4_GLOBAL(uint32_t, 0x00a69878)
#define DAT_00a6987c GP4_GLOBAL(uint32_t, 0x00a6987c)
#define DAT_00a69880 GP4_GLOBAL(uint32_t, 0x00a69880)

// FUNCTION: GP4 0x0048dd00
void __fastcall FUN_0048dd00(Car_0048dd00* self, uint32_t /*edxInput*/) {
    uint32_t entry = DAT_00a532f0[self->CarIndex];
    if (entry == 0xffffffff) {
        return;
    }
    entry &= 0x1f;
    if (entry == 0xffffffff) {
        return;
    }

    DAT_00a69878 = entry;
    gp4::cdecl_<0x00510bb2, void>();

    if (DAT_00a6987c == 1) {
        self->FireActive4b60 = 1;
        uint32_t matrix[16];
        for (int i = 0; i < 16; i++) {
            matrix[i] = self->Matrix15d4[i];
        }
        self->FirePosition4b68[0] = matrix[12];
        self->FirePosition4b68[1] = matrix[13];
        self->FirePosition4b68[2] = matrix[14];
        matrix[12] = 0;
        matrix[13] = 0;
        matrix[14] = 0;
        matrix[15] = 0x3f800000;
        for (int i = 0; i < 16; i++) {
            self->FireMatrix4b74[i] = matrix[i];
        }

        self->FireTime4b64 = (int32_t)DAT_00a69880;
        gp4::x87::Ext scaled = gp4::x87::ext_i32(self->FireTime4b64) * gp4::x87::ext_f32(DAT_005f09b8);
        gp4::Regs ftol{};
        ftol.st_in = 1;
        gp4::x87::set_in_st(ftol, 0, scaled);
        gp4::call_regs(0x005daabc, ftol);
        self->FireTime4b64 = (int32_t)ftol.eax;
        gp4::thiscall_<0x004a4900, int>((void*)DAT_00a53a80, self->CarIndex);
    } else if (self->FireActive4b60 == 1) {
        self->FireActive4b60 = 0;
        gp4::thiscall_<0x004a5430, void>((void*)DAT_00a53a80, self->CarIndex);
    }
}
GP4_IMPL(0x0048dd00, FUN_0048dd00, "fastcall(ptr[0x4bc0]:{0x1c:i32[0..3], 0x15d4*16/4:u32[0..0xffffffff], 0x4b60:u8{=0,1,2}}, i32) -> void; globals=layout=carbg_0066fef0; gfields={0x00a532f0*22/4:u32{=0,1,2,31,0xffffffff}, 0x00a53a80:ptr[0xd0]:{8:ptr[0x10]:{0*4/4:ptr[0x4bc0]:{0x334*16/4:f32[-4..4], 0x4b68*3/4:f32[-100..100]}}, 0x1c*22/8:u8{=1,1,1,1,1,1,1,0}, 0x20*22/8:ptr[0x20]:{4:i32[0..40]}, 0xcc:u8}}")
