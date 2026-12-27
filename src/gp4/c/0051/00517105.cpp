#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_nSplitHud_DeltaShowUntil GP4_GLOBAL(uint32_t, 0x0066fd38)
#define g_raceClock GP4_GLOBAL(uint32_t, 0x0066d814)
#define g_nSplitHud_RefTime GP4_GLOBAL(uint32_t, 0x00891514)
#define g_nSplitHud_DeltaTime GP4_GLOBAL(int32_t, 0x00891518)

static inline uint8_t FontChar(uint8_t c) {
    if (c == 0x2d) {
        c = 0x15;
    }
    if (c >= 0x30 && c <= 0x39) {
        c -= 0x1a;
    }
    return c;
}

// Shows "own split - fastest split" as +x.xxx / -x.xxx; CF=1 shown, CF=0 not
// (after gp4-decomp's note, deoka31). All registers are preserved.
// FUNCTION: GP4 0x00517105
void __cdecl SplitHud_ShowSplitDelta_CF(gp4::Regs* r) {
    if (g_nSplitHud_DeltaShowUntil != 0 &&
        static_cast<int32_t>(g_raceClock - g_nSplitHud_DeltaShowUntil) < 0 && g_nSplitHud_RefTime != 0) {
        GP4_GLOBAL(uint8_t, 0x00891527) = 0;
        GP4_GLOBAL(uint8_t, 0x00891528) = 0xff;

        gp4::Regs s = *r;
        s.st_in = 0;
        s.st_out = 0;
        const uint32_t car = GP4_GLOBAL(uint32_t, 0x00679d30);
        s.esi = car;
        gp4::call_regs(0x00516e0f, s);
        if ((s.eflags & gp4::flags::CF) == 0 && s.eax != 0x20000000u) {
            const uint32_t ref = g_nSplitHud_RefTime;
            s.ecx = ref;
            if (ref != 0x20000000u) {
                s.eax -= ref;
                if ((GP4_GLOBAL(uint32_t, 0x00852d64) & 0x800) != 0 &&
                    static_cast<int32_t>(s.eax) != g_nSplitHud_DeltaTime) {
                    GP4_GLOBAL(uint32_t, 0x00852d64) &= 0xfffff7ff;
                }
                g_nSplitHud_DeltaTime = static_cast<int32_t>(s.eax);
                GP4_GLOBAL(uint32_t, 0x00a4b338) = s.eax;

                int32_t mode = static_cast<int32_t>(GP4_GLOBAL(uint32_t, 0x007a8e9a) - 6);
                if (mode < 0xc) {
                    mode = 0xc;
                }
                s.eax = static_cast<uint32_t>(mode);
                gp4::call_regs(0x0054cb71, s);

                s.eax = GP4_GLOBAL(uint32_t, 0x00833f58) + GP4_GLOBAL(uint32_t, 0x00833f70);
                const uint32_t oldLine = GP4_GLOBAL(uint32_t, 0x007a8e82);
                GP4_GLOBAL(uint32_t, 0x007a8e82) = s.eax;
                s.eax = 0xb;
                gp4::call_regs(0x0051d187, s);
                s.eax = (s.eax & 0xffffff00u) | *reinterpret_cast<const uint8_t*>(s.esi + 0x7c);
                gp4::call_regs(0x0051f2af, s);
                GP4_GLOBAL(uint32_t, 0x00a4b33c) = s.eax;
                s.eax = (s.eax & 0xffffff00u) | 0x4f;
                gp4::call_regs(0x0051d48e, s);
                s.eax &= 0xffffff00u;
                gp4::call_regs(0x0051d494, s);
                GP4_GLOBAL(uint8_t, 0x0088fd94) = 2;
                GP4_GLOBAL(uint8_t, 0x0088fd95) = 3;
                GP4_GLOBAL(uint8_t, 0x0088fd96) = 0;
                GP4_GLOBAL(uint8_t, 0x0088fd97) = 0;
                s.eax &= 0xffffff00u;
                gp4::call_regs(0x00516927, s);

                const uint32_t focus = s.esi;
                s.esi = s.eax;
                gp4::call_regs(0x00516d94, s);
                s.esi = focus;

                uint8_t* out = reinterpret_cast<uint8_t*>(s.edi);
                *out++ = FontChar(0x20);
                *out++ = FontChar(0x20);
                *out++ = FontChar(0x20);
                *out++ = FontChar(0x20);
                GP4_GLOBAL(uint8_t, 0x0088fda0) = 0x27;
                *out++ = 2;
                *out++ = GP4_GLOBAL(uint8_t, 0x0088fda0);
                *out++ = FontChar(g_nSplitHud_DeltaTime < 0 ? 0x2d : 0x2b);
                *out++ = FontChar(0x20);
                s.edi = reinterpret_cast<uintptr_t>(out);

                int32_t delta = g_nSplitHud_DeltaTime;
                if (delta < 0) {
                    delta = -delta;
                }
                s.eax = static_cast<uint32_t>(delta);
                gp4::call_regs(0x00516954, s);
                gp4::call_regs(0x00516940, s);
                GP4_GLOBAL(uint8_t, 0x00891528) = 0xff;
                s.eax = (s.eax & 0xffffff00u) | *reinterpret_cast<const uint8_t*>(s.esi + 0x7c);
                gp4::call_regs(0x0051f2af, s);
                GP4_GLOBAL(uint32_t, 0x00a4b33c) = s.eax;
                s.eax = GP4_GLOBAL(uint32_t, 0x007a8e9a);
                gp4::call_regs(0x0054cb71, s);
                GP4_GLOBAL(uint32_t, 0x007a8e82) = oldLine;
                GP4_GLOBAL(uint8_t, 0x00891527) = 0;
                GP4_GLOBAL(uint8_t, 0x00891528) = 0xff;
                r->eflags |= gp4::flags::CF;
                return;
            }
        }
    }
    GP4_GLOBAL(uint8_t, 0x00891527) = 0;
    GP4_GLOBAL(uint8_t, 0x00891528) = 0xff;
    r->eflags &= ~static_cast<uint32_t>(gp4::flags::CF);
}
GP4_IMPL(0x00517105, SplitHud_ShowSplitDelta_CF, "regs(eax:u32, edx:u32) -> (eax, edx, cf); globals=fuzz:i32; gfields={0x0066fd38:u32{=0,0x2000,0x3000,0x3000}, 0x0066d814:u32{=0x1000,0x2500,0x4000}, 0x00891514:u32{=0,0x20000000,0x10000,0x20000,0x10000,0x20000}, 0x00891518:i32{=0,0x1000,0xfffff000,0x8000}, 0x0089151c:u32{=0,1,2}, 0x00679d30:ptr[0x80]:{0*4/12:u32{=0x20000000,0x10000,0x18000,0x20000,0x28000},0x7c:u8[0..63]}}")
