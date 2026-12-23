#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005f0e6c.h>

using gp4::x87::Ext;
using gp4::x87::ext_f32;
using gp4::x87::ext_i32;
using gp4::x87::ext_i64;
using gp4::x87::fcom;
using gp4::x87::narrow_f32;

static void* P(uint32_t p) { return reinterpret_cast<void*>(static_cast<uintptr_t>(p)); }
static uint8_t* B(uint32_t p) { return reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(p)); }
static uint32_t& U32(uint32_t p) { return *reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(p)); }
static uint16_t& U16(uint32_t p) { return *reinterpret_cast<uint16_t*>(static_cast<uintptr_t>(p)); }

static int32_t Ftol(const Ext& v) {
    gp4::Regs c = {};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, v);
    gp4::call_regs(0x005daabc, c);
    return static_cast<int32_t>(c.eax);
}

// sqrt/sin/cos helpers: the result stays in st0 across the cdecl trampoline (no FPU use) and is
// read at full precision through the empty routine 0x005ae990.
static Ext Math(uint32_t addr, uint32_t bits) {
    gp4::Regs c = {};
    const uint32_t args[1] = {bits};
    gp4::call_regs_cdecl(addr, c, args);
    gp4::Regs out = {};
    out.st_out = 1;
    gp4::call_regs(0x005ae990, out);
    return gp4::x87::out_st(out, 0);
}

static float F(uint32_t bits) { return *reinterpret_cast<float*>(&bits); }
static uint32_t Bits(float f) { return *reinterpret_cast<uint32_t*>(&f); }

// Sound manager calls (the entry `code` of the manager at self+0x78).
static void SetPitch(uint32_t m, uint32_t code, uint32_t v) { gp4::thiscall_<0x005a7540, int>(P(m), code, v); }
static void SetVolume(uint32_t m, uint32_t code, uint32_t v) { gp4::thiscall_<0x005a7460, int>(P(m), code, v); }
static void Stop(uint32_t m, uint32_t code) { gp4::thiscall_<0x005a77a0, int>(P(m), code); }
static void Start(uint32_t m, uint32_t code) { gp4::thiscall_<0x005a7770, int>(P(m), code); }
static bool Busy(uint32_t m, uint32_t code) { return gp4::thiscall_<0x005a7740, uint8_t>(P(m), code) != 0; }
static void SetLoop(uint32_t m, uint32_t code, int v) { gp4::thiscall_<0x005a7680, int>(P(m), code, v); }
static void Set76c0(uint32_t m, uint32_t code, int v) { gp4::thiscall_<0x005a76c0, int>(P(m), code, v); }
static void SetEnable(uint32_t m, uint32_t code, int v) { gp4::thiscall_<0x005a7580, int>(P(m), code, v); }
static void Set7640(uint32_t m, uint32_t code, int v) { gp4::thiscall_<0x005a7640, int>(P(m), code, v); }
static void Set7600(uint32_t m, uint32_t code, int v) { gp4::thiscall_<0x005a7600, int>(P(m), code, v); }
static void SetRange(uint32_t m, uint32_t code, uint32_t lo, uint32_t hi) {
    gp4::thiscall_<0x005a75c0, int>(P(m), code, lo, hi);
}
static void Position(uint32_t m, uint32_t code, uint32_t x, uint32_t y, uint32_t z) {
    gp4::thiscall_<0x005a7420, int>(P(m), code, x, y, z);
}
static void Velocity(uint32_t m, uint32_t code, uint32_t x, uint32_t y, uint32_t z) {
    gp4::thiscall_<0x005a73e0, int>(P(m), code, x, y, z);
}
static void GetValue(uint32_t m, uint32_t code, uint32_t* out) { gp4::thiscall_<0x005a7700, int>(P(m), code, out); }

static void Virtual0c(uint32_t object) {
    typedef void(__thiscall* Method)(void*);
    reinterpret_cast<Method>(reinterpret_cast<uint32_t*>(U32(object))[3])(P(object));
}

static void Release(uint32_t gadget) { gp4::thiscall_<0x004d2c00, uint32_t>(P(gadget), 0); }

// FUNCTION: GP4 0x004cfc50
int __fastcall FUN_004cfc50(Class_005f0e6c* self) {
    const uint32_t obj = U32(self->field_068 + 0x68);
    if (obj == 0) {
        return 1;
    }
    {
        gp4::Regs r = {};
        r.eax = self->field_068;
        gp4::call_regs(0x005ae990, r);
    }

    uint32_t v0, v1, v2;
    gp4::thiscall_<0x004d4cf0, int>(self->link_058, &v0, &v1, &v2);
    gp4::thiscall_<0x004d4c70, int>(self, v0, v1, v2);
    uint32_t w0, w1, w2;
    gp4::thiscall_<0x004d4d20, int>(self->link_058, &w0, &w1, &w2);
    gp4::thiscall_<0x004d4c90, int>(self, w0, w1, w2);

    const uint8_t gear = B(self->field_070 + 0x70)[GP4_GLOBAL(uint8_t, 0x00a71878)];
    if (self->field_0d2 == 0) {
        U32(obj + 0x90) = 0;
    }
    const int16_t step = static_cast<int16_t>(U16(obj + 0x94) - self->field_0d6);
    self->field_0d8 = U16(obj + 0x90);
    int32_t boost = static_cast<int32_t>(self->field_0dc);
    self->field_0d6 = U16(obj + 0x94);
    if (step > 0x3e8) {
        boost -= 2000;
    } else {
        boost += 300;
    }
    self->field_0dc = boost;
    if (static_cast<int32_t>(self->field_0dc) > 3000) {
        self->field_0dc = 3000;
    }
    if (static_cast<int32_t>(self->field_0dc) < 0) {
        self->field_0dc = 0;
    }

    const float speed = narrow_f32(ext_f32(F(U32(obj + 8))) * ext_f32(GP4_GLOBAL(float, 0x005f0df4))
        * ext_f32(GP4_GLOBAL(float, 0x005f0eb0)));
    const uint32_t track = self->field_070;
    const uint32_t lane = GP4_GLOBAL(uint8_t, 0x00a71878);
    const int32_t headingWord = *reinterpret_cast<int16_t*>(B(track + lane * 2 + 0x20));
    const float posX = F(U32(track + lane * 4 + 8));
    const uint32_t state88 = U32(obj + 0x88);
    const float posZ = F(U32(track + lane * 4 + 0x18));
    const uint32_t surface = U32(track + lane * 4);
    const uint32_t rpm = U32(obj + 0x94);
    const bool noSurface = surface == 0;
    const float heading = narrow_f32(ext_i32(headingWord) * ext_f32(GP4_GLOBAL(float, 0x005f0eac)));
    const uint32_t flags = U32(obj + 4);

    uint32_t tmp = rpm;
    float rpmF = narrow_f32(ext_i64(rpm));
    if (!(fcom(ext_i64(rpm), ext_f32(GP4_GLOBAL(float, 0x005f0ea8))) & 0x4100)) {
        rpmF = F(0x468ca000);
    } else if ((fcom(ext_f32(rpmF), ext_f32(GP4_GLOBAL(float, 0x005f0ea4))) & 0x500) == 0x100) {
        rpmF = F(0x43fa0000);
    }
    const float pitchF = narrow_f32(ext_f32(rpmF) * ext_f32(GP4_GLOBAL(float, 0x005f0ea0))
        * ext_f32(GP4_GLOBAL(float, 0x005f0848)) * ext_f32(GP4_GLOBAL(float, 0x005f0e9c))
        * ext_f32(GP4_GLOBAL(float, 0x005f0a38)) * ext_f32(GP4_GLOBAL(float, 0x005f0b68))
        * ext_f32(GP4_GLOBAL(float, 0x005f0e98)) * ext_f32(GP4_GLOBAL(float, 0x005f0e94)));

    const bool limiter = (flags & 0x10) == 0x10 || (flags & 8) == 8;
    bool shiftLight = false;
    if ((flags & 0x20) == 0x20 && U32(obj + 0x90) < 0x12c && rpm > 0x1f40) {
        shiftLight = true;
    }

    uint32_t edi = obj;

    bool gearUp = false;
    if (self->mode_0b8 == 1 && self->field_0d2 == 1 && gear > self->field_0ce && rpm > 0x1f40) {
        gearUp = true;
    }
    self->field_0ce = gear;
    if (gearUp) {
        Stop(self->field_078, self->words_07c[10]);
        const int r1 = gp4::cdecl_<0x005a7a60, int>() & 0xffff;
        edi = (r1 % 5) * 100;
        const int r2 = gp4::cdecl_<0x005a7a60, int>() & 0xffff;
        const int detune = (r2 % 10 - 5) * 500;
        SetVolume(self->field_078, self->words_07c[10], edi);
        GetValue(self->field_078, self->words_07c[10], &tmp);
        SetPitch(self->field_078, self->words_07c[10], static_cast<int16_t>(detune) + tmp);
        SetLoop(self->field_078, self->words_07c[10], 0);
        Start(self->field_078, self->words_07c[10]);
    }

    const bool flag1 = (flags & 1) == 1;
    const bool notFlag2 = (flags & 2) == 0;
    const bool flag4 = (flags & 4) == 4;
    if (self->mode_0b8 == 1) {
        bool startSound = false;
        bool stopSound = false;
        if (notFlag2) {
            switch (state88) {
            case 1:
                self->field_0ba = 0;
                startSound = true;
                break;
            case 2:
                startSound = true;
                break;
            default:
                stopSound = true;
                break;
            }
        } else {
            switch (state88) {
            case 0:
                self->field_0cd = 0;
                stopSound = true;
                break;
            case 3:
                self->field_0ba += 0x12c;
                startSound = true;
                break;
            default:
                stopSound = true;
                break;
            }
        }
        if (startSound) {
            self->field_0cd = 1;
            if (surface == 0) {
                SetLoop(self->field_078, self->words_07c[2], 0);
                SetEnable(self->field_078, self->words_07c[2], 1);
                SetVolume(self->field_078, self->words_07c[2], self->field_0ba);
                Start(self->field_078, self->words_07c[2]);
            } else {
                SetLoop(self->field_078, self->words_07c[3], 1);
                Position(self->field_078, self->words_07c[3], self->field_014, self->field_018, self->field_01c);
                Velocity(self->field_078, self->words_07c[3], self->field_020, self->field_024, self->field_028);
                SetEnable(self->field_078, self->words_07c[3], 1);
                SetVolume(self->field_078, self->words_07c[3], self->field_0ba);
                Start(self->field_078, self->words_07c[3]);
            }
        }
        if (stopSound) {
            Stop(self->field_078, self->words_07c[2]);
            Stop(self->field_078, self->words_07c[3]);
        }
    }

    if (flag4) {
        self->field_0d0 += 0x19;
        const uint16_t level = self->field_0d0;
        self->field_0d2 = 0;
        self->field_0d3 = 1;
        self->field_0d4 = 0;
        if (level > 0x7d0) {
            self->field_0d0 = 0x7d0;
        }
    } else {
        self->field_0d3 = 0;
        self->field_0d0 = 0;
        if (notFlag2 || flag1) {
            self->field_0d2 = 0;
            self->field_0d4 = 1;
        } else {
            self->field_0d2 = 1;
            self->field_0d4 = 0;
        }
    }

    int32_t bonus = 0;
    bool engineOn = self->field_0d2 != 0 ? limiter : false;
    if (U32(self->field_070 + 0x40) == 0) {
        engineOn = false;
    }

    if (self->mode_0b8 == 1) {
        if (engineOn) {
            SetPitch(self->field_078, self->words_07c[4], Ftol(ext_f32(pitchF)));
            edi = 0x2710;
            if (!(fcom(ext_f32(speed), ext_f32(GP4_GLOBAL(float, 0x005f0ae8))) & 0x100)) {
                edi = 0;
                bonus = Ftol((ext_f32(speed) - ext_f32(GP4_GLOBAL(float, 0x005f0ae8)))
                    * ext_f32(GP4_GLOBAL(float, 0x005f0b58)));
            }
            const int32_t load = 0x4000 - static_cast<int32_t>(U32(obj + 0x90));
            const int32_t t = Ftol(ext_i32(load) * ext_f32(GP4_GLOBAL(float, 0x005f0a38)));
            int32_t volume = static_cast<int32_t>(edi + static_cast<uint32_t>(t) * 3000u);
            if (volume < 0) {
                volume = 0;
            }
            SetVolume(self->field_078, (volume & 0xffff0000u) | self->words_07c[4], volume);
            if (surface == 0) {
                SetLoop(self->field_078, self->words_07c[4], 0);
            } else {
                SetLoop(self->field_078, self->words_07c[4], 1);
                Position(self->field_078, self->words_07c[4], self->field_014, self->field_018, self->field_01c);
                Velocity(self->field_078, self->words_07c[4], self->field_020, self->field_024, self->field_028);
            }
            SetEnable(self->field_078, self->words_07c[4], 1);
            Start(self->field_078, self->words_07c[4]);
        } else {
            Stop(self->field_078, self->words_07c[4]);
        }
    } else {
        const uint32_t code = (edi & 0xffff0000u) | static_cast<uint16_t>(self->field_0b4 + 0x95);
        if (engineOn) {
            if (self->field_0b4 == 0xffffffffu) {
                uint8_t* slots = B(self->field_06c) + 0x1fe;
                for (int i = 0; i < 3; ++i) {
                    if (slots[i] == 1) {
                        slots[i] = 0;
                        self->field_0b4 = i;
                        break;
                    }
                }
            }
            if (self->field_0b4 != 0xffffffffu) {
                SetPitch(self->field_078, code, Ftol(ext_f32(pitchF)));
                uint32_t base = 0x2710;
                if (!(fcom(ext_f32(speed), ext_f32(GP4_GLOBAL(float, 0x005f0ae8))) & 0x100)) {
                    base = (0x1388u - static_cast<uint32_t>(Ftol(ext_f32(speed))) * 100u) & 0xffffu;
                }
                const int32_t load = 0x4000 - static_cast<int32_t>(U32(obj + 0x90));
                const int32_t t = Ftol(ext_i32(load) * ext_f32(GP4_GLOBAL(float, 0x005f0a38)));
                int32_t volume = static_cast<int32_t>(base + static_cast<uint32_t>(t) * 3000u);
                if (volume < 0) {
                    volume = 0;
                }
                SetVolume(self->field_078, code, volume);
                SetLoop(self->field_078, code, 1);
                Position(self->field_078, code, self->field_014, self->field_018, self->field_01c);
                Velocity(self->field_078, code, self->field_020, self->field_024, self->field_028);
                SetEnable(self->field_078, code, 1);
                SetRange(self->field_078, code, 0x41200000, 0x4b989680);
                Start(self->field_078, code);
            }
        } else if (self->field_0b4 != 0xffffffffu) {
            Stop(self->field_078, code);
            B(self->field_06c + self->field_0b4)[0x1fe] = 1;
            self->field_0b4 = 0xffffffffu;
        }
    }

    if (self->mode_0b8 == 1) {
        if (self->field_0d2 != 0 && shiftLight) {
            uint16_t first;
            uint32_t second = 0xffffffffu;
            if (noSurface) {
                first = static_cast<uint16_t>(self->words_07c[11] + static_cast<uint16_t>(self->field_0bc));
            } else {
                const uint16_t bc = static_cast<uint16_t>(self->field_0bc);
                uint16_t high;
                if (surface == 0x80) {
                    first = self->words_07c[17];
                    high = self->words_07c[23];
                } else {
                    first = self->words_07c[14];
                    high = self->words_07c[20];
                }
                first = static_cast<uint16_t>(first + bc);
                second = 0xffff0000u | static_cast<uint16_t>(high + bc);
            }
            if (Busy(self->field_078, self->words_07c[23])) second = 0xffffffffu;
            if (Busy(self->field_078, self->words_07c[24])) second = 0xffffffffu;
            if (Busy(self->field_078, self->words_07c[25])) second = 0xffffffffu;
            if (Busy(self->field_078, self->words_07c[20])) second = 0xffffffffu;
            if (Busy(self->field_078, self->words_07c[21])) second = 0xffffffffu;
            if (Busy(self->field_078, self->words_07c[22])) second = 0xffffffffu;
            if (first != 0xffff) {
                const uint32_t code = (edi & 0xffff0000u) | first;
                Stop(self->field_078, code);
                const int r1 = gp4::cdecl_<0x005a7a60, int>() & 0xffff;
                const int volume = (r1 % 5) * 100;
                const int r2 = gp4::cdecl_<0x005a7a60, int>() & 0xffff;
                const int detune = (r2 % 10 - 5) * 500;
                SetVolume(self->field_078, code, volume);
                GetValue(self->field_078, code, &tmp);
                SetPitch(self->field_078, code, static_cast<int16_t>(detune) + tmp);
                if (noSurface) {
                    SetLoop(self->field_078, code, 0);
                    Set76c0(self->field_078, code, 0);
                    SetEnable(self->field_078, code, 0);
                } else {
                    SetLoop(self->field_078, code, 1);
                    Position(self->field_078, code, self->field_014, self->field_018, self->field_01c);
                    Velocity(self->field_078, code, self->field_020, self->field_024, self->field_028);
                    SetEnable(self->field_078, code, 0);
                    SetRange(self->field_078, code, 0x41f00000, 0x4b989680);
                    Set7640(self->field_078, code, -1000);
                }
                Start(self->field_078, code);
                self->field_0bc = static_cast<int32_t>(self->field_0bc + 1) % 3;
            }
            if (static_cast<uint16_t>(second) != 0xffff) {
                Stop(self->field_078, second);
                if (noSurface) {
                    SetLoop(self->field_078, second, 0);
                    Set76c0(self->field_078, second, 0);
                    SetVolume(self->field_078, second, 0);
                    SetEnable(self->field_078, second, 0);
                } else {
                    SetLoop(self->field_078, second, 1);
                    Position(self->field_078, second, self->field_014, self->field_018, self->field_01c);
                    Velocity(self->field_078, second, self->field_020, self->field_024, self->field_028);
                    SetVolume(self->field_078, second, 0);
                    SetEnable(self->field_078, second, 0);
                    SetRange(self->field_078, second, 0x41f00000, 0x4b989680);
                    Set7640(self->field_078, second, -1000);
                }
                Start(self->field_078, second);
            }
        }
        if (!noSurface) {
            for (edi = 0; static_cast<int32_t>(edi) < 3; ++edi) {
                Position(self->field_078, static_cast<uint16_t>(self->words_07c[23] + edi),
                         self->field_014, self->field_018, self->field_01c);
                Position(self->field_078, static_cast<uint16_t>(self->words_07c[17] + edi),
                         self->field_014, self->field_018, self->field_01c);
                Position(self->field_078, static_cast<uint16_t>(self->words_07c[14] + edi),
                         self->field_014, self->field_018, self->field_01c);
                Position(self->field_078, static_cast<uint16_t>(self->words_07c[20] + edi),
                         self->field_014, self->field_018, self->field_01c);
            }
        }
    } else if (shiftLight) {
        const uint16_t sample = U16(self->field_06c + U32(self->field_06c + 0xc) * 2 + 0x10);
        if (sample != 0xffff) {
            const uint32_t code = (edi & 0xffff0000u) | sample;
            Stop(self->field_078, code);
            SetLoop(self->field_078, code, 1);
            SetRange(self->field_078, code, 0x41f00000, 0x4b989680);
            Position(self->field_078, code, self->field_014, self->field_018, self->field_01c);
            Velocity(self->field_078, code, self->field_020, self->field_024, self->field_028);
            SetVolume(self->field_078, code, 0);
            SetEnable(self->field_078, code, 0);
            Start(self->field_078, code);
            U32(self->field_06c + 0xc) += 1;
            U32(self->field_06c + 0xc) = static_cast<int32_t>(U32(self->field_06c + 0xc)) % 6;
        }
    }

    if (self->mode_0b8 == 1) {
        if (self->field_0d4 == 0) {
            const uint32_t code = self->words_07c[26];
            if (!noSurface) {
                SetLoop(self->field_078, code, 1);
                Position(self->field_078, code, self->field_014, self->field_018, self->field_01c);
                SetRange(self->field_078, code, 0x40400000, 0x4b989680);
            } else {
                SetLoop(self->field_078, code, 0);
            }
            uint32_t volume = (edi & 0xffff0000u) | static_cast<uint16_t>(self->field_0dc);
            if (U32(obj + 0x90) < 0x12c) {
                volume = 0xbb8;
            }
            SetVolume(self->field_078, self->words_07c[26], volume);
            uint32_t value = Bits(pitchF);
            GetValue(self->field_078, self->words_07c[26], &value);
            const int32_t pitch = Ftol(ext_i64(U32(obj + 0x94)) * ext_f32(GP4_GLOBAL(float, 0x005f0e90))
                * ext_i32(static_cast<int32_t>(value)));
            SetPitch(self->field_078, self->words_07c[26], pitch);
            gp4::thiscall_<0x005a77d0, int>(P(self->field_078), self->words_07c[26], 1);
            if (static_cast<int16_t>(volume) > 0xbb8) {
                Stop(self->field_078, self->words_07c[26]);
            } else {
                Start(self->field_078, self->words_07c[26]);
            }
        }
    }

    if (self->mode_0b8 == 1) {
        if (self->field_0c2 != 1) {
            return 0;
        }
        const Ext dz = ext_f32(posZ) - ext_f32(F(self->field_01c));
        const Ext dx = ext_f32(posX) - ext_f32(F(self->field_014));
        const float square = narrow_f32(dz * dz + dx * dx);
        const Ext dist = Math(0x005a7a30, Bits(square));
        const uint8_t closer = (fcom(dist, ext_f32(self->limit_0e0)) & 0x500) == 0x100;
        const uint16_t nearStatus = fcom(dist, ext_f32(GP4_GLOBAL(float, 0x005f051c)));
        self->limit_0e0 = narrow_f32(dist);
        self->field_0e4 = closer;
        const Ext gain = (nearStatus & 0x500) == 0x100 ? ext_f32(GP4_GLOBAL(float, 0x005f04e4)) * dist
                                                       : ext_f32(GP4_GLOBAL(float, 0x005f0428));
        uint32_t x = self->field_014;
        uint32_t z = self->field_01c;
        if (surface == 0x80) {
            const float angle = narrow_f32(ext_f32(heading) * ext_f32(GP4_GLOBAL(float, 0x005f0e8c)));
            const float kd = narrow_f32(gain * dist);
            x = Bits(narrow_f32(Math(0x005a79f0, Bits(angle)) * ext_f32(kd) + ext_f32(posX)));
            z = Bits(narrow_f32(Math(0x005a7a00, Bits(angle)) * ext_f32(kd) + ext_f32(posZ)));
            gp4::thiscall_<0x004d3910, uint32_t>(P(self->first_298), 0x3f800000);
            uint32_t code = self->words_07c[8];
            SetLoop(self->field_078, code, 1);
            Position(self->field_078, code, self->field_014, self->field_018, self->field_01c);
            Velocity(self->field_078, code, self->field_020, self->field_024, self->field_028);
            Set7640(self->field_078, self->words_07c[8], -1000);
            Set7600(self->field_078, self->words_07c[8], -1000);
            SetEnable(self->field_078, self->words_07c[8], 1);
            int32_t volume = Ftol(ext_f32(kd) * ext_f32(GP4_GLOBAL(float, 0x005f0a54))
                - ext_f32(GP4_GLOBAL(float, 0x005f0e88)));
            if (volume > 0x2710) {
                volume = 0x2710;
            } else if (volume < 0) {
                volume = 0;
            }
            if ((fcom(ext_f32(speed), ext_f32(GP4_GLOBAL(float, 0x005f0a8c))) & 0x500) == 0x100) {
                const int32_t slow = Ftol(ext_f32(speed) - ext_f32(GP4_GLOBAL(float, 0x005f0a8c)));
                volume += static_cast<int32_t>(static_cast<uint32_t>(slow) * static_cast<uint32_t>(-100));
            }
            if (!(fcom(ext_f32(rpmF), ext_f32(GP4_GLOBAL(float, 0x005f0e2c))) & 0x4100)) {
                if (fcom(ext_f32(rpmF), ext_f32(GP4_GLOBAL(float, 0x005f0e84))) & 0x4100) {
                    volume -= Ftol((ext_f32(rpmF) - ext_f32(GP4_GLOBAL(float, 0x005f0e2c)))
                        * ext_f32(GP4_GLOBAL(float, 0x005f0518)) - ext_f32(GP4_GLOBAL(float, 0x005f0dc8)));
                }
            } else {
                volume += 0xbb8;
            }
            const int32_t rate = Ftol(ext_f32(rpmF) * ext_f32(GP4_GLOBAL(float, 0x005f0e80))
                * ext_f32(GP4_GLOBAL(float, 0x005f0e98)));
            SetPitch(self->field_078, self->words_07c[8], rate);
            SetVolume(self->field_078, self->words_07c[8], volume);
            SetRange(self->field_078, self->words_07c[8], 0x42c80000, 0x4d3ebc20);
            Start(self->field_078, self->words_07c[8]);

            uint8_t* raw = reinterpret_cast<uint8_t*>(self);
            int8_t* head = reinterpret_cast<int8_t*>(raw + 0x27c);
            const uint16_t revs = static_cast<uint16_t>(Ftol(ext_f32(rpmF)));
            *reinterpret_cast<uint16_t*>(raw + 0xec + *head * 2) = revs;
            *reinterpret_cast<uint16_t*>(raw + 0x11e + *head * 2) = static_cast<uint16_t>(volume);
            *reinterpret_cast<uint32_t*>(raw + 0x150 + *head * 4) = self->field_014;
            *reinterpret_cast<uint32_t*>(raw + 0x1b4 + *head * 4) = self->field_018;
            *reinterpret_cast<uint32_t*>(raw + 0x218 + *head * 4) = self->field_01c;
            const int8_t next = static_cast<int8_t>(*head + 1);
            *head = next;
            if (next >= 0x19) {
                *head = 0;
            }
            const int j = static_cast<int8_t>((*head + 0x16) % 0x19);
            const uint16_t oldRevs = *reinterpret_cast<uint16_t*>(raw + 0xec + j * 2);
            const uint32_t oldVolume = *reinterpret_cast<uint16_t*>(raw + 0x11e + j * 2);
            SetLoop(self->field_078, self->words_07c[9], 1);
            Position(self->field_078, self->words_07c[9], *reinterpret_cast<uint32_t*>(raw + 0x150 + j * 4),
                     *reinterpret_cast<uint32_t*>(raw + 0x1b4 + j * 4), *reinterpret_cast<uint32_t*>(raw + 0x218 + j * 4));
            Velocity(self->field_078, self->words_07c[9], self->field_020, self->field_024, self->field_028);
            Set7640(self->field_078, self->words_07c[9], -1000);
            Set7600(self->field_078, self->words_07c[9], -1000);
            SetEnable(self->field_078, self->words_07c[9], 1);
            const int32_t oldRate = Ftol(ext_i32(oldRevs) * ext_f32(GP4_GLOBAL(float, 0x005f0e7c))
                * ext_f32(GP4_GLOBAL(float, 0x005f0e98)));
            SetPitch(self->field_078, self->words_07c[9], oldRate);
            SetVolume(self->field_078, self->words_07c[9], oldVolume);
            SetRange(self->field_078, self->words_07c[9], 0x42c80000, 0x4d3ebc20);
            Start(self->field_078, self->words_07c[9]);
        } else {
            gp4::thiscall_<0x004d3910, uint32_t>(P(self->first_298), 0x3f800000);
            Stop(self->field_078, self->words_07c[8]);
            Stop(self->field_078, self->words_07c[9]);
        }

        bool changed = false;
        const uint32_t table = U32(self->field_06c + 0x258);
        const uint32_t index = GP4_GLOBAL(uint8_t, 0x00a71878);
        const uint32_t kind = U32(table + index * 4 + 0x14);
        const int32_t variant = *reinterpret_cast<int16_t*>(B(table + index * 2 + 0x3c));
        if (kind == 0) {
            if (self->field_0c4 != 0) {
                Release(self->first_298);
                Virtual0c(self->first_298);
                self->field_0c4 = 0;
                changed = true;
            }
            gp4::thiscall_<0x004d3920, void>(P(self->first_298), static_cast<uint16_t>(self->field_0d0 + bonus));
        } else {
            if (self->field_0c8 != static_cast<uint32_t>(variant) || self->field_0c4 != kind) {
                Release(self->first_298);
                Virtual0c(self->first_298);
                self->field_0c4 = kind;
                self->field_0c8 = variant;
                changed = true;
            }
            gp4::thiscall_<0x004d4c70, int>(P(self->first_298), x, self->field_018, z);
            gp4::thiscall_<0x004d4c90, int>(P(self->first_298), self->field_020, self->field_024, self->field_028);
            if (kind == 0x80) {
                gp4::thiscall_<0x004d3920, void>(P(self->first_298), static_cast<uint16_t>(self->field_0d0 + bonus));
            } else {
                gp4::thiscall_<0x004d3920, void>(P(self->first_298), static_cast<uint16_t>(self->field_0d0 + bonus));
            }
            gp4::thiscall_<0x004d4c50, int>(P(self->first_298), 0x41200000, 0x4b989680);
        }
        if (changed) {
            Release(self->first_298);
            Virtual0c(self->first_298);
            if (kind <= 0xc0) {
                switch (kind) {
                case 0:
                    self->first_298 = reinterpret_cast<uint32_t>(self->children_280[0]);
                    break;
                case 0x80:
                    self->first_298 = reinterpret_cast<uint32_t>(self->children_280[5]);
                    break;
                case 0xa0:
                    self->first_298 = reinterpret_cast<uint32_t>(self->children_280[3]);
                    break;
                case 0xb0:
                    self->first_298 = reinterpret_cast<uint32_t>(self->children_280[4]);
                    break;
                case 0xc0:
                    if (static_cast<uint32_t>(variant - 1) <= 9) {
                        self->first_298 = reinterpret_cast<uint32_t>(self->children_280[1]);
                    } else {
                        self->first_298 = reinterpret_cast<uint32_t>(self->children_280[2]);
                    }
                    break;
                }
            }
        }
        gp4::Regs r = {};
        r.ecx = self->first_298;
        const uint32_t load = U32(obj + 0x90);
        const uint32_t fill[2] = {static_cast<uint32_t>(Ftol(ext_f32(rpmF))), load};
        gp4::call_regs_stdcall(0x004d2c50, r, fill);
        const uint32_t on = (r.ecx & 0xffffff00u) | (self->field_0d4 == 0 ? 1u : 0u);
        gp4::thiscall_<0x004d2c00, uint32_t>(P(self->first_298), on);
        Virtual0c(self->first_298);
        return 0;
    }

    gp4::Regs r = {};
    const uint32_t child = reinterpret_cast<uint32_t>(self->child_29c);
    const uint32_t word0 = self->words_07c[0];
    r.ecx = child;
    r.eax = word0;
    const uint32_t a0[2] = {0, word0};
    gp4::call_regs_stdcall(0x004d28f0, r, a0);
    const uint32_t word1 = self->words_07c[1];
    r.ecx = reinterpret_cast<uint32_t>(self->child_29c);
    const uint32_t a1[2] = {1, word1};
    gp4::call_regs_stdcall(0x004d28f0, r, a1);

#define CALL1(addr, x)                                            \
    {                                                             \
        r.ecx = reinterpret_cast<uint32_t>(self->child_29c);      \
        const uint32_t a[1] = {static_cast<uint32_t>(x)};         \
        gp4::call_regs_stdcall(addr, r, a);                       \
    }
#define CALL2(addr, x, y)                                                          \
    {                                                                              \
        r.ecx = reinterpret_cast<uint32_t>(self->child_29c);                       \
        const uint32_t a[2] = {static_cast<uint32_t>(x), static_cast<uint32_t>(y)}; \
        gp4::call_regs_stdcall(addr, r, a);                                        \
    }
#define CALL3(addr, x, y, z)                                                                                \
    {                                                                                                       \
        r.ecx = reinterpret_cast<uint32_t>(self->child_29c);                                                \
        const uint32_t a[3] = {static_cast<uint32_t>(x), static_cast<uint32_t>(y), static_cast<uint32_t>(z)}; \
        gp4::call_regs_stdcall(addr, r, a);                                                                 \
    }
    CALL2(0x004d2810, 0, 0x1f40);
    CALL2(0x004d2810, 1, 0x32c8);
    CALL1(0x004d4c30, 1);
    CALL2(0x004d2890, 0, 0);
    CALL2(0x004d2890, 1, 0);
    CALL1(0x004d2950, 0);
    CALL1(0x004d2690, 0xbb8);
    CALL1(0x004d2960, 0);
    CALL2(0x004d27d0, 0, 0);
    CALL2(0x004d27d0, 1, 0);
    CALL1(0x004d2920, 0);
    CALL2(0x004d2750, 0, 0x1388);
    CALL2(0x004d26d0, 0, 0x3e80);
    CALL2(0x004d2790, 0, 0x1388);
    CALL2(0x004d2710, 0, 0);
    CALL2(0x004d2750, 1, 0xbb8);
    CALL2(0x004d26d0, 1, 0x4651);
    CALL2(0x004d2790, 1, 0xbb8);
    CALL2(0x004d2710, 1, 0x1f40);
    CALL2(0x004d2930, 0, 3);
    CALL3(0x004d4c70, self->field_014, self->field_018, self->field_01c);
    CALL3(0x004d4c90, self->field_020, self->field_024, self->field_028);
    CALL1(0x004d3920, self->field_0d0);
    CALL2(0x004d4c50, 0x41200000, 0x4b989680);
    const uint32_t load = U32(obj + 0x90);
    const int32_t revs = Ftol(ext_f32(rpmF));
    CALL2(0x004d2510, revs, load);
    CALL1(0x004d24e0, (r.edx & 0xffffff00u) | (self->field_0d4 == 0 ? 1u : 0u));
    Virtual0c(reinterpret_cast<uint32_t>(self->child_29c));
    return 0;
}
GP4_IMPL(0x004cfc50, FUN_004cfc50, "thiscall(ptr[0x2a0]:{*bytes, 0x14*6/4:f32{=0,1,-2.5,100}, 0x58:ptr[0x40]:{0*16/4:f32{=0,1,-2.5,100,3000}}, 0x68:ptr[0x70]:{0x68:nptr[0x98]:{4:u32{0x22,0x22,0x2a,0x32,0x20,0x21,0x24,0x30,0,8,0x10,2}, 8:f32{=0,1,5,20,60,100,400,-3}, 0x88:u32[0..4], 0x90:u32{=0,100,200,299,300,0x2000,0x4000,0x5000,0x6000}, 0x94:u32{=0,100,0x1f40,0x1f41,9000,9000,20000,40000}}}, 0x6c:ptr[0x260]:{0xc:u32[0..5], 0x10*6/2:u16{=0,1,2,0xffff,0x95}, 0x1fe*3/1:u8{0,1}, 0x258:ptr[0x50]:{0x14*2/4:u32{=0,0x80,0xa0,0xb0,0xc0,1}, 0x3c*2/2:i16[0..12]}}, 0x70:ptr[0x80]:{0*2/4:u32{=0,0x80,1}, 8*2/4:f32{=0,1,-2.5,100}, 0x18*2/4:f32{=0,1,-2.5,100}, 0x20*2/2:i16, 0x40:u32{=0,1,1}, 0x70*2/1:u8[0..3]}, 0x78:ptr[8]:{4:ptr[0x20]:{8:ptr[0x20]:{0:u32{=0x005f9a10}, 6:u16{=0x9f}, 8:ptr[0x280]:{0*160/4:ptr[0xa0]:{0x14:ptr[0x20]:{0:u32{=0x005f9c4c}, 6:u16{=0}, 8:ptr[0x20]:{0:u32{=0}}, 0xc:ptr[0x20]:bytes}, 0x1c:u32{=0}, 0x54:u16{=0xffff}, 0x58:u32, 0x60:u32, 0x72:u8{=0}, 0x76:u8{=0}, 0x8c:i8{=-1}}}, 0xc:ptr[0x140]:bytes}}}, 0x7c*27/2:u16[0..0x9f], 0xb4:u32{=0xffffffff,0,1,2}, 0xb8:u8{=0,1,1}, 0xba:u16, 0xbc:u32[0..5], 0xc2:u8{=0,1,1}, 0xc4:u32{=0,0x80,0xa0}, 0xc8:u32[0..12], 0xce:u8[0..3], 0xd0:u16[0..2100], 0xd2:u8{=0,1,1}, 0xd4:u8{=0,1}, 0xd6:u16, 0xdc:u32[0..3200], 0xe0:f32{=0,1,50,1000}, 0x27c:u8{=0,1,2,3,23,24}, 0x280*6/4:ptr[0xa8]:{0:ptr[0x40]:{0xc:u32{=0x005cb680}}, 0x8c:ptr[0x40]:{0:ptr[0x40]:{0x14:u32{=0x005a82a0}}, 0x14:ptr[0x20]:{0:u32{=0x005f9c4c}, 6:u16{=0}, 8:ptr[0x20]:{0:u32{=0}}, 0xc:ptr[0x20]:bytes}}, 0x9c:ptr[0x20]:{0x14:ptr[0x20]:{0:u32{=0x005f9c4c}, 6:u16{=0}, 8:ptr[0x20]:{0:u32{=0}}, 0xc:ptr[0x20]:bytes}}, 0xa0:ptr[0x20]:{0x14:ptr[0x20]:{0:u32{=0x005f9c4c}, 6:u16{=0}, 8:ptr[0x20]:{0:u32{=0}}, 0xc:ptr[0x20]:bytes}}}, 0x298:ptr[0xa8]:{0:ptr[0x40]:{0xc:u32{=0x005cb680}}, 0x9c:ptr[0x20]:{0x14:ptr[0x20]:{0:u32{=0x005f9c4c}, 6:u16{=0}, 8:ptr[0x20]:{0:u32{=0}}, 0xc:ptr[0x20]:bytes}}, 0xa0:ptr[0x20]:{0x14:ptr[0x20]:{0:u32{=0x005f9c4c}, 6:u16{=0}, 8:ptr[0x20]:{0:u32{=0}}, 0xc:ptr[0x20]:bytes}}}, 0x29c:ptr[0xa8]:{0:ptr[0x40]:{0xc:u32{=0x005cb680}}, 0x8c:ptr[0x40]:{0:ptr[0x40]:{0x14:u32{=0x005a82a0}}, 0x14:ptr[0x20]:{0:u32{=0x005f9c4c}, 6:u16{=0}, 8:ptr[0x20]:{0:u32{=0}}, 0xc:ptr[0x20]:bytes}}}}) -> i32; gfields={0x00a71878:u8{=0,1}}")
