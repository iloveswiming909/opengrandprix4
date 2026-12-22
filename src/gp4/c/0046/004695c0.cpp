#include <gp4/gp4.h>

#define DAT_009fb3e4 GP4_GLOBAL(uint32_t, 0x009fb3e4)

// ecx = render-state cache block (DAT_009fb3e4) for every queueing callee.
static void QRS_004695c0(gp4::Regs& c, uint32_t idx, uint32_t val) {
    uint32_t a[2] = { idx, val };
    c.ecx = DAT_009fb3e4;
    gp4_call_regs_stdcall(0x0044d290, &c, a, 2);
}
static void TSS_004695c0(gp4::Regs& c, uint32_t stage, uint32_t state, uint32_t val) {
    uint32_t a[3] = { stage, state, val };
    c.ecx = DAT_009fb3e4;
    gp4_call_regs_stdcall(0x0044d310, &c, a, 3);
}

// FUNCTION: GP4 0x004695c0
int __cdecl D3DEngine_SetupRenderStates(void) {
    gp4::Regs c = {};
    c.eflags = 0x202;
    QRS_004695c0(c, 0x8d, 0);
    QRS_004695c0(c, 0x91, 0);
    QRS_004695c0(c, 0x93, 0);
    QRS_004695c0(c, 0x92, 0);
    QRS_004695c0(c, 0x94, 0);
    TSS_004695c0(c, 0, 0xb, 0);
    TSS_004695c0(c, 0, 2, 2);
    TSS_004695c0(c, 0, 1, 4);
    TSS_004695c0(c, 0, 3, 0);
    TSS_004695c0(c, 0, 0xd, 1);
    TSS_004695c0(c, 0, 0xe, 1);
    TSS_004695c0(c, 0, 4, 2);
    TSS_004695c0(c, 0, 5, 2);
    TSS_004695c0(c, 1, 1, 1);
    TSS_004695c0(c, 1, 0xb, 1);
    TSS_004695c0(c, 1, 0xd, 1);
    TSS_004695c0(c, 1, 0xe, 1);
    TSS_004695c0(c, 1, 3, 2);
    TSS_004695c0(c, 1, 2, 1);
    TSS_004695c0(c, 1, 4, 2);
    TSS_004695c0(c, 1, 5, 2);
    QRS_004695c0(c, 0x18, 1);
    QRS_004695c0(c, 0x19, 7);
    QRS_004695c0(c, 0x89, 1);
    QRS_004695c0(c, 0x30, 1);
    QRS_004695c0(c, 0x1c, 1);
    // Device vtable slot 0xb8: (dev, 0, 1); on a non-negative return the result
    // is cached in block+0x534.
    {
        uint32_t dev = *(uint32_t*)(DAT_009fb3e4 + 8);
        uint32_t a[3] = { dev, 0, 1 };
        gp4_call_regs_stdcall(*(uint32_t*)(*(uint32_t*)dev + 0xb8), &c, a, 3);
        if (static_cast<int32_t>(c.eax) >= 0) {
            *(uint32_t*)(DAT_009fb3e4 + 0x534) = 1;
        }
    }
    QRS_004695c0(c, 0x2f, 0);
    QRS_004695c0(c, 0x1d, 0);
    c.ecx = DAT_009fb3e4;
    gp4::call_regs(0x0044cb50, c);
    QRS_004695c0(c, 0xe, 1);
    QRS_004695c0(c, 7, 1);
    return static_cast<int32_t>(c.eax);
}
GP4_IMPL(0x004695c0, D3DEngine_SetupRenderStates,
         "cdecl() -> i32; gfields={0x009fb3e4:ptr[0x2000]:{8:ptr[0x10]:com=IDirect3DDevice8, 0x34*8/4:i32{=0,1,2}, 0x8c:i32{=0,1,2,3}, 0x434*8/1:u8, 0x44a:u8{=0,0x80}, 0x554:u32{=0,1,2,3}, 0x56c:u8{=0,1}, 0x56d:u8{=0,1}, 0x574*8/1:u8{0xff,0xff,0,1,2}, 0x58a:u8{=0xff,0xff,3}, 0xe74:u8[0..200], 0xe78*256/4:u32{=0,1,2}, 0x1378*256/4:u32{=0xffffffff,0,1,2}}}")
