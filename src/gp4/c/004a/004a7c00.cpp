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
    gp4::thiscall_<0x0044f0a0, int>(ctx->State04, 0x1a40, 0x208, 0x144, 0, 0x00a60660, 0x0064ac9c);
    uint8_t* p = GP4_ARRAY(uint8_t, 0x00a5ec2c);
    while (reinterpret_cast<uintptr_t>(p) < 0x00a6066c) {
        GP4_FIELD(uint32_t, p, -4) = 0x3a83126f;
        GP4_FIELD(uint32_t, p, 0) = 0x3f800000;
        GP4_FIELD(uint32_t, p, 4) = 0x00ffffff;
        p += 0x1c;
    }
    return 0x00a6066c;
}
// The texture files exist but are empty (the image loader has its own spec at 0x00450370).
GP4_IMPL(0x004a7c00, D3D_IconSprites_Init_LoadIconPages,
         "cdecl(ptr[0x110]:{4:ptr[0xba0]:{4:ptr[0x10]:{8:ptr[16]:com=IDirect3DDevice8}, "
         "8:u32{=3}, 0x18:u32[0..63], 0x24:ptr[0x260]:{0*3/0x4c:u32{=0,1,2,3}, "
         "0x004:ptr[0x10]:{0:u32{=0x415c3a43}, 4:u32{=0x31}}, 0x050:ptr[0x10]:{0:u32{=0x415c3a43}, 4:u32{=0x32}}, "
         "0x09c:ptr[0x10]:{0:u32{=0x415c3a43}, 4:u32{=0x33}}}@heap, "
         "0x28:ptr[0x300]:bytes@heap, 0x30:u32{=0xffffffff}, 0x34:u32{=0xffffffff,0xffffffff,0}, 0x3c:u32{=8}, 0x40:u32{=2,8}, "
         "0x14b*8/1:u8{=0,0x41,0x42,0x5c,0x2e}, 0x14b:u8{=0,0x41,0x42}, 0x8ec:u8{=0,1,2,3}, 0x8f0:u32{=0x15,0x16}, 0x8f4:u32{=0x4b,0x50}, 0x8f8:u32{=1,2,3}, "
         "0xb80:u32{=1,2,3}, 0xb90:ptr[0x80]:{0*4/12:u32{=0x0063e890,0x0063e31c}, 8*4/12:u32{=0,0x1111,0x2222}}@heap, 0xb98:u32{=0xffffffff,0xffffffff,0}}}) -> i32; "
         "gfields={0x00a05c28:u32{=0}, 0x00a05c30:u32{=0}}; files={*!:empty}; wall=1800")
