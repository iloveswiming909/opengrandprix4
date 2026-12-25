#include <gp4/gp4.h>

#define g_pD3DEngine GP4_GLOBAL(uint32_t, 0x00a4dc28)
#define DAT_00a4f5c0 GP4_ARRAY(uint8_t, 0x00a4f5c0)
#define DAT_00a4f7be GP4_ARRAY(uint8_t, 0x00a4f7be)
#define DAT_00a50b08 GP4_ARRAY(uint8_t, 0x00a50b08)
#define DAT_00a50d06 GP4_ARRAY(uint8_t, 0x00a50d06)
#define DAT_00a562e0 GP4_GLOBAL(uint8_t, 0x00a562e0)
#define DAT_00a663ac GP4_GLOBAL(uint32_t, 0x00a663ac)
#define DAT_00a663d8 GP4_GLOBAL(uint32_t, 0x00a663d8)
#define DAT_00a66400 GP4_GLOBAL(uint32_t, 0x00a66400)

// Selects one of two three-plane 16-bit tables and copies it into the D3D engine's
// working buffer, then signals the engine to flush. The byte state at 0xa562e0 skips
// a repeated identical request unless forced by the second argument.
// FUNCTION: GP4 0x00495920
void __cdecl FUN_00495920(uint8_t param_1, uint8_t param_2) {
    if (DAT_00a663d8 == 0) return;
    uint8_t al = param_1;
    uint32_t ecx = DAT_00a66400;
    if (al != 0) {
        if (ecx == 0 || (static_cast<int8_t>(ecx) < 0 && DAT_00a663ac == 0)) {
            al = 0;
        }
    }
    if (param_2 == 0 && DAT_00a562e0 == al) return;
    DAT_00a562e0 = al;
    if (al == 0) {
        uint32_t dst = gp4::thiscall_<0x0044d000, uint32_t>(
            reinterpret_cast<void*>(static_cast<uintptr_t>(g_pD3DEngine)));
        if (dst != 0) {
            uint32_t delta = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&DAT_00a4f5c0[0])) - dst;
            uint8_t* d = reinterpret_cast<uint8_t*>(dst) + 0x400;
            uint32_t off = 0;
            do {
                uint16_t w = *reinterpret_cast<const uint16_t*>(&DAT_00a4f5c0[off]);
                off += 2;
                *reinterpret_cast<uint16_t*>(d - 0x400) = w;
                w = *reinterpret_cast<const uint16_t*>(&DAT_00a4f7be[off]);
                *reinterpret_cast<uint16_t*>(d - 0x200) = w;
                w = *reinterpret_cast<const uint16_t*>(reinterpret_cast<uintptr_t>(d) + delta);
                *reinterpret_cast<uint16_t*>(d) = w;
                d += 2;
            } while (off < 0x200);
            gp4::thiscall_<0x0044d100, uint32_t>(
                reinterpret_cast<void*>(static_cast<uintptr_t>(g_pD3DEngine)), 1);
        }
        return;
    }
    if (ecx == 0) return;
    uint32_t dst = gp4::thiscall_<0x0044d000, uint32_t>(
        reinterpret_cast<void*>(static_cast<uintptr_t>(g_pD3DEngine)));
    if (dst != 0) {
        uint32_t delta = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&DAT_00a50b08[0])) - dst;
        uint8_t* d = reinterpret_cast<uint8_t*>(dst) + 0x400;
        uint32_t off = 0;
        do {
            uint16_t w = *reinterpret_cast<const uint16_t*>(&DAT_00a50b08[off]);
            off += 2;
            *reinterpret_cast<uint16_t*>(d - 0x400) = w;
            w = *reinterpret_cast<const uint16_t*>(&DAT_00a50d06[off]);
            *reinterpret_cast<uint16_t*>(d - 0x200) = w;
            w = *reinterpret_cast<const uint16_t*>(reinterpret_cast<uintptr_t>(d) + delta);
            *reinterpret_cast<uint16_t*>(d) = w;
            d += 2;
        } while (off < 0x200);
        gp4::thiscall_<0x0044d100, uint32_t>(
            reinterpret_cast<void*>(static_cast<uintptr_t>(g_pD3DEngine)), 1);
    }
}
GP4_IMPL(0x00495920, FUN_00495920, "cdecl(u8, u8) -> void; globals=fuzz:i32; gfields={0x00a663d8:u32{=0,1}, 0x00a66400:u32{=0,1,0x80}, 0x00a663ac:u32{=0,1}, 0x00a562e0:u8{=0,1}, 0x00a4dc28:ptr[0x2ae0]:{0x8:ptr[8]:{0:ptr[0x50]:{0x48:u32{=0x005a8350}}}, 0x2ac5:u8{=1}, 0x2ad8:u32{=0,0x20000}}}")
