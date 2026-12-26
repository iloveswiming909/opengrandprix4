#include <gp4/gp4.h>

#pragma pack(push, 1)
struct RenderState_004a7c00 {
    uint8_t Pad00[0x18];
    uint8_t Flag18;
    uint8_t Pad19[0x8ec - 0x19];
    uint8_t Flag8ec;
    uint8_t Pad8ed[0x900 - 0x8ed];
};
struct IconSpritesCtx_004a7c00 {
    uint8_t Pad00[4];
    RenderState_004a7c00* State04;
    uint8_t Pad08[0x108];
};
#pragma pack(pop)

#define DAT_00a5ec10 GP4_ARRAY(uint32_t, 0x00a5ec10)
#define DAT_00a5ec1c GP4_GLOBAL(RenderState_004a7c00*, 0x00a5ec1c)

// FUNCTION: GP4 0x004a7c00
int __cdecl D3D_IconSprites_Init_LoadIconPages(IconSpritesCtx_004a7c00* ctx) {
    RenderState_004a7c00* state = ctx->State04;
    DAT_00a5ec1c = state;
    uint8_t saved8ec = state->Flag8ec;
    state->Flag8ec = 1;
    uint8_t saved18 = state->Flag18;
    GP4_FIELD(uint32_t, state, 0x18) = 0;
    gp4::thiscall_<0x0044f5c0, void>(state);
    {
        gp4::Regs r = {};
        r.ecx = reinterpret_cast<uint32_t>(state);
        const uint32_t arg[1] = {0x0064340c};
        gp4::call_regs_stdcall<1>(0x0044f4f0, r, arg);
    }
    char path[512];
    for (int i = 0; i < 3; ++i) {
        gp4::cdecl_<0x005db088, int>(path, GP4_ARRAY(const char, 0x0064acb0), i + 1);
        DAT_00a5ec10[i] = gp4::thiscall_<0x00450710, int>(state, path, 2, 0x7fffffff, 0x7fffffff, 0, 0, 0);
    }
    gp4::thiscall_<0x0044f5e0, void>(state);
    state->Flag8ec = saved8ec;
    GP4_FIELD(uint32_t, state, 0x18) = saved18 & 0x38;
    gp4::thiscall_<0x0044f0a0, int>(ctx, 0x1a40, 0x208, 0x144, 0, 0x00a60660, 0x0064ac9c);
    uint8_t* p = GP4_ARRAY(uint8_t, 0x00a5ec2c);
    while (reinterpret_cast<uintptr_t>(p) < 0x00a6066c) {
        GP4_FIELD(uint32_t, p, -4) = 0x3a83126f;
        GP4_FIELD(uint32_t, p, 0) = 0x3f800000;
        GP4_FIELD(uint32_t, p, 4) = 0x00ffffff;
        p += 0x1c;
    }
    return 0x00a6066c;
}
GP4_IMPL(0x004a7c00, D3D_IconSprites_Init_LoadIconPages, "cdecl(ptr[0x110]:{4:ptr[0x900]:{0x18:u32[0..63], 0x8ec:u8}}) -> i32; emu=skip:win32 GetFullPathNameA")
