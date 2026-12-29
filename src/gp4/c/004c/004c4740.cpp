#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

using gp4::x87::Ext;

#define g_dwView_SecondViewActive GP4_GLOBAL(uint32_t, 0x00a53ad0)
#define DAT_00a532bc GP4_GLOBAL(uint32_t, 0x00a532bc)
#define DAT_00a532c0 GP4_GLOBAL(uint32_t, 0x00a532c0)
#define DAT_00a678ac GP4_GLOBAL(float, 0x00a678ac)
#define g_dwBridgeVar_878 GP4_GLOBAL(int32_t, 0x00a69878)
#define g_dwBridgeVar_87C GP4_GLOBAL(int32_t, 0x00a6987c)
#define g_dwBridgeVar_880 GP4_GLOBAL(int32_t, 0x00a69880)
#define metricUnits GP4_GLOBAL(uint16_t, 0x007ad8ac)
#define quickLapsMode GP4_GLOBAL(uint8_t, 0x007c2e75)
#define sessionType GP4_GLOBAL(uint8_t, 0x007c2ea9)
#define DAT_00ae6620 GP4_GLOBAL(uint32_t, 0x00ae6620)
#define DAT_00ae6624 GP4_GLOBAL(uint32_t, 0x00ae6624)

#define DAT_005f0424 GP4_GLOBAL(float, 0x005f0424)
#define DAT_005f04d8 GP4_GLOBAL(float, 0x005f04d8)
#define DAT_005f04e4 GP4_GLOBAL(float, 0x005f04e4)
#define DAT_005f07b4 GP4_GLOBAL(float, 0x005f07b4)
#define DAT_005f08e4 GP4_GLOBAL(float, 0x005f08e4)
#define DAT_005f09b8 GP4_GLOBAL(float, 0x005f09b8)
#define DAT_005f0a10 GP4_GLOBAL(float, 0x005f0a10)
#define DAT_005f0ac0 GP4_GLOBAL(float, 0x005f0ac0)
#define DAT_005f0ad0 GP4_GLOBAL(float, 0x005f0ad0)
#define DAT_005f0bc8 GP4_GLOBAL(float, 0x005f0bc8)
#define DAT_005f0bcc GP4_GLOBAL(float, 0x005f0bcc)
#define DAT_005f0bf8 GP4_GLOBAL(float, 0x005f0bf8)
#define DAT_005f0c60 GP4_GLOBAL(double, 0x005f0c60)
#define DAT_005f0c68 GP4_GLOBAL(double, 0x005f0c68)
#define DAT_005f0c70 GP4_GLOBAL(float, 0x005f0c70)
#define DAT_005f0c74 GP4_GLOBAL(float, 0x005f0c74)
#define DAT_005f0c78 GP4_GLOBAL(float, 0x005f0c78)
#define DAT_005f0c7c GP4_GLOBAL(float, 0x005f0c7c)
#define DAT_005f0c80 GP4_GLOBAL(float, 0x005f0c80)
#define DAT_005f0c84 GP4_GLOBAL(float, 0x005f0c84)
#define DAT_005f0c88 GP4_GLOBAL(float, 0x005f0c88)

static __forceinline Ext f(float v) { return gp4::x87::ext_f32(v); }
static __forceinline Ext ud(uint32_t v) { return gp4::x87::ext_i64(static_cast<int64_t>(v)); }
static __forceinline uint32_t fb(float v) { return *reinterpret_cast<uint32_t*>(&v); }

static __forceinline void CallNoRegs(uint32_t addr) {
    gp4::Regs r = {};
    gp4::call_regs(addr, r);
}

// CRT __ftol (truncating) on an x87 value.
static __forceinline int32_t ftol(Ext v) {
    gp4::Regs c = {};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, v);
    gp4::call_regs(0x005daabc, c);
    return static_cast<int32_t>(c.eax);
}

// CGP4TVOverlay_AddSpriteQuad: thiscall with five stack args, result in st0.
static __forceinline Ext Sprite5(uint8_t* self, uint32_t a1, uint32_t a2, uint32_t a3,
                                 uint32_t a4, uint32_t a5) {
    return gp4::x87::ext(gp4::thiscall_<0x004bf160, double>(self, a1, a2, a3, a4, a5));
}

// FUNCTION: GP4 0x004c4740
int __fastcall CGP4TVOverlay_RenderDrivingHud(uint8_t* self, void* /*edx*/, int32_t mode) {
    if (g_dwView_SecondViewActive != 0) return static_cast<int>(g_dwView_SecondViewActive);

    GP4_FIELD(float, self, 0x68) =
        gp4::x87::narrow_f32(ud(DAT_00a532c0) / gp4::x87::ext_i32(static_cast<int32_t>(DAT_00a532bc)));
    DAT_00a678ac = 1.0f;
    CallNoRegs(0x00516577);                       // HudBridge_GetViewCarRpm
    const uint32_t rpm = static_cast<uint32_t>(g_dwBridgeVar_87C);  // saved to [esp+0x10]
    gp4::thiscall_<0x004beb50, int>(self, 1);     // CGP4TVOverlay_SetupRenderStates

    IDirect3DVertexBuffer8* vb = *reinterpret_cast<IDirect3DVertexBuffer8**>(self + 0x3c);
    GP4_FIELD(uint32_t, self, 0xe48) = 0;
    vb->Lock(0, 0, reinterpret_cast<uint8_t**>(self + 0x64), 0x2000);

    const float x1 = gp4::x87::narrow_f32(ud(DAT_00a532bc) * f(DAT_005f0c88));
    const float y1 = gp4::x87::narrow_f32(ud(DAT_00a532c0) * f(DAT_005f04d8));

    CallNoRegs(0x0051658a);                       // HudBridge_GetViewCarFeBit4State
    GP4_FIELD(uint8_t, self, 0x1b14) = 0;
    if (g_dwBridgeVar_87C == 1) GP4_FIELD(uint8_t, self, 0x1b14) = 1;
    GP4_FIELD(uint8_t, self, 0x1b15) = 0;
    if (g_dwBridgeVar_87C == 2) GP4_FIELD(uint8_t, self, 0x1b15) = 1;
    GP4_FIELD(uint8_t, self, 0x1b19) = 0;
    GP4_FIELD(uint8_t, self, 0x1b16) = 0;
    GP4_FIELD(uint8_t, self, 0x1b17) = 0;
    CallNoRegs(0x005165cd);                       // HudBridge_GetViewCarPitMsgCode5And4Flags
    if (g_dwBridgeVar_87C == 1) GP4_FIELD(uint8_t, self, 0x1b16) = 1;
    if (g_dwBridgeVar_880 == 1) GP4_FIELD(uint8_t, self, 0x1b17) = 1;
    GP4_FIELD(uint8_t, self, 0x1b18) = 0;
    CallNoRegs(0x0051661c);                       // HudBridge_IsViewCarRetiredFailureBelow9
    if (g_dwBridgeVar_87C == 1) GP4_FIELD(uint8_t, self, 0x1b18) = 1;

    vb->Unlock();

    int32_t count = GP4_FIELD(int32_t, self, 0xe48);
    if (count > 0) {
        uint8_t* cache = *reinterpret_cast<uint8_t**>(self);
        gp4::Regs r = {};
        r.ecx = reinterpret_cast<uint32_t>(cache);
        gp4::call_regs(0x0044d440, r);            // D3DStateCache_Flush
        IDirect3DDevice8* dev = *reinterpret_cast<IDirect3DDevice8**>(cache + 8);
        dev->DrawPrimitive(4, 0, static_cast<uint32_t>(count));
    }

    float x2 = gp4::x87::narrow_f32(ud(DAT_00a532bc) * f(DAT_005f04d8));
    float y2 = gp4::x87::narrow_f32(ud(DAT_00a532c0) * f(DAT_005f0a10));
    gp4::thiscall_<0x004c4340, int>(self, x2, y2);  // FUN_004c4340

    GP4_FIELD(uint32_t, self, 0xe48) = 0;
    vb->Lock(0, 0, reinterpret_cast<uint8_t**>(self + 0x64), 0x2000);

    // The fan's 3rd arg is the rpm dword the original saved to [esp+0x10] at 0x4c479d
    // and re-reads at 0x4c4907.
    gp4::thiscall_<0x004c2d50, int>(self, x2, y2, rpm);  // CGP4TVOverlay_AddRevDialFan

    CallNoRegs(0x00516652);                       // HudBridge_GetViewCarGearPlus1
    uint32_t gear = static_cast<uint32_t>(g_dwBridgeVar_87C);
    const Ext f68 = f(GP4_FIELD(float, self, 0x68));
    float xs = gp4::x87::narrow_f32(f(x2) - ud(DAT_00a532bc) * f68 * f(DAT_005f0c84));
    float ys = gp4::x87::narrow_f32(f(y2) - ud(DAT_00a532c0) * f(DAT_005f0c80));
    if (gear > 1) gear++;
    Sprite5(self, 5, fb(xs), fb(ys),
            reinterpret_cast<uint32_t>(self + 0x14f0 + gear * 0x20), 1);

    CallNoRegs(0x00516553);                       // HudBridge_IsViewCarOutLapFlagClear
    if (g_dwBridgeVar_87C == 1 && (sessionType == 0x80 || sessionType == 0x44)) {
        CallNoRegs(0x00516502);                   // HudBridge_CalcViewCarRunningLapTimeBCD
        if (g_dwBridgeVar_87C != 0) {
            CallNoRegs(0x005161dc);               // HudBridge_GetViewCarPosition
            uint32_t pos = static_cast<uint32_t>(g_dwBridgeVar_87C);
            const float x3 = gp4::x87::narrow_f32(ud(DAT_00a532bc) * f(DAT_005f07b4));
            const float y3 = gp4::x87::narrow_f32(ud(DAT_00a532c0) * f(DAT_005f0bcc));
            Ext ret = Sprite5(self, 9, fb(x3), fb(y3),
                              reinterpret_cast<uint32_t>(self + 0x19f0), 1);
            float x4 = gp4::x87::narrow_f32(ud(DAT_00a532bc) * f(DAT_005f04e4) + ret);
            if (pos > 9) {
                uint32_t d10 = pos / 10;
                if (d10 > 10) d10 = 0;
                ret = Sprite5(self, 9, fb(x4), fb(y3),
                              reinterpret_cast<uint32_t>(self + 0x1630 + d10 * 0x20), 1);
                x4 = gp4::x87::narrow_f32(ret);
            }
            uint32_t m10 = pos % 10;
            if (m10 > 10) m10 = 0;
            Sprite5(self, 9, fb(x4), fb(y3),
                    reinterpret_cast<uint32_t>(self + 0x1630 + m10 * 0x20), 1);
        }
    }

    const Ext wa = ud(DAT_00a532bc) * f68;
    const float x = gp4::x87::narrow_f32(f(DAT_005f0c7c) * wa + f(x2));
    const Ext hh = ud(DAT_00a532c0);
    const float y = gp4::x87::narrow_f32(f(DAT_005f0c78) * hh + f(y2));
    const float xa = gp4::x87::narrow_f32(wa * f(DAT_005f0c74) + f(x2));
    const float ya = gp4::x87::narrow_f32(hh * f(DAT_005f0c70) + f(y2));

    CallNoRegs(0x00516667);                       // ViewCar_StoreSpeedInScratch
    const uint32_t speed = static_cast<uint32_t>(g_dwBridgeVar_87C);
    if (metricUnits != 0) {
        const int32_t spd = ftol(ud(speed) * f(DAT_005f09b8));
        gp4::thiscall_<0x004c3850, int>(self, x, y, spd);   // CGP4TVOverlay_Add3DigitNumber
        Sprite5(self, 7, fb(xa), fb(ya), reinterpret_cast<uint32_t>(self + 0x1790), 1);
    } else {
        gp4::thiscall_<0x004c3850, int>(self, x, y, static_cast<int32_t>(speed));
        Sprite5(self, 6, fb(xa), fb(ya), reinterpret_cast<uint32_t>(self + 0x1770), 1);
    }

    const float xd = gp4::x87::narrow_f32(ud(DAT_00a532bc) * f(DAT_005f0ad0));
    const float yd = gp4::x87::narrow_f32(ud(DAT_00a532c0) * f(DAT_005f0bf8));
    CallNoRegs(0x0051637d);                       // HudBridge_GetViewCarDamageWarnWord
    gp4::thiscall_<0x004c4020, int>(self, xd, yd, g_dwBridgeVar_87C);  // AddDamageSchematic

    if (mode == 15) {
        CallNoRegs(0x0051634b);                   // HudBridge_GetViewCarStateTimer_RaceOnly
        int32_t cnt = g_dwBridgeVar_87C;
        float dx = gp4::x87::narrow_f32(ud(DAT_00a532bc) * f(DAT_005f0bc8));
        const float dy = gp4::x87::narrow_f32(ud(DAT_00a532c0) * f(DAT_005f0424));
        if (cnt > 0) cnt /= 10;
        int32_t it = 0;
        for (;;) {
            int32_t dig = 0;
            if (cnt != 0) {
                dig = cnt % 10;
                cnt /= 10;
            } else if (it > 2) {
                break;
            }
            int32_t idx = dig;
            if (idx > 10) idx = 0;
            dx = gp4::x87::narrow_f32(
                Sprite5(self, 9, fb(dx), fb(dy),
                        reinterpret_cast<uint32_t>(self + 0x1630 + idx * 0x20), 0));
            it++;
            if (it == 2) {
                dx = gp4::x87::narrow_f32(
                    Sprite5(self, 9, fb(dx), fb(dy),
                            reinterpret_cast<uint32_t>(self + 0x18f0), 0));
            }
        }
    }

    CallNoRegs(0x005165a7);                       // HudBridge_IsViewCarInPitLane
    if (g_dwBridgeVar_87C != 1) {
        CallNoRegs(0x00516553);                   // HudBridge_IsViewCarOutLapFlagClear
        if (g_dwBridgeVar_87C == 1) {
            CallNoRegs(0x00516399);               // HudTiming_PrepareLapOrSplitDisplay
            const int32_t sel = g_dwBridgeVar_87C;
            if (sel == 1 || sel == 2) {
                const float sx = gp4::x87::narrow_f32(ud(DAT_00a532bc) * f(DAT_005f0424));
                const float sy = gp4::x87::narrow_f32(ud(DAT_00a532c0) * f(DAT_005f0bcc));
                gp4::thiscall_<0x004bf8b0, int>(self, g_dwBridgeVar_878, 0, 0);
                gp4::thiscall_<0x004c01f0, int>(self, sx, sy, self + 0x1ad0);
            } else if (sel == 3) {
                const float sx = gp4::x87::narrow_f32(ud(DAT_00a532bc) * f(DAT_005f0424));
                const float sy = gp4::x87::narrow_f32(ud(DAT_00a532c0) * f(DAT_005f0bcc));
                const int32_t best = g_dwBridgeVar_880;
                gp4::thiscall_<0x004bf8b0, int>(self, g_dwBridgeVar_878, 0, 0);
                char buf[80];
                const int32_t ab = best < 0 ? -best : best;
                if (ab >= 0x270f) {
                    gp4::cdecl_<0x005db088, int>(buf, reinterpret_cast<const char*>(0x0063e910),
                                                 self + 0x1ad0);
                    gp4::thiscall_<0x004c01f0, int>(self, sx, sy, buf);
                } else {
                    gp4::thiscall_<0x004bf8b0, int>(self, best, 1, 1);
                    gp4::cdecl_<0x005db088, int>(buf, reinterpret_cast<const char*>(0x0065ef94),
                                                 self + 0x1ad0, self + 0x1af0);
                    gp4::thiscall_<0x004c01f0, int>(self, sx, sy, buf);
                }
            } else {
                gp4::thiscall_<0x004c0100, int>(self);    // CGP4TVOverlay_AddRunningLapClock
            }
        }
    }

    CallNoRegs(0x00516725);                       // HudBridge_GetViewCarLapsCompleted
    int32_t laps = g_dwBridgeVar_87C;
    if (sessionType == 0x44) laps++;
    if (quickLapsMode == 0) {
        const float lx = gp4::x87::narrow_f32(ud(DAT_00a532bc) * gp4::x87::ext(DAT_005f0c60));
        const float ly = gp4::x87::narrow_f32(ud(DAT_00a532c0) * gp4::x87::ext(DAT_005f0c68));
        gp4::Regs lr = {};
        lr.ecx = reinterpret_cast<uint32_t>(self);
        const uint32_t largs[3] = {fb(lx), fb(ly), static_cast<uint32_t>(laps)};
        gp4::call_regs_stdcall(0x004c3750, lr, largs);  // CGP4TVOverlay_AddLapCounter
    }

    CallNoRegs(0x00516490);                       // HudBridge_IsLaunchCtrlAidSelected
    if (g_dwBridgeVar_87C == 1) {
        const float lx2 = gp4::x87::narrow_f32(ud(DAT_00a532bc) * f(DAT_005f04d8));
        Sprite5(self, 0xb, fb(lx2), fb(y1), reinterpret_cast<uint32_t>(self + 0x19d0), 0);
    }
    const float wx = gp4::x87::narrow_f32(ud(DAT_00a532bc) * f(DAT_005f0ac0) + f(x1));
    gp4::thiscall_<0x004c41c0, int>(self, wx, y1);  // CGP4TVOverlay_AddWarningIconColumn

    vb->Unlock();
    uint8_t* cache = *reinterpret_cast<uint8_t**>(self);
    const uint32_t count2 = GP4_FIELD(uint32_t, self, 0xe48);
    gp4::Regs fr = {};
    fr.ecx = reinterpret_cast<uint32_t>(cache);
    gp4::call_regs(0x0044d440, fr);               // D3DStateCache_Flush
    IDirect3DDevice8* dev = *reinterpret_cast<IDirect3DDevice8**>(cache + 8);
    dev->DrawPrimitive(4, 0, count2);

    gp4::Regs dq = {};
    dq.ecx = *reinterpret_cast<uint32_t*>(self);
    const uint32_t dqargs[2] = {0x89, GP4_FIELD(uint32_t, self, 0xe34)};
    gp4::call_regs_stdcall(0x0044d290, dq, dqargs);   // DeviceQueueRenderState

    gp4::Regs ts = {};
    ts.eax = dq.eax;
    ts.edx = dq.edx;
    ts.ecx = *reinterpret_cast<uint32_t*>(self);
    const uint32_t tsargs[3] = {0, 0x11, GP4_FIELD(uint32_t, self, 0xe38)};
    gp4::call_regs_stdcall(0x0044d310, ts, tsargs);   // D3DEngine_SetTextureStageState

    gp4::Regs ts2 = {};
    ts2.eax = ts.eax;
    ts2.edx = ts.edx;
    ts2.ecx = *reinterpret_cast<uint32_t*>(self);
    const uint32_t ts2args[3] = {0, 0x10, GP4_FIELD(uint32_t, self, 0xe3c)};
    gp4::call_regs_stdcall(0x0044d310, ts2, ts2args);

    GP4_FIELD(uint32_t, self, 0xe48) = 0;
    gp4::Regs rr = {};
    rr.eax = ts2.eax;
    rr.edx = ts2.edx;
    rr.ecx = *reinterpret_cast<uint32_t*>(self);
    gp4::call_regs(0x0044cc80, rr);               // RenderStateQueue_Reset

    const uint32_t num = DAT_00ae6620;
    const uint32_t den = DAT_00ae6624;
    uint32_t arg = 0;
    if (num / den >= 2) {
        arg = fb(gp4::x87::narrow_f32(ud(num) * f(DAT_005f08e4) /
                                      gp4::x87::ext_i32(static_cast<int32_t>(den))));
    }
    void* font = reinterpret_cast<void*>(GP4_FIELD(uint32_t, self, 4));
    gp4::Regs f98 = {};
    f98.ecx = reinterpret_cast<uint32_t>(font);
    const uint32_t f98args[3] = {2, 0x3fb33333, arg};
    gp4::call_regs_stdcall(0x00477980, f98, f98args);  // FUN_00477980
    gp4::thiscall_<0x004779a0, int>(font, 2, 1);       // CGP4FontMgr_SetFontCentered
    gp4::thiscall_<0x004778a0, int>(font, 2, 0xffff00);// CGP4FontMgr_SetFontColor
    return gp4::thiscall_<0x00477a40, int>(font, 2, 1);// FUN_00477a40
}
GP4_IMPL(0x004c4740, CGP4TVOverlay_RenderDrivingHud,
         "thiscall(ptr[0x1b20]:{0:ptr[0x2000]:{8:ptr[16]:com=IDirect3DDevice8, 0x34*8/4:i32{=0,1,2}, 0x54*236/4:u32{=0,1}, 0x434*8/1:u8{0xff,0xff,0,1,2}, 0x574*8/1:u8{0xff,0xff,0,1,2}, 0x674*256/8:u32{=0,1}, 0xe74:u8, 0xe78*256/4:u32{=0,1,2}, 0x1278*256/1:i8[-2..2], 0x1378*256/4:u32{=0xffffffff,0,1,2}, 0x1778*256/8:u32{=0,1}, 0x177c*256/8:u8[0..7], 0x177d*256/8:u8[0..31], 0x1f78:u8{=0,1,2}, 0x1f7c*4/4:nptr[0x50]:bytes, 0x1f9c*4/1:u8{=0,1,0x80}, 0x1fa8:nptr[0x50]:bytes, 0x1fb0*7/4:u32{=0}}, "
         "4:ptr[0x40]:layout=objs_004779a0, 0x24*3/4:u32{=0,1,2}, 0x3c:ptr[16]:com=IDirect3DVertexBuffer8, 0x64:ptr[0x4000]:bytes, 0xe34:u32{=0,1,2}, 0xe38:u32{=0,1,2,3}, 0xe3c:u32{=0,1,2,3}, 0xe40:u32, 0xe44:u32, 0xe48:i32{=0,1,4}, 0xe4c:u8{=0,1}, 0x14f0*376/4:f32{=0.0,1.0,0.5,0.25,0.1}}, i32{=15,16}) -> i32; "
         "globals=layout=carbg_0066fef0+state_0044334d+clock_0066d814+lap_00516399; "
         "gfields={0x00a53ad0:u32{=0,0,0,0,0,0,0,1}, 0x0066d8ec:u32{=1,22}, 0x00a532bc:u32{=640,1024}, 0x00a532c0:u32{=480,768}, 0x007ad8ac:u16{=0,1}, 0x007c2e75:u8{=0,1}, 0x007c2ea9:u8{=0x44,0x80,0x52,0}, 0x00ae6620:u32[1..0x800], 0x00ae6624:u32[1..0x100], "
         "0x0066ff62*22/0x41c:i8[-1..7], 0x0066ff72*22/0x41c:u8{0,8,0x18,0x28,0x38,0x20,0x2c}, 0x0066ff75*22/0x41c:u8{=3,4,5,6}, 0x007ad892:u16{=0,0x40,0xffff}, 0x007ad88e:u8{=0,1}, 0x0088ff40:u32{=0,1}, 0x0088ff46:u8{=0,0,0,1}, 0x009fa994:u32{=0,1}, 0x009fa9e0:u32{=0,1}, 0x0066ff6c*22/0x41c:u8[1..6], 0x0066ff6a*22/0x41c:u8{=0,1,0x80}, 0x0066ffee*22/0x41c:u8{=0,4}, 0x00675958*22/1:u8[0..22], 0x007c2e96:u32{=0,1,3}, 0x0066ec49*23/1:u8[0..99], 0x00a532b4:u32{=0,16}, 0x00a532b8:u32{=0,8}}")
