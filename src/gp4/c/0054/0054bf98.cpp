#include <gp4/gp4.h>
#include <gp4/flags.h>

extern "C" void __cdecl __cpuid(int cpuInfo[4], int function_id);
extern "C" unsigned int __cdecl __readeflags(void);
extern "C" void __cdecl __writeeflags(unsigned int value);

// Processor detection (pushal / popal wrapper: every register comes back, only the flags of the last
// flag-writing instruction survive; each path below tracks them in `fl`). Without CPUID support (the
// AC / ID flag bits cannot be toggled) the name is "386" / "486". Otherwise it stores the stepping,
// model and family nibbles of CPUID leaf 1 ([0x833928..a]), sets [0x83392b] when the MMX bit is set, and
// picks the name string [0x83392c] from the vendor id of leaf 0 and the family / model.
// FUNCTION: GP4 0x0054bf98
void __cdecl CpuDetect_IdentifyProcessorName(gp4::Regs* r) {
    uint32_t fl = 0;
    const uint8_t present = GP4_GLOBAL(uint8_t, 0x0081d42a);
    fl = gp4::flags::sub8(present, 0);
    if (present != 0) {
        const unsigned int original = __readeflags();
        __writeeflags(original ^ 0x40000u);
        const unsigned int diff1 = __readeflags() ^ original;
        fl = gp4::flags::logic32(diff1);
        if (diff1 == 0) {
            GP4_GLOBAL(uint32_t, 0x0083392c) = 0x00833963u;  // "386"
        } else {
            __writeeflags(original ^ 0x200000u);
            const unsigned int diff2 = __readeflags() ^ original;
            fl = gp4::flags::logic32(diff2);
            if (diff2 == 0) {
                GP4_GLOBAL(uint32_t, 0x0083392c) = 0x00833967u;  // "486"
            } else {
                int id[4];
                __cpuid(id, 0);
                fl = gp4::flags::logic32(static_cast<uint32_t>(id[0]));
                if (id[0] == 0) {
                    GP4_GLOBAL(uint32_t, 0x0083392c) = 0x0083396bu;  // "586"
                } else {
                    __cpuid(id, 1);
                    const uint32_t version = static_cast<uint32_t>(id[0]);
                    const uint32_t features = static_cast<uint32_t>(id[3]);
                    GP4_GLOBAL(uint8_t, 0x00833928) = static_cast<uint8_t>(version & 0xf);
                    GP4_GLOBAL(uint8_t, 0x00833929) = static_cast<uint8_t>((version >> 4) & 0xf);
                    GP4_GLOBAL(uint8_t, 0x0083392a) = static_cast<uint8_t>((version >> 8) & 0xf);
                    fl = gp4::flags::logic32(features & 0x800000u);
                    if ((features & 0x800000u) != 0) GP4_GLOBAL(uint8_t, 0x0083392b) = 0xff;

                    __cpuid(id, 0);
                    const uint32_t b = static_cast<uint32_t>(id[1]);
                    const uint32_t d = static_cast<uint32_t>(id[3]);
                    const uint32_t c = static_cast<uint32_t>(id[2]);
                    uint32_t name = 0x0083396bu;  // "586"
                    fl = gp4::flags::sub32(b, 0x756e6547u);
                    bool intel = (b == 0x756e6547u);
                    if (intel) {
                        fl = gp4::flags::sub32(d, 0x49656e69u);
                        intel = (d == 0x49656e69u);
                    }
                    if (intel) {
                        fl = gp4::flags::sub32(c, 0x6c65746eu);
                        intel = (c == 0x6c65746eu);
                    }
                    if (intel) {
                        const uint8_t family = GP4_GLOBAL(uint8_t, 0x0083392a);
                        fl = gp4::flags::sub8(family, 4);
                        if (family < 4) {
                            name = 0x00833963u;  // "386"
                        } else if (family == 4) {
                            name = 0x00833967u;  // "486"
                        } else {
                            fl = gp4::flags::sub8(family, 5);
                            if (family == 5) {
                                name = 0x00833930u;  // "Pentium"
                            } else {
                                fl = gp4::flags::sub8(family, 6);
                                if (family == 6) {
                                    const uint8_t model = GP4_GLOBAL(uint8_t, 0x00833929);
                                    fl = gp4::flags::sub8(model, 1);
                                    if (model == 1) {
                                        name = 0x00833938u;  // "Pentium Pro"
                                    } else {
                                        fl = gp4::flags::sub8(model, 3);
                                        if (model != 3) fl = gp4::flags::sub8(model, 5);
                                        if (model == 3 || model == 5) {
                                            name = 0x00833944u;  // "Pentium II/Celeron"
                                        } else {
                                            fl = gp4::flags::sub8(model, 7);
                                            name = (model == 7) ? 0x00833957u : 0u;  // "Pentium III"
                                        }
                                    }
                                }
                            }
                        }
                    } else {
                        bool amd = false;
                        if (b != 0x756e6547u || d != 0x49656e69u || c != 0x6c65746eu) {
                            fl = gp4::flags::sub32(b, 0x68747541u);
                            amd = (b == 0x68747541u);
                            if (amd) {
                                fl = gp4::flags::sub32(d, 0x69746e65u);
                                amd = (d == 0x69746e65u);
                            }
                            if (amd) {
                                fl = gp4::flags::sub32(c, 0x444d4163u);
                                amd = (c == 0x444d4163u);
                            }
                        }
                        if (amd) {
                            name = 0x00833973u;  // "AMD 586"
                        } else {
                            fl = gp4::flags::sub32(b, 0x69727943u);
                            bool cyrix = (b == 0x69727943u);
                            if (cyrix) {
                                fl = gp4::flags::sub32(d, 0x736e4978u);
                                cyrix = (d == 0x736e4978u);
                            }
                            if (cyrix) {
                                fl = gp4::flags::sub32(c, 0x64616574u);
                                cyrix = (c == 0x64616574u);
                            }
                            name = cyrix ? 0x0083397bu : 0x0083396bu;  // "Cyrix 586" / "586"
                        }
                    }
                    GP4_GLOBAL(uint32_t, 0x0083392c) = name;
                }
            }
        }
    }
    r->st_in = 0;
    r->st_out = 0;
    r->eflags = gp4::flags::merge(r->eflags, fl);
}
GP4_IMPL(0x0054bf98, CpuDetect_IdentifyProcessorName, "regs() -> (cf, pf, af, zf, sf, of); globals=fuzz:i32; gfields={0x0081d42a:u8{=0,1}}")
