#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)
#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)
#define DAT_005f065c GP4_GLOBAL(float, 0x005f065c)
#define DAT_005f07a8 GP4_GLOBAL(float, 0x005f07a8)
#define DAT_005f0844 GP4_GLOBAL(float, 0x005f0844)
#define DAT_005f0848 GP4_GLOBAL(float, 0x005f0848)
#define DAT_005f084c GP4_GLOBAL(float, 0x005f084c)
#define DAT_006433f4 GP4_GLOBAL(float, 0x006433f4)
#define DAT_006433f8 GP4_GLOBAL(float, 0x006433f8)
#define g_abParticles GP4_ARRAY(uint8_t, 0x00854414)
#define DAT_00a4a300 GP4_GLOBAL(uint32_t, 0x00a4a300)
#define DAT_00a4a308 GP4_GLOBAL(uint32_t, 0x00a4a308)
#define DAT_00a4a310 GP4_ARRAY(float, 0x00a4a310)
#define DAT_00a4b310 GP4_GLOBAL(float, 0x00a4b310)
#define DAT_00a4b314 GP4_GLOBAL(IDirect3DVertexBuffer8*, 0x00a4b314)
#define DAT_00a4b318 GP4_GLOBAL(IDirect3DVertexBuffer8*, 0x00a4b318)
#define DAT_00a4b31c GP4_GLOBAL(uint8_t, 0x00a4b31c)
#define DAT_00a64e84 GP4_GLOBAL(float, 0x00a64e84)

#define DW(o) (*(uint32_t*)(engine + (o)))
#define BY(o) (*(uint8_t*)(engine + (o)))
#define DEV (*(IDirect3DDevice8**)(engine + 8))

typedef unsigned long(__stdcall* timeGetTime_0047d500)(void);

static void queueState(uint8_t* engine, int state, int value) {
    gp4::thiscall_<0x0044d290, int>(engine, state, value);
}

static void stageState(uint8_t* engine, int stage, int type, int value) {
    gp4::thiscall_<0x0044d310, int>(engine, stage, type, value);
}

static void bindStream(uint8_t* engine, IDirect3DVertexBuffer8* vb) {
    if ((uint32_t)vb != DW(0x1fb0) || DW(0x1fc0) != 0x18) {
        DW(0x1fb0) = (uint32_t)vb;
        DW(0x1fc0) = 0x18;
        DEV->SetStreamSource(0, vb, 0x18);
    }
}

// FUNCTION: GP4 0x0047d500
// Draws the live particles: builds the two vertex buffers and issues one draw call for each.
void __cdecl FUN_0047d500(uint8_t* engine) {
    if (DAT_00a4b314 == 0 || DAT_00a4b318 == 0)
        return;

    uint32_t now = GP4_IAT(timeGetTime_0047d500, 0x005f036c)();
    double start;
    if (!DAT_00a4b31c) {
        DAT_00a4b31c = 1;
        DAT_00a4a308 = now;
        for (int i = 0; i < 64; i++) {
            float angle = (float)((double)i * DAT_005f084c * DAT_005f0848);
            gp4::stdcall_<0x0055cf02, int>(&DAT_00a4a310[i * 16], angle);
        }
        start = DAT_005f0420;
    } else {
        start = DAT_00a4b310;
    }

    uint32_t last = DAT_00a4a308;
    uint32_t dt = now - last;
    if (now < last)
        dt--;
    DAT_00a4b310 = (float)((double)dt * DAT_005f0844 + start);
    double whole = gp4::cdecl_<0x005db88c, double>((double)(DAT_00a4b310 * DAT_005f0848));
    DAT_00a4a308 = now;
    DAT_00a4b310 = (float)(DAT_00a4b310 - whole * DAT_005f07a8);

    float world[16];
    world[1] = 0.0f; world[2] = 0.0f; world[3] = 0.0f; world[4] = 0.0f;
    world[6] = 0.0f; world[7] = 0.0f; world[8] = 0.0f; world[9] = 0.0f;
    world[11] = 0.0f; world[12] = 0.0f; world[13] = 0.0f; world[14] = 0.0f;
    world[0] = 1.0f; world[5] = 1.0f; world[10] = 1.0f; world[15] = 1.0f;
    *(D3DMATRIX*)(engine + 0x2018) = *(D3DMATRIX*)world;
    DEV->SetTransform(0x100,(D3DMATRIX*)world);

    uint32_t zwrite;
    gp4::thiscall_<0x0044d3b0, int>(engine, 0xe, &zwrite);
    queueState(engine, 0xe, 0);
    queueState(engine, 0x1b, 1);
    queueState(engine, 0x13, 5);
    queueState(engine, 0x14, 6);
    queueState(engine, 0xf, 1);
    queueState(engine, 0x18, 1);
    queueState(engine, 0x19, 7);
    stageState(engine, 0, 0xb, 0);
    stageState(engine, 0, 0x18, 0);
    stageState(engine, 0, 4, 4);
    stageState(engine, 0, 5, 2);
    stageState(engine, 0, 6, 0);
    stageState(engine, 0, 1, 2);
    stageState(engine, 0, 2, 2);
    stageState(engine, 0, 3, 0);

    if ((BY(0x1f9d) & 0x80) || DW(0x1f80) != 0) {
        DW(0x1f80) = 0;
        BY(0x1f9d) = 1;
        BY(0x1fa4) = 1;
    }
    stageState(engine, 1, 0xb, 0);
    stageState(engine, 1, 1, 1);
    stageState(engine, 1, 4, 1);
    DW(0x24a0) = 0;
    DEV->SetPixelShader(0);
    queueState(engine, 0x89, 0);
    DEV->SetVertexShader(0x142);

    if ((BY(0x1f9c) & 0x80) || DW(0x1f7c) != DAT_00a4a300) {
        DW(0x1f7c) = DAT_00a4a300;
        BY(0x1f9c) = 1;
        BY(0x1fa4) = 1;
    }

    D3DMATRIX view = *(D3DMATRIX*)(engine + 0x1fd8);
    uint8_t* quads;
    uint8_t* quads2;
    uint32_t count = 0;
    DAT_00a4b314->Lock(0, 0, &quads, 0x2000);
    DAT_00a4b318->Lock(0, 0, &quads2, 0x2000);

    uint32_t count2 = 0;
    DAT_006433f4 = 1.0f;
    {
        gp4::Regs c = {};
        c.st_in = 1;
        gp4::x87::set_in_st(c, 0, gp4::x87::ext_f32(DAT_00a64e84) * gp4::x87::ext_f32(DAT_005f065c));
        gp4::call_regs(0x005daabc, c);
        DAT_006433f8 = (float)((double)DAT_005f065c - (double)(int)c.eax + DAT_005f0428);
    }

    float acc = 0.0f;
    uint8_t* particle = g_abParticles;
    for (int i = 0; i < 0x140; i++, particle += 0xe0) {
        bool step = false;
        gp4::x87::Ext next = gp4::x87::ext_f32(acc) + gp4::x87::ext_f32(DAT_005f0428);
        acc = gp4::x87::narrow_f32(next);
        if (!(gp4::x87::fcom(next, gp4::x87::ext_f32(DAT_006433f8)) & 0x100)) {
            acc = 0.0f;
            step = true;
        }
        if ((particle[0x4c] & 1) && step) {
            switch (particle[0x55]) {
            case 12:
                count += gp4::cdecl_<0x0047ba80, int>(&quads, particle, &view, i);
                break;
            case 2:
                if (count2 < 0x26)
                    count2 += gp4::cdecl_<0x0047d160, int>(&quads2, particle, &view, i);
                break;
            case 8:
                count += gp4::cdecl_<0x0047cc50, int>(&quads, particle, &view, i);
                break;
            case 9:
                count += gp4::cdecl_<0x0047cc50, int>(&quads, particle, &view, i);
                break;
            case 1:
                count += gp4::cdecl_<0x0047bd90, int>(&quads, particle, &view, i, 0);
                break;
            case 3:
                count += gp4::cdecl_<0x0047c940, int>(&quads, particle, &view, i);
                break;
            case 6:
                count += gp4::cdecl_<0x0047bd90, int>(&quads, particle, &view, i, 0);
                break;
            case 10:
                count += gp4::cdecl_<0x0047c3b0, int>(&quads, particle, &view, i);
                break;
            case 11:
                count += gp4::cdecl_<0x0047bd90, int>(&quads, particle, &view, i, 1);
                break;
            }
        }
        if (count > 0x4fc)
            break;
    }

    DAT_00a4b314->Unlock();
    DAT_00a4b318->Unlock();

    if (count != 0) {
        bindStream(engine, DAT_00a4b314);
        gp4::thiscall_<0x0044d440, int>(engine);
        DEV->DrawPrimitive(4, 0, count);
    }
    if (count2 != 0) {
        bindStream(engine, DAT_00a4b318);
        gp4::thiscall_<0x0044d440, int>(engine);
        DEV->DrawPrimitive(4, 0, count2);
    }
    queueState(engine, 0xe, zwrite);
}
GP4_IMPL(0x0047d500, FUN_0047d500, "cdecl(ptr[0x2500]:{*bytes, 8:ptr[16]:com=IDirect3DDevice8, 0x34*256/4:u32{=0,1}, 0x674*256/8:u32{=0,1}, 0x574*256/1:u8{=0xff,0,1,2}, 0xe78*256/4:u32{=0,1,2}, 0x1378*256/4:u32{=0xffffffff,0,1,2}, 0x1778*256/8:u32{=0,1}, 0x1fa8:ptr[0x50]:bytes, 0x434*256/1:i8[-1..1], 0x1278*256/1:i8[-1..1], 0x1f9c*8/1:u8{0,1,2,0xff}, 0x1fac:u8[0..1], 0xe74:u8[0..6], 0x1f78:u8[0..6], 0x177c*256/8:u8[0..7], 0x177d*256/8:u8[0..31], 0x1f7c:u32{=0,0x1234}, 0x1f80:u32{=0,0x1234},0x1fb0:u32{=0,0x1234}, 0x1fc0:u32{=0,0x18}, 0x1fd8*16/4:f32{=1.0,0.0,-0.5}}) -> void; globals=fuzz:i32; gfields={0x00a4a300:u32{=0,0x1234}, 0x00a4b314:nptr[16]:com=IDirect3DVertexBuffer8, 0x00a4b318:nptr[16]:com=IDirect3DVertexBuffer8, 0x00a4b31c:u8{=0,1,1,1}, 0x00a4b310:f32{=0.0,1.5,-3.25,40.0}, 0x00a4a310*1024/4:f32{=1.0,0.25,2.0}, 0x00a64e84:f32{=0.0,0.5,1.0,0.25}, 0x00854414*672/1:u8, 0x0085442c*3/4:i32[-100000..100000], 0x0085450c*3/4:i32[-100000..100000], 0x008545ec*3/4:i32[-100000..100000], 0x00854474:i32[0..5000], 0x00854554:i32[0..5000], 0x00854634:i32[0..5000], 0x0085447c:i16[-100..1000], 0x0085455c:i16[-100..1000], 0x0085463c:i16[-100..1000], 0x00854460:u8{=1,1,3,0}, 0x00854540:u8{=1,1,3,0}, 0x00854620:u8{=1,1,3,0}, 0x00854469:u8[0..13], 0x00854549:u8[0..13], 0x00854629:u8[0..13]}; comfail=off")
