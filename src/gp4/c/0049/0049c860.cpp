#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Unknown_0049c860 {          // LOD manager list entry, stride 0x78
    int32_t carIndex;              // +0x00
    float dist;                    // +0x04
    uint8_t Unknown08[0x60];
    float Unknown68;               // +0x68
    uint8_t Unknown6c;
    uint8_t skip;                  // +0x6d
    uint8_t Unknown6e[2];
    float Unknown70;               // +0x70
    uint8_t visible;               // +0x74
    uint8_t Unknown75[3];
};
#pragma pack(pop)

#define DAT_009fa9ec GP4_GLOBAL(int32_t, 0x009fa9ec)
#define DAT_00645a9c GP4_GLOBAL(uint32_t, 0x00645a9c)
#define g_pD3DEngine GP4_GLOBAL(uint8_t*, 0x00a4dc28)

static void SetLodBias(uint32_t value)
{
    gp4::thiscall_<0x0044d310, int>(g_pD3DEngine, 0, 0x13, value);
    gp4::thiscall_<0x0044d310, int>(g_pD3DEngine, 1, 0x13, value);
    gp4::thiscall_<0x0044d310, int>(g_pD3DEngine, 2, 0x13, value);
    gp4::thiscall_<0x0044d310, int>(g_pD3DEngine, 3, 0x13, value);
}

// FUNCTION: GP4 0x0049c860
void __cdecl FUN_0049c860(int view, int pass, int mode)
{
    if (DAT_009fa9ec != 0) {
        SetLodBias(DAT_00645a9c);
    }
    gp4::thiscall_<0x0044d290, int>(g_pD3DEngine, 0x1c, 0);
    gp4::thiscall_<0x0044d290, int>(g_pD3DEngine, 0x89, 1);
    {
        uint8_t* engine = g_pD3DEngine;
        IDirect3DDevice8* device = *(IDirect3DDevice8**)(engine + 8);
        if (device->LightEnable(0, 1) >= 0) {
            *(uint32_t*)(engine + 0x534) = 1;
        }
    }
    gp4::thiscall_<0x0044d290, int>(g_pD3DEngine, 7, 1);
    gp4::thiscall_<0x0044d290, int>(g_pD3DEngine, 0x17, 4);
    gp4::thiscall_<0x0044d290, int>(g_pD3DEngine, 0xe, 1);
    gp4::thiscall_<0x004ad3d0, int>(GP4_GLOBAL(void*, 0x00a4f5a0));

    uint8_t* lod = GP4_GLOBAL(uint8_t*, 0x00a4f55c);
    uint32_t count = *(uint32_t*)(lod + 0x3c48);
    if (count != 0) {
        int parts[4];
        parts[0] = 0x15;
        parts[1] = 0x17;
        parts[2] = 0x11;
        parts[3] = 0x13;
        Unknown_0049c860* rec = (Unknown_0049c860*)(lod + 0x3c4c);
        do {
            int car = rec->carIndex;
            if (car == GP4_ARRAY(int32_t, 0x00a5110c)[view]) {
                uint8_t* matrix = GP4_ARRAY(uint8_t, 0x00a4df58) + car * 0x100;
                for (int i = 0; i < 4; i++) {
                    int part = parts[i];
                    uint8_t* model = GP4_ARRAY(uint8_t*, 0x00a51fd8)[car];
                    if (model[part * 0x2a0 + 0x174] != 0) {
                        gp4::thiscall_<0x00487530, void>(model, part, matrix);
                    }
                    matrix += 0x40;
                }
            } else {
                for (int i = 0; i < 4; i++) {
                    int part = parts[i];
                    uint8_t* model = GP4_ARRAY(uint8_t*, 0x00a51fd8)[car];
                    if (model[part * 0x2a0 + 0x174] != 0) {
                        gp4::thiscall_<0x0048b1f0, void>(model, part);
                    }
                }
            }
            if (rec->skip == 0) {
                rec->visible = 0;
                uint8_t follow = 0;
                if ((GP4_GLOBAL(uint8_t, 0x00a562f0) != 0 || GP4_GLOBAL(uint8_t, 0x00a562f1) == 0 ||
                     GP4_ARRAY(uint8_t, 0x00a562f4)[car] == 0) &&
                    GP4_ARRAY(uint8_t*, 0x00a51fd8)[car] != 0 &&
                    GP4_ARRAY(uint8_t*, 0x00a51fd8)[car][0x4a54] != 0) {
                    if (mode == 1 && car == GP4_ARRAY(int32_t, 0x00a5110c)[view]) {
                        follow = 1;
                    }
                    if (GP4_GLOBAL(uint8_t, 0x00a4d5e8) != 0) {
                        bool on;
                        if (GP4_GLOBAL(uint8_t, 0x00645aa8) != 0 &&
                            (GP4_GLOBAL(float, 0x00a64e70) + GP4_GLOBAL(float, 0x005f0428)) *
                                    GP4_GLOBAL(float, 0x005f0424) * GP4_GLOBAL(float, 0x00645aa4) <
                                rec->dist) {
                            on = true;
                        } else {
                            on = rec->Unknown68 < GP4_GLOBAL(float, 0x00645aa0) || mode == 1 ||
                                 mode == 3 || mode == 2 || follow;
                        }
                        if (on) {
                            gp4::cdecl_<0x0045ee70, uint8_t*>(0x12)[0x60] = 1;
                        } else {
                            gp4::cdecl_<0x0045ee70, uint8_t*>(0x12)[0x60] = follow;
                        }
                    }
                    if (follow) {
                        gp4::thiscall_<0x0048a5c0, void>(GP4_ARRAY(uint8_t*, 0x00a51fd8)[car], 0.2f, 0);
                    }
                    int result = gp4::thiscall_<0x00488ed0, int>(GP4_ARRAY(uint8_t*, 0x00a51fd8)[car], 0, 0);
                    rec->visible = 1;
                    if (follow) {
                        gp4::Regs regs = {};
                        regs.ecx = (uint32_t)GP4_ARRAY(uint8_t*, 0x00a51fd8)[car];
                        regs.eax = result;
                        gp4::call_regs(0x0048a750, regs);
                    }
                    if (GP4_GLOBAL(uint8_t, 0x00a562f0) != 0 &&
                        GP4_GLOBAL(float, 0x00645a78) > GP4_GLOBAL(float, 0x005f0424)) {
                        uint8_t* model = GP4_ARRAY(uint8_t*, 0x00a51fd8)[car];
                        if ((model[0x4a05] != 0 || model[0x4a06] == 0) &&
                            rec->Unknown70 != GP4_GLOBAL(float, 0x005f0420)) {
                            GP4_ARRAY(uint8_t, 0x00a562f4)[car] = 1;
                            GP4_GLOBAL(uint8_t, 0x00a562f1)++;
                        }
                    }
                }
            }
            rec++;
        } while (--count != 0);
    }

    gp4::cdecl_<0x0049c6b0, int>(pass, mode, 0, 0, 1.0f);
    {
        uint8_t* engine = g_pD3DEngine;
        IDirect3DDevice8* device = *(IDirect3DDevice8**)(engine + 8);
        if (device->LightEnable(0, 0) >= 0) {
            *(uint32_t*)(engine + 0x534) = 0;
        }
    }
    gp4::thiscall_<0x0044d290, int>(g_pD3DEngine, 0x89, 0);
    uint32_t ticks = *(uint32_t*)(GP4_GLOBAL(uint8_t*, 0x00a53aa0) + 0xc);
    *(float*)&view = gp4::x87::narrow_f32(
        (gp4::x87::ext_i64((int64_t)ticks) - gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f051c))) *
        gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f04e4)) * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f06e4)));
    if (DAT_009fa9ec != 0) {
        SetLodBias(*(uint32_t*)&view);
    }
}
GP4_IMPL(0x0049c860, FUN_0049c860, "cdecl(i32{=0,1}, i32[0..3], i32{=0,1,2,3,4}) -> void; globals=fuzz:i32; gfields={0x009fa9ec:u32{=0,1}, 0x00a4dc28:ptr[0x2000]:{*bytes, 8:ptr[16]:com=IDirect3DDevice8, 0xe78*256/4:u32{=0,1,2}, 0x1378*256/4:u32{=0xffffffff,0,1,2}}, 0x00a4f5a0:ptr[0x10]:layout=didev_004ad3d0, 0x00a4f55c:ptr[0x3e00]:{0x3c48:u32{=0,1,2,3}, 0x3c4c:i32{=0,1,2}, 0x3c50:f32{=-1.0,0.0,1.0,100.0}, 0x3cb4:f32{=-1.0,0.0,1.0,100.0}, 0x3cb9:u8{=0,0,1}, 0x3cbc:f32{=0.0,1.0}, 0x3cc4:i32{=0,1,2}, 0x3cc8:f32{=-1.0,0.0,1.0,100.0}, 0x3d2c:f32{=-1.0,0.0,1.0,100.0}, 0x3d31:u8{=0,0,1}, 0x3d34:f32{=0.0,1.0}, 0x3d3c:i32{=0,1,2}, 0x3d40:f32{=-1.0,0.0,1.0,100.0}, 0x3da4:f32{=-1.0,0.0,1.0,100.0}, 0x3da9:u8{=0,0,1}, 0x3dac:f32{=0.0,1.0}}, 0x00a5110c*2/4:i32{=0,1,2}, 0x00a51fd8*3/4:ptr[0x5000]:{*bytes, 0x168*25/672:u32{=0}, 0x16c*25/672:u32{=25}, 0x170:u32{=25}, 0x168:u32{=25}, 0x16c:u32{=1}, 0x410:u32{=2}, 0x6b0:u32{=3}, 0x950:u32{=4}, 0xbf0:u32{=5}, 0xe90:u32{=6}, 0x1130:u32{=7}, 0x13d0:u32{=8}, 0x1670:u32{=9}, 0x1910:u32{=10}, 0x1bb0:u32{=11}, 0x1e50:u32{=12}, 0x20f0:u32{=13}, 0x2390:u32{=14}, 0x2630:u32{=15}, 0x28d0:u32{=16}, 0x2b70:u32{=17}, 0x2e10:u32{=18}, 0x30b0:u32{=19}, 0x3350:u32{=20}, 0x35f0:u32{=21}, 0x3890:u32{=22}, 0x3b30:u32{=23}, 0x3dd0:u32{=24}, 0x4070:u32{=25},0x4a04:u8{=0}, 0x4a05:u8{=0,1}, 0x4a06:u8{=0,1}, 0x4a54:u8{=0,1,1,1}},0x009fb440:ptr[0x70]:bytes,0x00a562f0:u8{=0,1}, 0x00a562f1:u8{=0,1}, 0x00a562f4*3/1:u8{=0,1}, 0x00a4d5e8:u8{=0,1}, 0x00645aa8:u8{=0,1}, 0x00645aa0:f32{=0.0,1.0}, 0x00645aa4:f32{=1.0,2.0}, 0x00a64e70:f32{=0.0,1.0}, 0x00645a78:f32{=0.0,100.0}, 0x00a53aa0:ptr[0x10]:bytes}")
