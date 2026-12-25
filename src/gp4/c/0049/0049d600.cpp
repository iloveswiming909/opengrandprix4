#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct DropVec3 { float x, y, z; };
struct DropMatrix { float m[16]; };
struct DropCount64 { uint32_t lo, hi; };
#pragma pack(pop)

#define g_bView_ModeForRenderer GP4_GLOBAL(uint8_t, 0x00a6e21c)
#define currentView GP4_GLOBAL(int32_t, 0x00645950)
#define cockpitPointer GP4_GLOBAL(void*, 0x00a4fcc8)
#define g_pWeatherManager GP4_GLOBAL(uint8_t*, 0x00a53348)
#define DAT_00aa0820 GP4_GLOBAL(DropVec3*, 0x00aa0820)
#define DAT_00a53350 GP4_GLOBAL(DropCount64, 0x00a53350)
#define DAT_005f0a94 GP4_GLOBAL(float, 0x005f0a94)
#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)
#define DAT_005f0948 GP4_GLOBAL(float, 0x005f0948)
#define DAT_005f0628 GP4_GLOBAL(float, 0x005f0628)
#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)
#define DAT_005f09e8 GP4_GLOBAL(float, 0x005f09e8)
#define DAT_00a53a70 GP4_GLOBAL(float, 0x00a53a70)
#define DAT_00a53294 GP4_GLOBAL(float, 0x00a53294)
#define DAT_00a53298 GP4_GLOBAL(float, 0x00a53298)
#define DAT_00a5329c GP4_GLOBAL(float, 0x00a5329c)
#define DAT_00a53288 GP4_GLOBAL(uint32_t, 0x00a53288)

using gp4::x87::Ext;

// FUNCTION: GP4 0x0049d600
void __cdecl Droplets_UpdateForView(int view)
{
    int slot = currentView - 1;
    uint8_t mode = g_bView_ModeForRenderer;
    if (mode != 0 && mode != 0x80) {
        GP4_ARRAY(uint32_t, 0x006458e8)[currentView] = 0xffffffff;
        return;
    }

    uint8_t inside = 0;
    if (gp4::thiscall_<0x0046fda0, int>(cockpitPointer, view) != 0)
        inside = 1;

    DropCount64 period = DAT_00a53350;
    uint8_t* weather = g_pWeatherManager;
    float side = *(float*)(weather + 0xd0);
    Ext wet = gp4::x87::ext_f32(*(float*)(weather + 0x2c));
    DropVec3 car = DAT_00aa0820[GP4_ARRAY(int32_t, 0x00a5110c)[slot]];
    Ext p = (gp4::x87::ext_f32(GP4_ARRAY(float, 0x00a4fc78)[view * 16]) - gp4::x87::ext_f32(car.x))
          * (gp4::x87::ext_f32(GP4_ARRAY(float, 0x00a4fc80)[view * 16]) - gp4::x87::ext_f32(car.z))
          * gp4::x87::ext_f32(DAT_005f0a94);
    if ((gp4::x87::fcom(gp4::x87::ext_f32(DAT_005f0428), p) & 0x500) == 0x100)
        p = gp4::x87::ext_f32(DAT_005f0428);
    float amount = gp4::x87::narrow_f32(p * wet);

    uint8_t clearNow = 0;
    uint8_t spawn = 1;
    int32_t vertexCount = (int32_t)gp4::cdecl_<0x004adc40, uint32_t>();
    gp4::Regs regs{};
    regs.st_in = 1;
    gp4::x87::set_in_st(regs, 0, gp4::x87::ext_i32(vertexCount));
    gp4::call_regs(0x005daabc, regs);
    int32_t count = (int32_t)regs.eax;
    if (count == 0) {
        if (GP4_ARRAY(int32_t, 0x00a5631c)[slot] != 0)
            clearNow = 1;
        spawn = 0;
    } else {
        Ext n = gp4::x87::ext_i32(count);
        if ((gp4::x87::fcom(n, gp4::x87::ext_f32(DAT_005f0948)) & 0x500) == 0x100)
            amount = gp4::x87::narrow_f32(n * gp4::x87::ext_f32(DAT_005f0628) * gp4::x87::ext_f32(amount));
    }

    Ext amountSq = gp4::x87::ext_f32(amount) * gp4::x87::ext_f32(amount);
    Ext sideSq = gp4::x87::ext_f32(side) * gp4::x87::ext_f32(side);
    GP4_ARRAY(int32_t, 0x00a5631c)[slot] = count;
    side = gp4::x87::narrow_f32(sideSq);
    Ext sum = amountSq + gp4::x87::ext_f32(DAT_00a53a70);
    if ((gp4::x87::fcom(gp4::x87::ext_f32(DAT_005f0428), sum) & 0x500) == 0x100)
        amount = 1.0f;
    else
        amount = gp4::x87::narrow_f32(sum);
    Ext sideSum = gp4::x87::ext_f32(DAT_00a53a70) + gp4::x87::ext_f32(side);
    if ((gp4::x87::fcom(gp4::x87::ext_f32(DAT_005f0428), sideSum) & 0x500) == 0x100)
        side = 1.0f;
    else
        side = gp4::x87::narrow_f32(sideSum);

    DropVec3 delta;
    DropVec3 forward;
    uint32_t extra;
    if (gp4::thiscall_<0x0046fda0, int>(cockpitPointer, view) != 0) {
        DropVec3 axis;
        extra = 0;
        delta.x = gp4::x87::narrow_f32(gp4::x87::ext_f32(GP4_ARRAY(float, 0x00a4fc78)[view * 16])
                                       - gp4::x87::ext_f32(GP4_ARRAY(float, 0x00a512f0)[view * 16]));
        delta.y = gp4::x87::narrow_f32(gp4::x87::ext_f32(GP4_ARRAY(float, 0x00a4fc7c)[view * 16])
                                       - gp4::x87::ext_f32(GP4_ARRAY(float, 0x00a512f4)[view * 16]));
        delta.z = gp4::x87::narrow_f32(gp4::x87::ext_f32(GP4_ARRAY(float, 0x00a4fc80)[view * 16])
                                       - gp4::x87::ext_f32(GP4_ARRAY(float, 0x00a512f8)[view * 16]));
        axis.x = 0.0f;
        axis.y = 0.0f;
        axis.z = 1.0f;
        DropMatrix viewMatrix = GP4_ARRAY(DropMatrix, 0x00a4fc48)[view];
        viewMatrix.m[14] = 0.0f;
        viewMatrix.m[13] = 0.0f;
        viewMatrix.m[12] = 0.0f;
        gp4::stdcall_<0x0055bdef, int>(&axis, &axis, &viewMatrix);
        DropMatrix worldMatrix = GP4_GLOBAL(DropMatrix, 0x00a51f58);
        worldMatrix.m[14] = 0.0f;
        worldMatrix.m[13] = 0.0f;
        worldMatrix.m[12] = 0.0f;
        gp4::stdcall_<0x0055bdef, int>(&axis, &axis, &worldMatrix);
        forward = axis;
        DropVec3 unit;
        gp4::stdcall_<0x0055bad9, int>(&unit, &delta);
        Ext dot = gp4::x87::ext_f32(unit.z) * gp4::x87::ext_f32(DAT_00a5329c)
                + gp4::x87::ext_f32(unit.y) * gp4::x87::ext_f32(DAT_00a53298)
                + gp4::x87::ext_f32(unit.x) * gp4::x87::ext_f32(DAT_00a53294);
        if ((gp4::x87::fcom(gp4::x87::fchs(dot), gp4::x87::ext_f32(DAT_005f0420)) & 0x4100) == 0) {
            delta.x = gp4::x87::narrow_f32(gp4::x87::ext_f32(delta.x) * gp4::x87::ext_f32(DAT_005f0420));
            delta.y = gp4::x87::narrow_f32(gp4::x87::ext_f32(delta.y) * gp4::x87::ext_f32(DAT_005f0420));
            delta.z = gp4::x87::narrow_f32(gp4::x87::ext_f32(delta.z) * gp4::x87::ext_f32(DAT_005f0420));
        } else {
            Ext x = gp4::x87::ext_f32(delta.x) * gp4::x87::ext_f32(DAT_005f09e8);
            Ext y = gp4::x87::ext_f32(delta.y) * gp4::x87::ext_f32(DAT_005f09e8);
            float z = gp4::x87::narrow_f32(gp4::x87::ext_f32(delta.z) * gp4::x87::ext_f32(DAT_005f09e8));
            float rate = gp4::x87::narrow_f32(gp4::x87::ext_f32(DAT_005f0428)
                                              / gp4::x87::ext_i64(*(int64_t*)&period));
            delta.x = gp4::x87::narrow_f32(x * gp4::x87::ext_f32(rate));
            delta.y = gp4::x87::narrow_f32(y * gp4::x87::ext_f32(rate));
            delta.z = gp4::x87::narrow_f32(gp4::x87::ext_f32(z) * gp4::x87::ext_f32(rate));
        }
        GP4_ARRAY(uint32_t, 0x006458e8)[currentView] = view;
    } else {
        extra = DAT_00a53288;
        delta.x = delta.y = delta.z = 0.0f;
        forward.x = forward.y = forward.z = 0.0f;
        GP4_ARRAY(uint32_t, 0x006458e8)[currentView] = GP4_ARRAY(uint32_t, 0x006458e0)[currentView] + 2;
    }

    if (!inside) {
        uint32_t target = GP4_ARRAY(uint32_t, 0x006458e8)[currentView];
        if (target != GP4_ARRAY(uint32_t, 0x00645ac0)[currentView] && target < 4) {
            if (gp4::cdecl_<0x005db0e7, int>() & 3)
                gp4::thiscall_<0x0049fe10, void>(
                    GP4_ARRAY(void*, 0x00a53a84)[GP4_ARRAY(uint32_t, 0x006458e8)[currentView]]);
        }
    }

    uint32_t active = GP4_ARRAY(uint32_t, 0x006458e8)[currentView];
    GP4_ARRAY(uint32_t, 0x00645ac0)[currentView] = active;
    if (active >= 4)
        return;
    if (clearNow) {
        gp4::thiscall_<0x0049fe10, void>(GP4_ARRAY(void*, 0x00a53a84)[active]);
        return;
    }
    if (spawn) {
        gp4::thiscall_<0x0049f3a0, int>(GP4_ARRAY(void*, 0x00a53a84)[active], amount, side, &period, extra,
                                        delta.x, delta.y, delta.z, forward.x, forward.y, forward.z);
    }
}
GP4_IMPL(0x0049d600, Droplets_UpdateForView, "cdecl(u32[0..1]) -> void; globals=fuzz:i32; gfields={0x00a6e21c:u8{=0,0,0x80,1}, 0x00645950:i32{=1,2}, 0x00a4fcc8:ptr[0x60]:bytes, 0x00a53348:ptr[0xd8]:{0x2c:f32{=0.0,0.25,0.5,1.0,2.0}, 0xd0:f32{=0.0,0.25,0.5,1.0,2.0}}, 0x00aa0820:ptr[0x110]:f32{=1.0,-2.0,3.5,100.0,0.25}, 0x00a5110c*4/4:i32[0..21], 0x00a5631c*4/4:i32{=0,1,5}, 0x00a53350:u32{=1,16,33}, 0x00a53354:u32{=0}, 0x00a4fc48*32/4:f32{=1.0,-2.0,3.5,100.0,0.25,0.0}, 0x00a512c0*32/4:f32{=1.0,-2.0,3.5,100.0,0.25,0.0}, 0x00a51f58*16/4:f32{=1.0,-1.0,0.5,0.0,2.0}, 0x00a53294*3/4:f32{=1.0,-1.0,0.5,0.0}, 0x00a53a70:f32{=0.1,0.5,2.0}, 0x006458e0*4/4:u32[0..3], 0x006458e8*4/4:u32[0..4], 0x00645ac0*4/4:u32[0..4], 0x00a53a84*4/4:ptr[0x200]:{4:ptr[0x40]:{0x1c*6/4:u32[0..640]}, 8:u32[0..4], 0xc:ptr[0x1c0]:{4*4/0x70:i32[1..20], 8*4/0x70:u32[0..10], 0xc*4/0x70:u32[0..9], 0x10*4/0x70:f32{=0.0,1.0,100.0,5000.0}, 0x14*4/0x70:i32{=-1,0,1,2}}, 0x14:f32{=0.0,0.5,1.5}, 0x18:i32{=-1,0}}, 0x00a565a0:u32{=0,20000}, 0x00a565a4:u32{=0}, 0x00a66230:u32{=0,1,7,100,5000}}")
