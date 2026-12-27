#include <gp4/gp4.h>
#include <gp4/x87.h>

#define DAT_viewMode GP4_GLOBAL(uint8_t, 0x0066d7a4)
#define DAT_swing GP4_GLOBAL(uint16_t, 0x00852d92)
#define DAT_swingLimit GP4_GLOBAL(uint16_t, 0x00852dea)
#define DAT_lookX GP4_GLOBAL(int32_t, 0x009630b4)
#define DAT_lookY GP4_GLOBAL(int32_t, 0x009630b8)
#define DAT_lookZ GP4_GLOBAL(int32_t, 0x009630bc)

// Cosine table word of an angle folded into 0..0x4000.
static inline int32_t Q14Cos(uint16_t angle) {
    const uint32_t offset = (static_cast<uint32_t>(angle) >> 2) & 0xfffeu;
    return GP4_GLOBAL(int16_t, 0x007c5c5cu + offset);
}

static inline uint16_t Abs16(uint16_t v) {
    return static_cast<int16_t>(v) < 0 ? static_cast<uint16_t>(0 - v) : v;
}

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Chase camera behind the focus car (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x00526ac7
void __cdecl ChaseCam_SetupViewBehindFocusCar(gp4::Regs* regs) {
    gp4::Regs r = *regs;
    r.st_in = 0;
    r.st_out = 0;
    r.st_xin_mask = 0;
    r.st_xout_mask = 0;
    r.esi = GP4_GLOBAL(uint32_t, 0x00679d30);
    r.edx = DAT_viewMode == 0xa0 ? 1 : 0;
    r.eax = 0x100 + GP4_ARRAY(int32_t, 0x00852dc4)[r.edx];
    gp4::call_regs(0x00526393, r);

    r.eax = GP4_FIELD(uint32_t, GP4_GLOBAL(uint32_t, 0x00679d30), 0x1c);
    GP4_GLOBAL(uint32_t, 0x00679b78) = r.eax;
    gp4::call_regs(0x00526465, r);
    gp4::call_regs(0x0051eea7, r);

    const uint32_t car = r.esi;
    r.edx = 0x00854194;
    r.eax = static_cast<int32_t>(GP4_FIELD(int16_t, car, 0x58));
    GP4_GLOBAL(int32_t, 0x008754b8) = static_cast<int32_t>(r.eax);
    r.eax = static_cast<int32_t>(GP4_FIELD(int16_t, car, 0x5a));
    GP4_GLOBAL(int32_t, 0x008754bc) = static_cast<int32_t>(r.eax);
    r.eax = static_cast<int32_t>(GP4_FIELD(int16_t, car, 0x5c));
    GP4_GLOBAL(int32_t, 0x008754c0) = static_cast<int32_t>(r.eax);
    GP4_GLOBAL(double, 0x0085424c) = static_cast<double>(GP4_GLOBAL(int32_t, 0x008754b8));
    GP4_GLOBAL(double, 0x00854254) = static_cast<double>(GP4_GLOBAL(int32_t, 0x008754bc));
    GP4_GLOBAL(double, 0x0085425c) = static_cast<double>(GP4_GLOBAL(int32_t, 0x008754c0));
    gp4::call_regs(0x0051eecd, r);

    GP4_GLOBAL(int32_t, 0x008754ac) = gp4::x87::fistp32(GP4_GLOBAL(double, 0x00854234));
    GP4_GLOBAL(int32_t, 0x008754b0) = gp4::x87::fistp32(GP4_GLOBAL(double, 0x0085423c));
    GP4_GLOBAL(int32_t, 0x008754b4) = gp4::x87::fistp32(GP4_GLOBAL(double, 0x00854244));
    GP4_GLOBAL(int32_t, 0x00679c0c) += GP4_GLOBAL(int32_t, 0x008754ac);
    GP4_GLOBAL(int32_t, 0x00679c10) += GP4_GLOBAL(int32_t, 0x008754b0);
    r.eax = GP4_GLOBAL(uint32_t, 0x008754b4);
    GP4_GLOBAL(int32_t, 0x00679c14) += static_cast<int32_t>(r.eax);

    const int32_t hold = GP4_GLOBAL(int32_t, 0x00852dbc);
    if (hold == 0 ||
        static_cast<int32_t>(GP4_GLOBAL(uint32_t, 0x0066d814) - static_cast<uint32_t>(hold)) >= 0) {
        DAT_swing = GP4_FIELD(uint16_t, r.esi, 0x18);
        GP4_GLOBAL(uint8_t, 0x00852d90) = 0x80;
        r.eax = 10;
        gp4::call_regs(0x00409a1f, r);
        if (r.eflags & 1u) {
            uint16_t step = static_cast<uint16_t>(GP4_FIELD(uint16_t, r.esi, 0x18) - DAT_swing);
            if (static_cast<int16_t>(step) < 0) {
                step = static_cast<uint16_t>(0 - step);
                if (step >= DAT_swingLimit) step = DAT_swingLimit;
                step = static_cast<uint16_t>(0 - step);
            } else if (step >= DAT_swingLimit) {
                step = DAT_swingLimit;
            }
            DAT_swing = static_cast<uint16_t>(DAT_swing + step);
        }
    }
    uint16_t angle = DAT_swing;
    if (GP4_GLOBAL(uint8_t, 0x0093245c) == 0xff) {
        angle = 0;
        DAT_swing = 0;
    }
    if (DAT_viewMode & 0x10) angle = static_cast<uint16_t>(angle + 0x8000);

    const int32_t sine = Q14Cos(Abs16(angle));
    const int32_t cosine = Q14Cos(Abs16(static_cast<uint16_t>(0x4000 - angle)));

    DAT_lookX = static_cast<int32_t>(static_cast<uint32_t>(static_cast<uint64_t>(
        static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(
            static_cast<int32_t>(GP4_GLOBAL(int16_t, 0x00679c08))) << 3)) * cosine) >> 14));
    GP4_GLOBAL(int32_t, 0x007a8dd4) = static_cast<int32_t>(
        static_cast<uint32_t>(DAT_lookX) + GP4_GLOBAL(uint32_t, 0x00679c0c));
    DAT_lookZ = static_cast<int32_t>(static_cast<uint32_t>(static_cast<uint64_t>(
        static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(
            static_cast<int32_t>(GP4_GLOBAL(int16_t, 0x00679c08))) << 3)) * sine) >> 14));
    GP4_GLOBAL(int32_t, 0x007a8ddc) = static_cast<int32_t>(
        static_cast<uint32_t>(DAT_lookZ) + GP4_GLOBAL(uint32_t, 0x00679c14));

    r.edx = DAT_viewMode == 0xa0 ? 1 : 0;
    r.eax = (GP4_GLOBAL(uint32_t, 0x00679c20) +
             static_cast<uint32_t>(GP4_ARRAY(int32_t, 0x00852dcc)[r.edx])) << 3;
    DAT_lookY = static_cast<int32_t>(r.eax);
    r.eax += GP4_GLOBAL(uint32_t, 0x00679c10);
    r.ecx = static_cast<uint32_t>(sine);
    gp4::call_regs(0x005269ff, r);
    GP4_GLOBAL(uint32_t, 0x007a8dd8) = r.eax;
    DAT_lookX = static_cast<int32_t>(0u - static_cast<uint32_t>(DAT_lookX));
    DAT_lookY = static_cast<int32_t>(0u - static_cast<uint32_t>(DAT_lookY));
    DAT_lookZ = static_cast<int32_t>(0u - static_cast<uint32_t>(DAT_lookZ));

    const uint32_t slope = r.ecx;
    gp4::call_regs(0x0050ab86, r);
    GP4_GLOBAL(uint16_t, 0x00679b90) = static_cast<uint16_t>(r.eax);
    GP4_GLOBAL(uint16_t, 0x00679b5c) = static_cast<uint16_t>(r.eax);
    uint16_t pitch = static_cast<uint16_t>(r.edx + slope);
    if (GP4_GLOBAL(uint8_t, 0x007ad869) != 0)
        pitch = static_cast<uint16_t>(pitch + GP4_GLOBAL(uint16_t, 0x006f3b1c));
    else
        pitch = static_cast<uint16_t>(pitch + GP4_GLOBAL(uint16_t, 0x006f3b1e));
    pitch = static_cast<uint16_t>(pitch + GP4_GLOBAL(uint16_t, 0x00875208));
    GP4_GLOBAL(uint16_t, 0x00679b5e) = pitch;
    GP4_GLOBAL(uint16_t, 0x00891510) = 0;
    r.ecx = slope;
    gp4::call_regs(0x0052728c, r);
    gp4::call_regs(0x0051e5b2, r);
    GP4_GLOBAL(uint32_t, 0x00679d2c) = 0;
    regs->esi = r.esi;
    regs->edi = r.edi;
    regs->ebp = r.ebp;
}
GP4_IMPL(0x00526ac7, ChaseCam_SetupViewBehindFocusCar, "regs() -> (esi, edi, ebp); globals=fuzz:i32+layout=geom_008943a0+trackgeo_008943a0; gfields={0x00679d30:ptr[0x41c]:{*bytes,0x1c:u32{=0x8943a0,0x894500,0x894660,0x8947c0,0x894920,0x894a80,0x894be0,0x894d40,0x895160,0x895c60}}, 0x0066d7a4:u8{=0xa0,0xb0,0x20}, 0x00852dc4:i32[-0x100..0x1000], 0x00852dc8:i32[-0x100..0x1000], 0x00852dcc:i32[-0x1000..0x1000], 0x00852dd0:i32[-0x1000..0x1000], 0x00852dbc:u32{0,1,0x1000}, 0x0093245c:u8{0,0xff}, 0x00852dea:u16{0,0x100,0x8000}, 0x007ad869:u8{0,0xff}}")
