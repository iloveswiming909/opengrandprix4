#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005f0db8.h>

using gp4::x87::Ext;

#define DAT_00a71878 GP4_GLOBAL(uint8_t, 0x00a71878)
#define K_005f0420 GP4_GLOBAL(float, 0x005f0420)
#define K_005f0424 GP4_GLOBAL(float, 0x005f0424)
#define K_005f0428 GP4_GLOBAL(float, 0x005f0428)
#define K_005f051c GP4_GLOBAL(float, 0x005f051c)
#define K_005f0770 GP4_GLOBAL(float, 0x005f0770)
#define K_005f0774 GP4_GLOBAL(float, 0x005f0774)
#define K_005f07ac GP4_GLOBAL(float, 0x005f07ac)
#define K_005f0a48 GP4_GLOBAL(float, 0x005f0a48)
#define K_005f0a8c GP4_GLOBAL(float, 0x005f0a8c)
#define K_005f0c18 GP4_GLOBAL(float, 0x005f0c18)
#define K_005f0dc8 GP4_GLOBAL(float, 0x005f0dc8)
#define K_005f0dcc GP4_GLOBAL(float, 0x005f0dcc)
#define K_005f0dd0 GP4_GLOBAL(float, 0x005f0dd0)
#define K_005f0dd4 GP4_GLOBAL(float, 0x005f0dd4)
#define K_005f0dd8 GP4_GLOBAL(float, 0x005f0dd8)
#define K_005f0ddc GP4_GLOBAL(float, 0x005f0ddc)
#define K_005f0de0 GP4_GLOBAL(float, 0x005f0de0)
#define K_005f0de4 GP4_GLOBAL(float, 0x005f0de4)
#define K_005f0de8 GP4_GLOBAL(float, 0x005f0de8)
#define K_005f0dec GP4_GLOBAL(float, 0x005f0dec)
#define K_005f0df0 GP4_GLOBAL(float, 0x005f0df0)
#define K_005f0df4 GP4_GLOBAL(float, 0x005f0df4)

static __forceinline Ext f(float v) { return gp4::x87::ext_f32(v); }

// CRT __ftol (truncating).
static __forceinline int32_t ftol(Ext v) {
    gp4::Regs c = {};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, v);
    gp4::call_regs(0x005daabc, c);
    return static_cast<int32_t>(c.eax);
}

static __forceinline bool below(unsigned status) {
    const unsigned bits = status & 0x500;
    return bits == 0x100 || bits == 0x400;
}

// speed * scale * top, capped at top and floored at top * K_005f0424.
static __forceinline float volume(float speed, uint32_t top) {
    const Ext n = gp4::x87::ext_i64(static_cast<int64_t>(top));
    const Ext r = f(speed) * f(K_005f0dec) * n;
    float v = gp4::x87::narrow_f32(r);
    if ((gp4::x87::fcom(r, n) & 0x4100) == 0) v = gp4::x87::narrow_f32(n);
    const Ext lo = n * f(K_005f0424);
    if (below(gp4::x87::fcom(f(v), lo))) v = gp4::x87::narrow_f32(lo);
    return v;
}

// The calls below go to the voice manager at +0x80 (values_070[4]).
static __forceinline void v_query(void* m, uint16_t id, uint32_t* out) {
    gp4::thiscall_<0x005a7700, int>(m, id, out);
}
static __forceinline void v_position(void* m, uint16_t id, uint32_t x, uint32_t y, uint32_t z) {
    gp4::thiscall_<0x005a7420, int>(m, id, x, y, z);
}
static __forceinline void v_velocity(void* m, uint16_t id, uint32_t x, uint32_t y, uint32_t z) {
    gp4::thiscall_<0x005a73e0, int>(m, id, x, y, z);
}
static __forceinline void v_set7460(void* m, uint16_t id, int32_t value) {
    gp4::thiscall_<0x005a7460, int>(m, id, value);
}
static __forceinline void v_set7540(void* m, uint16_t id, int32_t value) {
    gp4::thiscall_<0x005a7540, int>(m, id, value);
}
static __forceinline void v_set7580(void* m, uint16_t id, int32_t value) {
    gp4::Regs r = {};
    r.ecx = reinterpret_cast<uint32_t>(m);
    const uint32_t args[2] = {id, static_cast<uint32_t>(value)};
    gp4::call_regs_stdcall(0x005a7580, r, args);
}
static __forceinline void v_range(void* m, uint16_t id) {
    gp4::thiscall_<0x005a75c0, int>(m, id, 0x41200000, 0x4b989680);
}
static __forceinline void v_mode(void* m, uint16_t id, int32_t value) {
    gp4::thiscall_<0x005a7680, int>(m, id, value);
}
static __forceinline void v_set76c0(void* m, uint16_t id, int32_t value) {
    gp4::thiscall_<0x005a76c0, int>(m, id, value);
}
static __forceinline void v_start(void* m, uint16_t id) { gp4::thiscall_<0x005a7770, int>(m, id); }
static __forceinline void v_stop(void* m, uint16_t id) { gp4::thiscall_<0x005a77a0, int>(m, id); }

#define VOICES reinterpret_cast<void*>(self->values_070[4])
#define STATE reinterpret_cast<const uint8_t*>(self->field_06c)

// FUNCTION: GP4 0x004cb9a0
int32_t __fastcall FUN_004cb9a0(Class_005f0db8* self, void* /*edx*/) {
    const uint8_t* link = reinterpret_cast<const uint8_t*>(self->field_068);
    const uint8_t* state = *reinterpret_cast<const uint8_t* const*>(link + 0x68);
    self->field_06c = reinterpret_cast<uint32_t>(state);
    if (state == nullptr) return 1;

    const uint32_t* source = static_cast<const uint32_t*>(self->link_058);
    const uint32_t p14 = source[0x14 / 4];
    const uint32_t p18 = source[0x18 / 4];
    const uint32_t p1c = source[0x1c / 4];
    const uint32_t p20 = source[0x20 / 4];
    const uint32_t p24 = source[0x24 / 4];
    const uint32_t p28 = source[0x28 / 4];
    const float raw = *reinterpret_cast<const float*>(state + 8);
    const uint32_t* records = reinterpret_cast<const uint32_t*>(self->values_070[1]);
    const float speed = gp4::x87::narrow_f32(f(raw) * f(K_005f0df4) * f(K_005f0df0));
    const uint32_t flags = *reinterpret_cast<const uint32_t*>(state);
    const uint32_t kind = records[DAT_00a71878];

    if (link[0x8c] == 1) {
        uint32_t queried = p14;
        float vol;

        if (flags & 1) {
            v_query(VOICES, self->words_084[1], &queried);
            vol = volume(speed, queried);
            int32_t level = 0;
            if (below(gp4::x87::fcom(f(speed), f(K_005f0a8c)))) {
                level = ftol((f(K_005f0a8c) - f(speed)) * f(K_005f051c));
                if (static_cast<int16_t>(level) > 0x2710) level = 0x2710;
            }
            if (kind == 0x80) {
                v_mode(VOICES, self->words_084[1], 1);
                v_range(VOICES, self->words_084[1]);
            } else {
                v_mode(VOICES, self->words_084[1], 0);
                v_set76c0(VOICES, self->words_084[1], 0);
            }
            v_set7580(VOICES, self->words_084[1], 1);
            v_set7460(VOICES, self->words_084[1], level);
            v_set7540(VOICES, self->words_084[1], ftol(f(vol)));
            if (static_cast<int16_t>(level) < 0x1388) {
                v_start(VOICES, self->words_084[1]);
            } else {
                v_stop(VOICES, self->words_084[1]);
            }
        } else {
            v_stop(VOICES, self->words_084[1]);
        }

        if (*reinterpret_cast<const uint32_t*>(STATE) & 2) {
            v_query(VOICES, self->words_084[0], &queried);
            vol = volume(speed, queried);
            int32_t level = (0x19 - ftol(f(speed))) * 200;
            if (static_cast<int16_t>(level) < 0) level = 0;
            if (kind == 0x80) {
                v_mode(VOICES, self->words_084[0], 1);
                v_range(VOICES, self->words_084[0]);
            } else {
                v_mode(VOICES, self->words_084[0], 0);
                v_set76c0(VOICES, self->words_084[0], 0);
            }
            v_set7580(VOICES, self->words_084[0], 1);
            v_set7460(VOICES, self->words_084[0], level);
            v_set7540(VOICES, self->words_084[0], ftol(f(vol)));
            if (static_cast<int16_t>(level) < 0x1388) {
                v_start(VOICES, self->words_084[0]);
            } else {
                v_stop(VOICES, self->words_084[0]);
            }
        } else {
            v_stop(VOICES, self->words_084[0]);
        }

        if (*reinterpret_cast<const uint32_t*>(STATE) & 4) {
            uint32_t top;
            v_query(VOICES, self->field_096, &top);
            vol = volume(speed, top);
            Ext t = gp4::x87::fchs(f(K_005f0de0) - (f(speed) - f(K_005f0de8)) * f(K_005f0de4));
            if (below(gp4::x87::fcom(t, f(K_005f0ddc)))) t = f(K_005f0ddc);
            float att = gp4::x87::narrow_f32(t - f(K_005f0ddc));
            if (below(gp4::x87::fcom(f(speed), f(K_005f0a48)))) {
                const int32_t extra = ftol((f(K_005f0a48) - f(speed)) * f(K_005f0770));
                att = gp4::x87::narrow_f32(gp4::x87::ext_i32(extra) + f(att));
            }
            if (kind == 0x80) {
                v_mode(VOICES, self->field_096, 1);
            } else {
                v_mode(VOICES, self->field_096, 0);
                v_set76c0(VOICES, self->field_096, 0);
            }
            v_set7580(VOICES, self->field_096, 1);
            v_set7460(VOICES, self->field_096, ftol(f(att)));
            v_set7540(VOICES, self->field_096, ftol(f(vol)));
            if (below(gp4::x87::fcom(f(att), f(K_005f0dd8)))) {
                v_start(VOICES, self->field_096);
            } else {
                v_stop(VOICES, self->field_096);
            }
        } else {
            v_stop(VOICES, self->field_096);
        }

        if (*reinterpret_cast<const uint32_t*>(STATE) & 8) {
            Ext s = f(speed);
            if (below(gp4::x87::fcom(s, f(K_005f0a48)))) {
                s = f(K_005f0420);
            } else if ((gp4::x87::fcom(f(speed), f(K_005f07ac)) & 0x4100) == 0) {
                s = f(K_005f07ac);
            }
            const int32_t count = *reinterpret_cast<const int32_t*>(STATE + 0x8c);
            s = s * gp4::x87::ext_i32(count) * f(K_005f0c18);
            if ((gp4::x87::fcom(s, f(K_005f0dd4)) & 0x4100) == 0) s = f(K_005f0dd4);
            const Ext rest = f(K_005f0774) - s;
            float level = gp4::x87::narrow_f32(rest);
            if (below(gp4::x87::fcom(rest, f(K_005f0420)))) level = 0.0f;
            int32_t rate = (ftol(f(speed)) / 2 + 0x44) * 125;
            if (rate > 0x2b11) rate = 0x2b11;
            v_set7540(VOICES, self->words_084[3], rate);
            v_set7460(VOICES, self->words_084[3], ftol(f(level)));
            if (kind == 0x80) {
                v_mode(VOICES, self->words_084[3], 1);
                v_position(VOICES, self->words_084[3], p14, p18, p1c);
                v_velocity(VOICES, self->words_084[3], p20, p24, p28);
                v_range(VOICES, self->words_084[3]);
            } else {
                v_mode(VOICES, self->words_084[3], 0);
                v_set76c0(VOICES, self->words_084[3], 0);
            }
            v_start(VOICES, self->words_084[3]);
        } else {
            v_stop(VOICES, self->words_084[3]);
        }

        if (kind != 0x80) {
            const int32_t t = ftol(f(speed));
            int32_t level = 0x1388 - t * 700;
            if (level < 0) level = 0;
            uint32_t rate = static_cast<uint32_t>((t / 4 + 0x19) * 200) & 0xffff;
            if (rate > 0x2b11) rate = 0x2b11;
            v_set7460(VOICES, self->words_084[2], level);
            v_set7540(VOICES, self->words_084[2], rate);
            v_mode(VOICES, self->words_084[2], 0);
            v_start(VOICES, self->words_084[2]);
        } else {
            v_stop(VOICES, self->words_084[2]);
        }

        if (flags & 0x40) {
            const int32_t signedValue = *reinterpret_cast<const int32_t*>(STATE + 0x98);
            uint32_t value = static_cast<uint32_t>(signedValue < 0 ? 0 - static_cast<uint32_t>(signedValue)
                                                                   : static_cast<uint32_t>(signedValue));
            if (value > 0x50000) {
                value -= 0x50000;
                if (value > 0xf4240) value = 0xf4240;
                int32_t level = 0x7d0 - ftol(gp4::x87::ext_i64(static_cast<int64_t>(value)) * f(K_005f0dd0));
                if (level < 0) level = 0;
                v_stop(VOICES, self->words_084[4]);
                if (kind == 0) {
                    v_mode(VOICES, self->words_084[4], 0);
                } else {
                    v_mode(VOICES, self->words_084[4], 1);
                    v_position(VOICES, self->words_084[4], p14, p18, p1c);
                }
                v_set7460(VOICES, self->words_084[4], level);
                v_set7540(VOICES, self->words_084[4], 0x5622);
                v_range(VOICES, self->words_084[4]);
                v_start(VOICES, self->words_084[4]);
            }
        }

        if (flags & 0x80) {
            const int32_t signedValue = *reinterpret_cast<const int32_t*>(STATE + 0x9c);
            uint32_t value = static_cast<uint32_t>(signedValue < 0 ? 0 - static_cast<uint32_t>(signedValue)
                                                                   : static_cast<uint32_t>(signedValue));
            if (value < 0x493e0 || value <= 0x7a120) {
                if (value < 0x493e0) value = 0x493e0;
                value -= 0x10000;
                int32_t level = 0x7d0 - ftol(gp4::x87::ext_i64(static_cast<int64_t>(value)) * f(K_005f0dcc));
                if (below(gp4::x87::fcom(f(raw), f(K_005f0428)))) {
                    level += ftol((f(K_005f0428) - f(raw)) * f(K_005f0dc8));
                }
                if (kind == 0) {
                    v_mode(VOICES, self->words_084[5], 0);
                } else {
                    v_mode(VOICES, self->words_084[5], 1);
                    v_position(VOICES, self->words_084[5], p14, p18, p1c);
                    v_range(VOICES, self->words_084[5]);
                }
                v_set7580(VOICES, self->words_084[5], 1);
                v_set7460(VOICES, self->words_084[5], level);
                v_set7540(VOICES, self->words_084[5], 0x5622);
                v_start(VOICES, self->words_084[5]);
            }
        } else {
            v_stop(VOICES, self->words_084[5]);
        }
    }

    if (flags & 0x200) {
        v_stop(VOICES, self->words_084[6]);
        if (kind == 0) {
            v_mode(VOICES, self->words_084[6], 0);
        } else {
            v_mode(VOICES, self->words_084[6], 1);
            v_position(VOICES, self->words_084[6], p14, p18, p1c);
            v_range(VOICES, self->words_084[6]);
        }
        v_set7580(VOICES, self->words_084[6], 0);
        v_set7460(VOICES, self->words_084[6], 0);
        v_set7540(VOICES, self->words_084[6], 0x5622);
        v_start(VOICES, self->words_084[6]);
    }
    return 0;
}
GP4_IMPL(0x004cb9a0, FUN_004cb9a0,
         "thiscall(ptr[0x100]:{0x58:ptr[0x30]:{0x14*6/4:f32[-100..100]}, 0x68:ptr[0x90]:{0x68:nptr[0xa0]:{0:u32[0..0x3ff], 8:f32{-100.0,-10.0,0.0,0.5,1.0,10.0,50.0,100.0,200.0,300.0,400.0,1000.0,10000.0,100000.0,1000000.0}, 0x8c:i32{-2000,-50,0,1,10,50,500,5000,100000}, 0x98:i32[-2000000..2000000], 0x9c:i32[-600000..600000]}, 0x8c:u8{=1,1,1,0}}, 0x74:ptr[0x40]:{0*4/4:u32{=0x80,0,1}}, 0x80:ptr[0x10]:{4:ptr[0x20]:{8:ptr[0x20]:{0:u32{=0x005f9a10}, 6:u16{=4}, 8:ptr[0x10]:{0*4/4:ptr[0xb0]:{0x14:ptr[0x20]:{0:u32{=0x005f9c4c}, 4:u16{=0}, 6:u16{=0}, 8:ptr[0x40]:bytes, 0xc:ptr[0x20]:bytes}, 0x60:u32{=0,1,100,1000,22050,44100,1000000}, 0x1c:ptr[0x2a0]:{0:u32{=0x005f9eb8}, 0x20:ptr[0x40]:bytes, 0x36:u16{=0,3,4,8}, 4:ptr[32]:layout=chan_005b2190,0x10:u32{=0}, 0x14:ptr[0x80]:{0:u32{=0}}, 0x18:ptr[0x80]:{0:u32{=0}}, 0x2c:ptr[32]:u8{=0}, 0x3c:u8{=0}, 0x25c:ptr[0x80]:{0*32/4:nptr[16]:com=IDirectSoundBuffer}, 0x260:ptr[0x80]:{0*32/4:nptr[16]:com=IDirectSound3DBuffer}}, 0x3a:u8{=0,1}, 0x3b:u8{=0,1}, 0x54:u16[0..3], 0x56:u8{=0,1}, 0x70:u16{=0,1,2,3,0xffff}, 0x72:u8{=0,1}, 0x76:u8{=0,1}, 0x8c:i8{=-1,0}, 0x9c:f32[-4..4], 0xa0:u16}}, 0xc:ptr[8]:bytes}}}, 0x84*14/2:u16{=0,1,2,3}, 0x96:u16{=0,1,2,3}}) -> i32; gfields={0x00a71878:u8{=0,1,2,3}, 0x00a05c28:u32{=0,1}, 0x00a05c2c:u32{=0,1}, 0x00a05c30:u32{=0,1}}")
