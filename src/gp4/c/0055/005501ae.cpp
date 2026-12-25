#include <gp4/gp4.h>
#include <gp4/x87.h>

#define g_nCamStep GP4_GLOBAL(int32_t, 0x00934f04)
#define g_cCamLooksBackward GP4_GLOBAL(uint8_t, 0x00934f64)
#define g_fpuScratch GP4_GLOBAL(int32_t, 0x006e2474)
#define g_fpuScratchF GP4_GLOBAL(float, 0x006e2474)
#define g_nStreakBase GP4_GLOBAL(int32_t, 0x00a6c55c)
#define g_fScale GP4_GLOBAL(float, 0x00934ed4)
#define g_fSpeedStreak GP4_GLOBAL(float, 0x00934ed8)
#define g_fFallStreak GP4_GLOBAL(float, 0x00934edc)
#define g_nStreakDX GP4_GLOBAL(int32_t, 0x00934ecc)
#define g_nStreakDY GP4_GLOBAL(int32_t, 0x00934ed0)
#define g_nDepth GP4_GLOBAL(int32_t, 0x00934ec0)
#define g_nTmpX GP4_GLOBAL(int32_t, 0x00934eb8)
#define g_nTmpY GP4_GLOBAL(int32_t, 0x00934ebc)
#define g_nHalfWidth GP4_GLOBAL(int32_t, 0x008751ac)
#define g_nScreenWidth GP4_GLOBAL(int32_t, 0x0087524c)
#define g_nScreenHeight GP4_GLOBAL(int32_t, 0x00875250)

static int32_t MulShift(int32_t a, int32_t b, int shift) {
    return static_cast<int32_t>(static_cast<uint64_t>(static_cast<int64_t>(a) * b) >> shift);
}

static int32_t CosLookup(uint16_t angle) {
    if (static_cast<int16_t>(angle) < 0) {
        angle = static_cast<uint16_t>(0u - angle);
    }
    const uint32_t offset = static_cast<uint32_t>(angle >> 2) & 0xfffeu;
    return GP4_FIELD(int16_t, 0x007c5c5cu, offset);
}

// FUNCTION: GP4 0x005501ae
// One frame of rain drops: derives this frame's parameters, then moves, projects and emits
// every drop, respawning those that left the view. All registers are preserved.
void __cdecl RainDrops_UpdateProjectAndEmit(gp4::Regs* r) {
    using namespace gp4::x87;

    GP4_GLOBAL(int32_t, 0x00a6987c) = g_nCamStep;
    gp4::cdecl_<0x004adc30, int>();
    if ((GP4_FIELD(uint8_t, GP4_GLOBAL(uint32_t, 0x00679d20), 0x70) & 2) != 0) {
        return;
    }
    if (GP4_GLOBAL(uint8_t, 0x00852d99) == 0xff) {
        return;
    }
    g_cCamLooksBackward = 0;
    if (GP4_GLOBAL(uint8_t, 0x0066d7a4) != 0x80) {
        const uint16_t turn = static_cast<uint16_t>(
            GP4_FIELD(uint16_t, GP4_GLOBAL(uint32_t, 0x00679d30), 0x18) - GP4_GLOBAL(uint16_t, 0x00679b5c));
        if (turn > 0x4000 && turn < 0xc000) {
            g_cCamLooksBackward = 0xff;
        }
    }

    gp4::Regs c = {};
    gp4::call_regs(0x0040c4c3, c);
    GP4_GLOBAL(uint32_t, 0x00a69878) = c.eax;
    GP4_GLOBAL(uint32_t, 0x00a6987c) = c.edx;
    gp4::Regs m = {};
    m.eax = c.eax;
    m.edx = c.edx;
    m.ebx = r->ebx;
    gp4::call_regs(0x0040c536, m);
    const uint8_t rain = static_cast<uint8_t>(m.eax);
    GP4_GLOBAL(uint8_t, 0x00a6c120) = rain;
    if (rain != 3 && rain != 4 && rain != 5) {
        return;
    }

    const int32_t level = static_cast<int32_t>(m.eax & 0xf) - 3 + 1;
    g_nStreakBase = level + 9;
    GP4_GLOBAL(int32_t, 0x00934eac) = 0x30 * level + 0x30;
    g_nCamStep = MulShift(GP4_GLOBAL(int32_t, 0x006f2e90), GP4_GLOBAL(int32_t, 0x00679b6c), 16);

    gp4::Regs w = {};
    gp4::call_regs(0x0040c559, w);
    const int32_t windSpeed = static_cast<int32_t>(w.eax);
    const uint16_t windDir = static_cast<uint16_t>(w.edx);
    GP4_GLOBAL(int32_t, 0x00934ee0) =
        static_cast<int32_t>(static_cast<uint32_t>(CosLookup(static_cast<uint16_t>(0x4000 - windDir))) *
                             static_cast<uint32_t>(windSpeed)) >> 17;
    const uint16_t relative = static_cast<uint16_t>(windDir - GP4_GLOBAL(uint16_t, 0x00679b5c));
    int32_t screenDrift =
        static_cast<int32_t>(static_cast<uint32_t>(CosLookup(static_cast<uint16_t>(0x4000 - relative))) *
                             static_cast<uint32_t>(windSpeed)) >> 17;
    screenDrift >>= 6;
    screenDrift >>= (g_nCamStep >> 6) & 31;
    GP4_GLOBAL(int32_t, 0x00934ee8) = screenDrift;

    g_fpuScratch = 480;
    {
        const Ext scale = ext_i32(g_nScreenHeight) / ext_i32(g_fpuScratch);
        int32_t slow = g_nStreakBase - (g_nCamStep >> 5);
        if (slow < 0) {
            slow = 0;
        }
        g_fpuScratch = slow;
        const Ext slowExt = ext_i32(slow);
        g_fpuScratch = g_nStreakBase;
        const Ext baseExt = ext_i32(g_nStreakBase);
        g_fSpeedStreak = narrow_f32((baseExt - slowExt) * scale);
        g_fFallStreak = narrow_f32(slowExt * scale);
        g_fScale = narrow_f32(scale);
    }

    gp4::Regs q = {};
    gp4::call_regs(0x0054ffcf, q);
    if (GP4_GLOBAL(uint8_t, 0x006f3b7a) != 0) {
        gp4::Regs s = {};
        gp4::call_regs(0x00550178, s);
    }
    if (GP4_GLOBAL(uint8_t, 0x006f3b7b) != 0) {
        gp4::Regs s = {};
        gp4::call_regs(0x00550178, s);
    }

    uint32_t drop = 0x0093523cu;
    int32_t remaining = GP4_GLOBAL(int32_t, 0x00934eac);
    do {
        if ((GP4_FIELD(uint32_t, drop, 0) & 1u) == 0) {
            goto respawn;
        }
        {
            int32_t y = GP4_FIELD(int32_t, drop, 8);
            if (y == GP4_FIELD(int32_t, drop, 0x24)) {
                goto respawn;
            }
            y = static_cast<int32_t>(static_cast<uint32_t>(y) + GP4_FIELD(uint32_t, drop, 0x14));
            if (!(y > GP4_FIELD(int32_t, drop, 0x24))) {
                y = GP4_FIELD(int32_t, drop, 0x24);
            }
            GP4_FIELD(int32_t, drop, 8) = y;
            GP4_FIELD(uint32_t, drop, 4) += GP4_GLOBAL(uint32_t, 0x00934ee0);

            const int32_t dx = static_cast<int32_t>(GP4_FIELD(uint32_t, drop, 4) - GP4_GLOBAL(uint32_t, 0x007a8dd4));
            const int32_t dz = static_cast<int32_t>(GP4_FIELD(uint32_t, drop, 0xc) - GP4_GLOBAL(uint32_t, 0x007a8ddc));
            const uint32_t depthSin = MulShift(dx, GP4_GLOBAL(int32_t, 0x008755d8), 14);
            const uint32_t depthCos = MulShift(dz, GP4_GLOBAL(int32_t, 0x008755dc), 14);
            const int32_t depth = static_cast<int32_t>(depthCos + depthSin);
            if (depth == 0) {
                goto respawn;
            }
            if (g_cCamLooksBackward == 0) {
                if (depth < GP4_GLOBAL(int32_t, 0x00934ef4)) {
                    goto respawn;
                }
            } else {
                if (depth > GP4_GLOBAL(int32_t, 0x00934ef8)) {
                    goto respawn;
                }
            }
            g_nDepth = depth;

            const uint32_t sideSin = MulShift(dz, GP4_GLOBAL(int32_t, 0x008755d8), 14);
            const uint32_t sideCos = MulShift(dx, GP4_GLOBAL(int32_t, 0x008755dc), 14);
            const int32_t side = static_cast<int32_t>(sideCos - sideSin);
            int32_t magnitude = side;
            if (magnitude < 0) {
                magnitude = static_cast<int32_t>(0u - static_cast<uint32_t>(magnitude));
            }
            if (g_nCamStep >= 0x8c && magnitude >= g_nDepth) {
                goto respawn;
            }
            g_nTmpX = side;
            int32_t height = static_cast<int32_t>(GP4_FIELD(uint32_t, drop, 8) - GP4_GLOBAL(uint32_t, 0x007a8dd8));
            g_nTmpY = height;
            if (height < 0) {
                height = static_cast<int32_t>(0u - static_cast<uint32_t>(height));
            }
            if (g_nCamStep >= 0x8c && g_cCamLooksBackward == 0 && height >= g_nDepth) {
                goto respawn;
            }

            const int32_t divisor = g_nDepth;
            int32_t remainder;
            int32_t screenX = gp4::idiv64(
                static_cast<int64_t>(g_nTmpX) * GP4_GLOBAL(int32_t, 0x008751f0), divisor, &remainder);
            screenX += g_nHalfWidth;
            GP4_FIELD(int32_t, drop, 0x1c) = screenX;
            if (screenX < GP4_GLOBAL(int32_t, 0x00934f54)) {
                GP4_FIELD(int32_t, drop, 0x1c) = screenX + g_nScreenWidth;
            } else if (screenX > GP4_GLOBAL(int32_t, 0x00934f58)) {
                GP4_FIELD(int32_t, drop, 0x1c) = screenX - g_nScreenWidth;
            }
            const uint32_t horizon = MulShift(g_nDepth, GP4_GLOBAL(int32_t, 0x00875240), 14);
            const int32_t drop_height = static_cast<int32_t>(0u - (horizon + static_cast<uint32_t>(g_nTmpY)));
            int32_t screenY = gp4::idiv64(
                static_cast<int64_t>(drop_height) * GP4_GLOBAL(int32_t, 0x008751f4), divisor, &remainder);
            screenY += GP4_GLOBAL(int32_t, 0x008751b0);
            GP4_FIELD(int32_t, drop, 0x20) = screenY;
            if (GP4_FIELD(int32_t, drop, 8) == GP4_FIELD(int32_t, drop, 0x24)) {
                screenY = static_cast<int32_t>(GP4_FIELD(uint32_t, drop, 0x20) - static_cast<uint32_t>(g_nStreakDY));
                GP4_FIELD(int32_t, drop, 0x20) = screenY;
            }
            if (screenY >= GP4_GLOBAL(int32_t, 0x00934f60)) {
                goto respawn;
            }
            if (screenY < GP4_GLOBAL(int32_t, 0x00934f5c)) {
                goto respawn;
            }

            if (g_cCamLooksBackward == 0) {
                const int32_t margin =
                    static_cast<int32_t>((static_cast<uint32_t>(g_nScreenHeight) * 0x1400u) >> 14);
                const int32_t above = GP4_FIELD(int32_t, drop, 0x20) - margin;
                const int32_t range = g_nScreenHeight - margin;
                g_fpuScratch = above;
                const Ext aboveExt = ext_i32(above);
                g_fpuScratch = range;
                const Ext fall = aboveExt / ext_i32(range) * ext_f32(g_fScale) * ext_f32(g_fSpeedStreak);
                g_nStreakDY = fistp32(ext_f32(g_fFallStreak) + fall);
                g_fpuScratchF = narrow_f32(fall);

                const int32_t half = g_nHalfWidth;
                const int32_t offset = static_cast<int32_t>(
                    static_cast<uint32_t>(GP4_FIELD(int32_t, drop, 0x1c)) - static_cast<uint32_t>(half)) >> 1;
                g_fpuScratch = offset;
                const Ext offsetExt = ext_i32(offset);
                g_fpuScratch = half;
                const Ext across = offsetExt / ext_i32(half) * ext_f32(g_fScale);
                const Ext speed = ext_f32(g_fSpeedStreak);
                g_fpuScratch = 2;
                g_nStreakDX = fistp32(speed * ext_i32(2) * across + ext_i32(GP4_GLOBAL(int32_t, 0x00934ee8)));
                g_fpuScratchF = narrow_f32(across);
            } else {
                g_nStreakDY = fistp32(ext_f32(g_fFallStreak));
                const int32_t minimum = static_cast<int32_t>(static_cast<uint32_t>(g_nScreenWidth) >> 7);
                if (minimum > g_nStreakDY) {
                    g_nStreakDY = minimum;
                }
                const int32_t half = g_nHalfWidth;
                const int32_t offset = static_cast<int32_t>(
                    static_cast<uint32_t>(half) - static_cast<uint32_t>(GP4_FIELD(int32_t, drop, 0x1c)));
                g_fpuScratch = offset;
                const Ext offsetExt = ext_i32(offset);
                g_fpuScratch = half;
                const Ext across = offsetExt / ext_i32(half) * ext_f32(g_fScale);
                const Ext speed = ext_f32(g_fSpeedStreak);
                g_fpuScratch = 2;
                g_nStreakDX = fistp32(speed * ext_i32(2) * across + ext_i32(GP4_GLOBAL(int32_t, 0x00934ee8)));
                g_fpuScratchF = narrow_f32(across);

                int32_t limit = static_cast<int32_t>(static_cast<uint32_t>(g_nScreenWidth) >> 6);
                if (limit <= g_nStreakDX) {
                    g_nStreakDX = limit;
                } else {
                    limit = -limit;
                    if (limit >= g_nStreakDX) {
                        g_nStreakDX = limit;
                    }
                }
            }

            if (GP4_GLOBAL(uint8_t, 0x007ad869) != 0) {
                GP4_GLOBAL(uint32_t, 0x00a69878) = drop;
                gp4::cdecl_<0x004adc50, int>();
            }
            if (GP4_FIELD(int32_t, drop, 8) == GP4_FIELD(int32_t, drop, 0x24) &&
                GP4_GLOBAL(uint8_t, 0x007ad869) != 0 && GP4_GLOBAL(int8_t, 0x00a6c120) >= 4 &&
                g_nCamStep <= 0x50) {
                uint32_t splash = 0x00937a0cu;
                int32_t slots = 0x10;
                do {
                    if ((GP4_FIELD(uint32_t, splash, 0) & 1u) == 0) {
                        GP4_FIELD(uint32_t, splash, 0) |= 1u;
                        GP4_FIELD(uint32_t, splash, 0x1c) =
                            GP4_FIELD(uint32_t, drop, 0x1c) + static_cast<uint32_t>(g_nStreakDX);
                        GP4_FIELD(uint32_t, splash, 0x20) =
                            GP4_FIELD(uint32_t, drop, 0x20) + static_cast<uint32_t>(g_nStreakDY);
                        GP4_FIELD(uint32_t, splash, 0x28) = GP4_FIELD(uint32_t, drop, 0x28);
                        GP4_FIELD(uint32_t, splash, 0x2c) =
                            (GP4_FIELD(uint32_t, drop, 0x2c) & 0xffffffu) | 0x80000000u;
                        GP4_FIELD(uint32_t, splash, 0x30) = GP4_FIELD(uint32_t, drop, 0x30);
                        break;
                    }
                    splash += 0x34;
                } while (--slots != 0);
            }
        }
        goto next;
    respawn:
        GP4_FIELD(uint32_t, drop, 0) &= 0xfffffffeu;
        if (GP4_GLOBAL(int32_t, 0x00934eb4) != 0) {
            --GP4_GLOBAL(int32_t, 0x00934eb4);
        } else {
            gp4::Regs s = {};
            s.esi = drop;
            gp4::call_regs(0x00550798, s);
            GP4_FIELD(uint32_t, drop, 0) |= 1u;
        }
    next:
        drop += 0x34;
    } while (--remaining != 0);
}
GP4_IMPL(0x005501ae, RainDrops_UpdateProjectAndEmit,
         "regs(ebx:u32, ecx:u32, edx:u32) -> (ecx, edx); globals=fuzz:i32+layout=ring_008943a0+box_00550798+cnt_00550178+map_0040c43b+map_0062aca4+param_0054ffcf+vals_0054ffcf; gfields={0x00894410*30/0x160:u8{=0,0,0,0,1,2},0x00679d30:ptr[0x20]:{0x18:u16},0x00852d99:u8{=0,0,0,0xff},0x0066d7a4:u8{=0,1,0x80},0x006f3b7a:u8{=0,0,0,1},0x006f3b7b:u8{=0,0,0,1},0x007ad869:u8{=0,1,1},0x006f2e90:i32{=0x10000},0x00679b6c:i32[0..600],0x0062ac9c:ptr[0x1008]:u8{3,4,4,5,5,1},0x0062aca0:u32[0..4095],0x0062250c:u32[0..100000],0x00622514:u16,0x007a8dd4:i32[-200..200],0x007a8dd8:i32[-200..200],0x007a8ddc:i32[-200..200],0x008755d8:i32{=0,0x4000,0x2d41,0xffffc000},0x008755dc:i32{=0,0x4000,0x2d41,0xffffc000},0x008751ac:i32{=320,512},0x008751b0:i32{=240,384},0x008751f0:i32[100..600],0x008751f4:i32[100..600],0x00875240:i32[-2000..2000],0x0087524c:i32{=640,1024},0x00875250:i32{=480,768},0x00934eb4:i32{=0,0,0,1},0x00934ec0:i32[-30000..30000],0x00934ef4:i32[-100..100],0x00934ef8:i32[-100..400],0x00934f54:i32[-100..100],0x00934f58:i32[500..1100],0x00934f5c:i32[-600..100],0x00934f60:i32[300..1500],0x0093523c*192/0x34:u32{=0,1,1,1,1,1},0x00935240*192/0x34:i32[-500..500],0x00935244*192/0x34:i32[-50..50],0x00935248*192/0x34:i32[-500..500],0x00935250*192/0x34:i32{=-60,-10,0},0x00935260*192/0x34:i32{=-50,0,30},0x00937a0c*16/0x34:u32{=0,1},0x00934f80*10/0x20:i32[-2000..2000],0x00934f84*10/0x20:i32[-2000..2000],0x00934f88*10/0x20:i32[-2000..2000],0x00934f8c*10/0x20:i32[-2000..2000],0x00934f90*10/0x20:i32[-2000..2000],0x00934f94*10/0x20:i32[-2000..2000],0x009350c0*10/0x20:i32[-2000..2000],0x009350c4*10/0x20:i32[-2000..2000],0x009350c8*10/0x20:i32[-2000..2000],0x009350cc*10/0x20:i32[-2000..2000],0x009350d0*10/0x20:i32[-2000..2000],0x009350d4*10/0x20:i32[-2000..2000]}")
