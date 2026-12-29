#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005f0cc4.h>

#define g_nGameMode GP4_GLOBAL(int32_t, 0x007ad898)
#define DAT_00a71874 GP4_GLOBAL(uint8_t, 0x00a71874)
#define DAT_00a71878 GP4_GLOBAL(uint8_t, 0x00a71878)
#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)

// Callees, all on the sound manager at +0x80: 0x005a7460 (id, value), 0x005a7540 (id, frequency),
// 0x005a7580 (id, value), 0x005a7680 (id, value), 0x005a76c0 (id, value), 0x005a7770 (id),
// 0x005a77a0 (id), 0x005a7420 (id, x, y, z), 0x005a75c0 (id, min, max), 0x005a7990 (id, value).
static void SoundSetValue(void* m, uint32_t id, uint32_t v) { gp4::thiscall_<0x005a7460, int>(m, id, v); }
static void SoundSetRate(void* m, uint32_t id, uint32_t v) { gp4::thiscall_<0x005a7540, int>(m, id, v); }
static void SoundSet7580(void* m, uint32_t id, uint32_t v) { gp4::thiscall_<0x005a7580, int>(m, id, v); }
static void SoundSet7680(void* m, uint32_t id, uint32_t v) { gp4::thiscall_<0x005a7680, int>(m, id, v); }
static void SoundSet76c0(void* m, uint32_t id, int32_t v) { gp4::thiscall_<0x005a76c0, int>(m, id, v); }
static void SoundPlay(void* m, uint32_t id) { gp4::thiscall_<0x005a7770, int>(m, id); }

// The original's 0x60 bytes of locals. It reads some of them before writing them (ids[] without the
// side offset, the upper bytes of priority, dist[-1]), so they are kept in one block in its order.
#pragma pack(push, 1)
struct SoundFrame {
    uint8_t unused00[2];
    uint8_t side;
    uint8_t end;
    uint8_t count;
    uint8_t unused05[3];
    uint8_t index;
    uint8_t unused09[3];
    uint8_t offset;
    uint8_t unused0d[3];
    uint8_t staleCount;
    uint8_t unused11[3];
    uint8_t ids[4];
    uint32_t pos[3];
    uint8_t freshCount;
    uint8_t unused25[3];
    uint32_t sideIndex;
    uint32_t sideOffset;
    uint32_t remaining;
    uint32_t split;
    uint8_t fresh[4];
    uint8_t stale[4];
    uint32_t z;
    uint32_t y;
    uint32_t x;
    uint32_t priority;
    float dist[4];
};
#pragma pack(pop)

// FUNCTION: GP4 0x004c9560
int32_t __fastcall FUN_004c9560(Class_005f0cc4* self, void* /*edx*/) {
    SoundFrame f;
    self->field_0b2 = 1;
    if (g_nGameMode == 4) {
        self->field_0b3 = 0;
        self->field_0b4 = 0;
    } else {
        self->field_0b3 = 1;
        self->field_0b4 = 1;
    }

    if (reinterpret_cast<uint8_t*>(self->values_068[3])[0x2e] == 1) {
        if (self->flag_098 == 0) {
            SoundSetValue(reinterpret_cast<void*>(self->values_068[6]), self->words_084[0], 0);
            SoundSetRate(reinterpret_cast<void*>(self->values_068[6]), self->words_084[0], 0x5622);
            SoundSet7680(reinterpret_cast<void*>(self->values_068[6]), self->words_084[0], 0);
            SoundSet7580(reinterpret_cast<void*>(self->values_068[6]), self->words_084[0], 0);
            SoundPlay(reinterpret_cast<void*>(self->values_068[6]), self->words_084[0]);
            self->flag_098 = 1;
        }
    } else {
        self->flag_098 = 0;
    }

    if (self->field_0b3 != 0) {
        const uint8_t* car = reinterpret_cast<uint8_t*>(self->values_068[3]);
        switch (car[0x2c + DAT_00a71878]) {
        case 3:
            self->value_09a = 900;
            self->field_09c = 0;
            break;
        case 4:
            self->value_09a = 500;
            self->field_09c = 0x708;
            self->value_0a0 = 300;
            break;
        case 5:
            self->value_09a = 0;
            self->field_09c = 900;
            self->value_0a0 = 0;
            break;
        default:
            self->value_09a = 5000;
            break;
        }
        const uint8_t* owner = reinterpret_cast<uint8_t*>(self->values_068[1]);
        const uint8_t* info = *reinterpret_cast<uint8_t* const*>(owner + 0x258);
        if (*reinterpret_cast<const uint32_t*>(info + 0x44) != 0) {
            self->value_09a += 900;
        }
        if (self->value_0a2 < self->value_09a) {
            self->value_0a2 += 50;
        }
        if (self->value_0a2 > self->value_09a) {
            self->value_0a2 -= 50;
        }
        if (self->value_0a2 < 5000) {
            SoundSetValue(reinterpret_cast<void*>(self->values_068[6]), self->words_084[1], self->value_0a2);
            SoundSet7680(reinterpret_cast<void*>(self->values_068[6]), self->words_084[1], 0);
            SoundSet7580(reinterpret_cast<void*>(self->values_068[6]), self->words_084[1], 1);
            SoundSet76c0(reinterpret_cast<void*>(self->values_068[6]), self->words_084[1], -10000);
            SoundSetRate(reinterpret_cast<void*>(self->values_068[6]), self->words_084[1], 0x5622);
            SoundPlay(reinterpret_cast<void*>(self->values_068[6]), self->words_084[1]);
            SoundSetValue(reinterpret_cast<void*>(self->values_068[6]), self->words_084[2], self->value_0a2);
            SoundSet7680(reinterpret_cast<void*>(self->values_068[6]), self->words_084[2], 0);
            SoundSet7580(reinterpret_cast<void*>(self->values_068[6]), self->words_084[2], 1);
            SoundSet76c0(reinterpret_cast<void*>(self->values_068[6]), self->words_084[2], 10000);
            SoundSetRate(reinterpret_cast<void*>(self->values_068[6]), self->words_084[2], 0x5208);
            SoundPlay(reinterpret_cast<void*>(self->values_068[6]), self->words_084[2]);
        } else {
            gp4::thiscall_<0x005a77a0, int>(reinterpret_cast<void*>(self->values_068[6]),
                                            static_cast<uint32_t>(self->words_084[1]));
            gp4::thiscall_<0x005a77a0, int>(reinterpret_cast<void*>(self->values_068[6]),
                                            static_cast<uint32_t>(self->words_084[2]));
        }
        if (self->field_09c != 0) {
            const int32_t roll = gp4::cdecl_<0x005a7a60, int>() & 0xffff;
            const int32_t range = gp4::cdecl_<0x005a7a70, int>() & 0xffff;
            if (roll < range / static_cast<int32_t>(self->field_09c)) {
                SoundSet7680(reinterpret_cast<void*>(self->values_068[6]), self->words_084[3], 0);
                SoundSet7580(reinterpret_cast<void*>(self->values_068[6]), self->words_084[3], 0);
                SoundSetValue(reinterpret_cast<void*>(self->values_068[6]), self->words_084[3], self->value_0a0);
                SoundSetRate(reinterpret_cast<void*>(self->values_068[6]), self->words_084[3], 0x2b11);
                SoundPlay(reinterpret_cast<void*>(self->values_068[6]), self->words_084[3]);
            }
        }
        SoundSet7680(reinterpret_cast<void*>(self->values_068[6]), self->words_084[4], 0);
        SoundSet7580(reinterpret_cast<void*>(self->values_068[6]), self->words_084[4], 1);
        SoundSetValue(reinterpret_cast<void*>(self->values_068[6]), self->words_084[4], 0);
        SoundSet76c0(reinterpret_cast<void*>(self->values_068[6]), self->words_084[4], -10000);
        SoundSetRate(reinterpret_cast<void*>(self->values_068[6]), self->words_084[4], 12000);
        SoundPlay(reinterpret_cast<void*>(self->values_068[6]), self->words_084[4]);
        SoundSet7680(reinterpret_cast<void*>(self->values_068[6]), self->words_084[5], 0);
        SoundSet7580(reinterpret_cast<void*>(self->values_068[6]), self->words_084[5], 1);
        SoundSetValue(reinterpret_cast<void*>(self->values_068[6]), self->words_084[5], 0);
        SoundSet76c0(reinterpret_cast<void*>(self->values_068[6]), self->words_084[5], 10000);
        SoundSetRate(reinterpret_cast<void*>(self->values_068[6]), self->words_084[5], 10000);
        SoundPlay(reinterpret_cast<void*>(self->values_068[6]), self->words_084[5]);
    }

    if (self->field_0b4 != 0) {
        const uint8_t* car = reinterpret_cast<uint8_t*>(self->values_068[3]);
        const uint32_t state = *reinterpret_cast<const uint32_t*>(car + 0x40);
        const bool active = state != 0 && state != 1 && state != 3;
        if (self->field_0a4 != 0 && active) {
            const uint8_t wheels = car[0x73];
            f.count = 4;
            if (wheels != 1) {
                f.count = 2;
            }
            if (DAT_00a71874 != static_cast<uint32_t>(wheels != 1)) {
                DAT_00a71874 = wheels != 1;
                self->field_0aa = 0xffffffff;
                self->field_0ae = 0xffffffff;
            }
            const uint8_t* car2 = reinterpret_cast<uint8_t*>(self->values_068[3]);
            f.side = 0;
            f.end = car2[0x73];
            f.split = car2[0x73] != 1;
            if (car2[0x72] != 0) {
                f.side = 1;
                f.end = 2;
            }
            for (; f.side < f.end; ++f.side) {
                f.offset = 0;
                if (f.split & static_cast<uint32_t>(f.side == 1)) {
                    f.offset = f.count;
                }
                const uint8_t* c = reinterpret_cast<uint8_t*>(self->values_068[3]);
                f.pos[0] = 0;
                f.pos[1] = 0;
                f.pos[2] = 0;
                float* posf = reinterpret_cast<float*>(f.pos);
                if (*reinterpret_cast<const uint32_t*>(c + f.side * 4) != 0x80) {
                    const uint32_t which = c[0x72] != 0 ? 0 : f.side;
                    const uint8_t* holder = reinterpret_cast<uint8_t*>(self->values_068[1]);
                    const uint32_t* obj = *reinterpret_cast<const uint32_t* const*>(holder + 0x208 + which * 4);
                    if (obj != nullptr) {
                        f.pos[0] = obj[5];
                        f.pos[1] = obj[6];
                        f.pos[2] = obj[7];
                    }
                } else {
                    posf[0] = *reinterpret_cast<const float*>(c + 8 + f.side * 4);
                    posf[1] = *reinterpret_cast<const float*>(c + 0x10 + f.side * 4);
                    posf[2] = *reinterpret_cast<const float*>(c + 0x18 + f.side * 4);
                }

                // Keep the `count` nearest emitters.
                for (f.index = 0; f.index < self->value_0a8; ++f.index) {
                    const float* p = reinterpret_cast<const float*>(self->field_0a4) + f.index * 3;
                    const gp4::x87::Ext dx = gp4::x87::ext_f32(p[0]) - gp4::x87::ext_f32(posf[0]);
                    const gp4::x87::Ext dy = gp4::x87::ext_f32(p[1]) - gp4::x87::ext_f32(posf[1]);
                    const gp4::x87::Ext dz = gp4::x87::ext_f32(p[2]) - gp4::x87::ext_f32(posf[2]);
                    const float sq = gp4::x87::narrow_f32((dz * dz + dy * dy) + dx * dx);
                    // sqrt of a float: rounding it through double changes neither the f32 store nor the
                    // compare with an f32 below.
                    const double d = gp4::cdecl_<0x005a7a30, double>(sq);
                    if (f.index < f.count) {
                        f.dist[f.offset + f.index] = static_cast<float>(d);
                        f.ids[f.offset + f.index] = f.index;
                    } else {
                        int8_t slot = -1;
                        float worst = DAT_005f0420;
                        for (uint8_t k = 0; k < f.count; ++k) {
                            if (worst < f.dist[f.offset + k]) {
                                slot = static_cast<int8_t>(k + f.offset);
                                worst = f.dist[f.offset + k];
                            }
                        }
                        if (worst > d) {
                            f.dist[slot] = static_cast<float>(d);
                            f.ids[slot] = f.index;
                        }
                    }
                }

                // Voices whose emitter dropped out of the set take over the newly chosen emitters.
                int16_t* playing = reinterpret_cast<int16_t*>(&self->field_0aa);
                f.staleCount = 0;
                f.freshCount = 0;
                for (f.index = 0; f.index < f.count; ++f.index) {
                    int m = 0;
                    for (; m < f.count; ++m) {
                        if (playing[f.offset + f.index] == f.ids[f.offset + m]) {
                            break;
                        }
                    }
                    if (m >= f.count) {
                        f.stale[f.staleCount++] = f.index;
                    }
                }
                for (f.index = 0; f.index < f.count; ++f.index) {
                    int m = 0;
                    for (; m < f.count; ++m) {
                        if (playing[f.offset + m] == f.ids[f.offset + f.index]) {
                            break;
                        }
                    }
                    if (m >= f.count) {
                        f.fresh[f.freshCount++] = f.index;
                    }
                }
                for (uint32_t k = 0; k < f.staleCount; ++k) {
                    // The original reads ids[] without the side offset here.
                    playing[f.stale[k] + f.offset] = f.ids[f.fresh[k]];
                }

                if (f.count != 0) {
                    *reinterpret_cast<uint8_t*>(&f.priority) = static_cast<uint8_t>(f.side - 1);
                    uint32_t rate = 0x2729;
                    const int16_t* voice = playing + f.offset;
                    f.remaining = f.count;
                    do {
                        const uint32_t* p = reinterpret_cast<const uint32_t*>(self->field_0a4) + *voice * 3;
                        const uint32_t id = *reinterpret_cast<const uint16_t*>(
                            reinterpret_cast<const uint8_t*>(voice) - 0x1a);
                        f.x = p[0];
                        f.y = p[1];
                        f.z = p[2];
                        SoundSet7680(reinterpret_cast<void*>(self->values_068[6]), id, 1);
                        gp4::thiscall_<0x005a7420, int>(reinterpret_cast<void*>(self->values_068[6]), id, f.x,
                                                        f.y, f.z);
                        gp4::thiscall_<0x005a75c0, int>(reinterpret_cast<void*>(self->values_068[6]), id,
                                                        0x41a00000, 0x4b189680);
                        SoundSetValue(reinterpret_cast<void*>(self->values_068[6]), id, 0);
                        SoundSet7580(reinterpret_cast<void*>(self->values_068[6]), id, 1);
                        SoundSetRate(reinterpret_cast<void*>(self->values_068[6]), id, rate);
                        gp4::thiscall_<0x005a7990, int>(reinterpret_cast<void*>(self->values_068[6]), id,
                                                        f.priority);
                        SoundPlay(reinterpret_cast<void*>(self->values_068[6]), id);
                        ++voice;
                        rate += 1000;
                    } while (--f.remaining != 0);
                }
            }
        }
    }
    gp4::cdecl_<0x005ae990, void>();
    return 0;
}
GP4_IMPL(0x004c9560, FUN_004c9560,
         "thiscall(ptr[0xb8]:{0x6c:ptr[0x260]:{0x208*2/4:nptr[0x20]:{0x14*3/4:f32[-50..50]}, 0x258:ptr[0x48]:{0x44:u32{=0,1}}}, 0x74:ptr[0x80]:{0*4/4:u32{=0x80,0}, 8*6/4:f32[-50..50], 0x2c*2/1:u8{=0,3,4,5}, 0x2e:u8{=0,1}, 0x40:u32{=0,1,2,3,4}, 0x72:u8{=0,0,1}, 0x73:u8{=0,1,1,2,2}}, 0x80:ptr[0x10]:{4:nptr[0x20]:{8:ptr[0x20]:{0:u32{=0x005f9a10}, 6:u16{=10}, 8:ptr[0x40]:{0*10/4:nptr[0xb0]:{0x14:ptr[0x20]:{0:u32{=0x005f9c4c}, 6:u16{=0}}, 0x1c:ptr[0x2a0]:{0:u32{=0x005f9eb8}, 0x14:ptr[0x40]:bytes, 0x18:ptr[0x40]:{0*16/4:u32{=0}}, 4:ptr[0x18]:{0xc:ptr[0x10]:u32{=0,1,2}, 0x10:ptr[4]:bytes}, 0x1c:ptr[0x10]:{0*4/4:ptr[0x40]:{0xc:u32{=0}, 0x10:i32{=-1,0,1}}}, 0x20:ptr[0x10]:bytes, 0x2c:ptr[4]:u8{=0}, 0x36:u16[0..4], 0x3c:u8{=0}, 0x130*24/4:f32, 0x25c:ptr[0x80]:{0*32/4:nptr[16]:com=IDirectSoundBuffer}, 0x260:ptr[0x80]:{0*32/4:nptr[16]:com=IDirectSound3DBuffer}}, 0x3a:u8{=0,1}, 0x3b:u8{=0,1}, 0x54:u16{=0,1,2,3,0xffff}, 0x56:u8{=0,1}, 0x70:u16{=0,1,0xffff}, 0x72:u8{=0,1}, 0x76:u8{=0,1}, 0x8c:i8{=-1,0}}}, 0xc:ptr[8]:bytes}}}, 0x84:u16{=0}, 0x86:u16{=1}, 0x88:u16{=2}, 0x8a:u16{=3}, 0x8c:u16{=4}, 0x8e:u16{=5}, 0x90:u16{=6}, 0x92:u16{=7}, 0x94:u16{=8}, 0x96:u16{=9}, 0x98:u8{=0,1}, 0x9a:u16, 0x9c:u32{=0,1,900,1800,100000}, 0xa0:u16[0..400], 0xa2:u16{=0,449,500,900,950,1000,4999,5000,5050,6000,65535}, 0xa4:nptr[0x80]+0xc:{0*27/4:f32[-60..60]}, 0xa8:u16[4..8], 0xaa*4/2:i16[-1..7]}) -> i32; globals=fuzz:i32; gfields={0x007ad898:u32{=0,4}, 0x00a71874:u32{=0,1}, 0x00a71878:u8{=0,1}, 0x00a05c28:u32{=0,1}, 0x00a05c2c:u32{=0,1}, 0x00a05c30:u32{=0,1}}")
