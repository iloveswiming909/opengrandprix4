#include <gp4/gp4.h>

#define g_abNet_SessionList_0x34each GP4_ARRAY(uint32_t, 0x00ae6b68)
#define g_abNet_SelectedSessionGuid GP4_ARRAY(uint32_t, 0x00b1b8c8)
#define g_lpDirectPlay GP4_GLOBAL(void*, 0x00b1bb4c)

// Shows the system cursor and enumerates the DirectPlay sessions (IDirectPlay4::EnumSessions, flags 0x91, callback
// 0x005078b0) until it stops answering DPERR_CONNECTING (0x8877015e) or ESC is queued (then 0x88770118), hides the
// cursor again and turns the result into a menu code in eax: 6 (0x88770118), 3 (0x887700aa), 4 (0x887700f0),
// 2 (0x8877010e), 0 when it succeeded with exactly one session (its GUID is copied to the selected-session slot),
// else 5. ecx and edx are left as the last callee leaves them.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00507650
void __cdecl DPlay_EnumAndPickSession_RetEAX(gp4::Regs* r) {
    GP4_GLOBAL(uint32_t, 0x00b1b3e0) = 0;

    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;
    gp4::call_regs(0x0050a1a0, c);

    uint32_t result;
    for (;;) {
        void* const directPlay = g_lpDirectPlay;
        const uint32_t* const vtable = *reinterpret_cast<const uint32_t* const*>(directPlay);
        const uint32_t args[6] = {static_cast<uint32_t>(reinterpret_cast<uintptr_t>(directPlay)), 0x00b1b870u, 0u,
                                  0x005078b0u, GP4_GLOBAL(uint32_t, 0x00b1c7f0), 0x91u};
        gp4::call_regs_stdcall(vtable[0x34 / 4], c, args);
        result = c.eax;
        gp4::call_regs(0x0052d820, c);
        if (c.eax != 0u) {
            result = 0x88770118u;
            break;
        }
        if (result != 0x8877015eu) {
            break;
        }
    }
    gp4::call_regs(0x0050a230, c);

    uint32_t code = 5u;
    switch (static_cast<int32_t>(result)) {
    case static_cast<int32_t>(0x88770118u):
        code = 6u;
        break;
    case static_cast<int32_t>(0x887700aau):
        code = 3u;
        break;
    case static_cast<int32_t>(0x887700f0u):
        code = 4u;
        break;
    case static_cast<int32_t>(0x8877010eu):
        code = 2u;
        break;
    case static_cast<int32_t>(0x88770136u):
        break;
    case 0:
        if (GP4_GLOBAL(uint32_t, 0x00b1b3e0) == 1u) {
            const uint32_t data1 = g_abNet_SessionList_0x34each[0];
            const uint32_t data2 = g_abNet_SessionList_0x34each[1];
            const uint32_t data3 = g_abNet_SessionList_0x34each[2];
            g_abNet_SelectedSessionGuid[0] = data1;
            const uint32_t data4 = g_abNet_SessionList_0x34each[3];
            g_abNet_SelectedSessionGuid[1] = data2;
            g_abNet_SelectedSessionGuid[2] = data3;
            g_abNet_SelectedSessionGuid[3] = data4;
            c.eax = data4;
            c.ecx = data2;
            c.edx = data3;
            const uint32_t arg[1] = {2u};
            gp4::call_regs_cdecl<1>(0x005b4e10, c, arg);
            code = 0u;
        }
        break;
    }

    r->eax = code;
    r->ecx = c.ecx;
    r->edx = c.edx;
}
GP4_IMPL(0x00507650, DPlay_EnumAndPickSession_RetEAX, "regs() -> (eax, ecx, edx); globals=fuzz:i32+layout=d3ddev_00a6c0fc+keyq_008245c0; gfields={0x00abc148:u32{=0,1}, 0x00a6fe68:u32{=0,1}, 0x00b1c888:u32{=0,0x400000}, 0x00b2cefc:u32{=0,1}, 0x00b2cf04:u32{=0,0x1234}, 0x00b2dd0c:nptr[0x58]:bytes, 0x008245c8*32/4:u32{=0x021b021b,0,0x01410141,0}, 0x00b1bb4c:u32{=0x00b1c800}, 0x00b1c800:u32{=0x00b1c840}, 0x00b1c874:u32{=0x00b1c900}, 0x00b1c900:u32{=0xb1c920a1}, 0x00b1c904:u32{=0x240d8b00}, 0x00b1c908:u32{=0x8900b1c9}, 0x00b1c90c:u32{=0xb1c9200d}, 0x00b1c910:u32{=0x28158b00}, 0x00b1c914:u32{=0x8900b1c9}, 0x00b1c918:u32{=0xb1b3e015}, 0x00b1c91c:u32{=0x0018c200}, 0x00b1c920:u32{=0x8877015e,0x8877015e,0x8877015e,0x88770118,0x887700aa,0x887700f0,0x8877010e,0x88770136,0,0,0,0,0x88770100,5}, 0x00b1c924:u32{=0x88770118,0x887700aa,0x887700f0,0x8877010e,0x88770136,0,0,0,0,0x88770100,5}, 0x00b1c928:u32{=0,1,1,1,2}}")
