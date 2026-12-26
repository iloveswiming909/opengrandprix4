#include <gp4/gp4.h>
#include <gp4/x87.h>

#define DAT_005f082c GP4_GLOBAL(float, 0x005f082c)
#define DAT_005f0a38 GP4_GLOBAL(float, 0x005f0a38)
#define DAT_005f0f84 GP4_GLOBAL(float, 0x005f0f84)
#define DAT_005f0f88 GP4_GLOBAL(float, 0x005f0f88)
#define DAT_005f0f8c GP4_GLOBAL(float, 0x005f0f8c)
#define DAT_005f0f90 GP4_GLOBAL(float, 0x005f0f90)

#pragma pack(push, 1)
struct Unknown_004e5430_this {
    uint8_t Unknown00[0x240];
};
#pragma pack(pop)

static float FUN_004e5430_wrap(uint32_t v) {
    using namespace gp4::x87;
    Ext x = ext_i64((int64_t)v);
    x = x * ext_f32(DAT_005f0a38);
    if ((fcom(x, ext_f32(DAT_005f0f90)) & 0x4100u) == 0u) {
        x = x - ext_f32(DAT_005f0f8c);
    }
    x = x * ext_f32(DAT_005f082c);
    return narrow_f32(x);
}

static float FUN_004e5430_height(uint32_t v) {
    using namespace gp4::x87;
    Ext x = ext_i64((int64_t)v);
    x = x * ext_f32(DAT_005f0f88);
    x = x * ext_f32(DAT_005f0f84);
    return narrow_f32(x);
}

// FUNCTION: GP4 0x004e5430
void __cdecl FUN_004e5430() {
    for (int32_t i = 0; i < 0x16; ++i) {
        uint32_t prev = GP4_ARRAY(uint32_t, 0x00a955bc)[i];
        GP4_GLOBAL(uint32_t, 0x00a69878) = (uint32_t)i;
        {
            gp4::Regs r{};
            r.eax = 0u;
            gp4::call_regs(0x0051f8de, r);
        }
        uint32_t car = GP4_GLOBAL(uint32_t, 0x00a6987c);
        GP4_ARRAY(uint32_t, 0x00a955bc)[i] = car;
        if (prev != 0u) {
            continue;
        }
        if (car == 0u) {
            continue;
        }
        GP4_GLOBAL(uint32_t, 0x00a69878) = car;
        {
            gp4::Regs r{};
            gp4::call_regs(0x0051f87e, r);
        }
        Unknown_004e5430_this* self = (Unknown_004e5430_this*)(uintptr_t)GP4_GLOBAL(uint32_t, 0x00a539bc);
        if (GP4_GLOBAL(uint8_t, 0x00aa1b54) == 0u) {
            GP4_ARRAY(float, 0x00a95804)[i * 3] = FUN_004e5430_wrap(GP4_GLOBAL(uint32_t, 0x00a6987c));
            GP4_ARRAY(float, 0x00a95804)[i * 3 + 1] = FUN_004e5430_wrap(GP4_GLOBAL(uint32_t, 0x00a69880));
            GP4_ARRAY(float, 0x00a95804)[i * 3 + 2] = FUN_004e5430_height(GP4_GLOBAL(uint32_t, 0x00a69884));
            (void)gp4::thiscall_<0x004fc810, int32_t>(self, GP4_ARRAY(float, 0x00a95804), i);
        } else {
            if ((i & 1) != 0) {
                continue;
            }
            int32_t half = i / 2;
            GP4_ARRAY(float, 0x00a95804)[half * 3] = FUN_004e5430_wrap(GP4_GLOBAL(uint32_t, 0x00a6987c));
            GP4_ARRAY(float, 0x00a95804)[half * 3 + 1] = FUN_004e5430_wrap(GP4_GLOBAL(uint32_t, 0x00a69880));
            GP4_ARRAY(float, 0x00a95804)[half * 3 + 2] = FUN_004e5430_height(GP4_GLOBAL(uint32_t, 0x00a69884));
            (void)gp4::thiscall_<0x004fc810, int32_t>(self, GP4_ARRAY(float, 0x00a95804), half);
        }
    }
}
GP4_IMPL(0x004e5430, FUN_004e5430, "cdecl() -> void; globals=layout=carbg_0066fef0+carno_0066ff6c+idx_005162fd+carptr_0051f87e+state_00431ffb+state_004059ef+geom_008943a0+rec_00433c4c+off_00433c4c+saved_00934de8; gfields={0x00a955bc*22/4:u32{=0,1}, 0x00aa1b54:u8{=0,1}, 0x00a539bc:ptr[0x600]:{0x23c:i32{=0,1}}, 0x00a539c0:ptr[0x48]:{0x44:ptr[0x800]:bytes}, 0x00aa0820:ptr[0x110]:f32[-100..100], 0x00aa1ae8:ptr[0x550]:f32[-100..100]}")
