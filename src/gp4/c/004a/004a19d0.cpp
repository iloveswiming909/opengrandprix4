#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)
#define DAT_0064a908 GP4_ARRAY(int32_t, 0x0064a908)
#define DAT_0064a960 GP4_GLOBAL(float, 0x0064a960)
#define DAT_0064b24c GP4_GLOBAL(uint8_t, 0x0064b24c)
#define DAT_00a4d5e8 GP4_GLOBAL(uint8_t, 0x00a4d5e8)
#define DAT_00a56db0 GP4_ARRAY(uint8_t, 0x00a56db0)
#define DAT_00a58440 GP4_GLOBAL(int32_t, 0x00a58440)
#define DAT_00a58455 GP4_GLOBAL(uint8_t, 0x00a58455)
#define DAT_00a58b20 GP4_GLOBAL(uint32_t*, 0x00a58b20)
#define DAT_00a58b24 GP4_GLOBAL(uint32_t, 0x00a58b24)
#define DAT_00a58b28 GP4_GLOBAL(uint32_t, 0x00a58b28)
#define DAT_00a58b2c GP4_GLOBAL(IDirect3DVertexBuffer8*, 0x00a58b2c)
#define DAT_00a6648c GP4_GLOBAL(uint32_t, 0x00a6648c)
#define DAT_00a66490 GP4_GLOBAL(uint32_t, 0x00a66490)
#define STR_DYNAMICBASE GP4_ARRAY(const char, 0x0064aa40)
#define STR_RESOURCES GP4_ARRAY(const char, 0x0064aa50)
#define STR_HW_ENVMAP GP4_ARRAY(const char, 0x0064aa60)

// FUNCTION: GP4 0x004a19d0
void __cdecl FUN_004a19d0(uint32_t* arg) {
    DAT_00a58b20 = arg;
    DAT_00a58b24 = 0;
    DAT_00a58b28 = 0;
    if (DAT_00a4d5e8 == 0 || DAT_00a6648c == 0 || DAT_00a66490 == 0) {
        DAT_00a58455 = 0;
        DAT_0064b24c = 0;
        return;
    }
    DAT_0064b24c = 1;
    DAT_00a58455 = (uint8_t)DAT_00a66490;
    uint8_t* mgr = (uint8_t*)arg[1];
    // The original reuses the argument's stack slot for the saved flag, the
    // vertex pointer and one of the two rotation angles.
    *(uint8_t*)&arg = mgr[0x8ec];
    mgr[0x8ec] = 1;
    int i = 0;
    if (DAT_00a58455 != 0) {
        do {
            if (DAT_00a4d5e8 == 0) {
                DAT_0064a908[i] = -1;
            } else {
                DAT_0064a908[i] = gp4::thiscall_<0x00450710, int>(
                    mgr, 0, 0x142, 0x16, 0x7fffffff, 0, 0x100, 0x100);
            }
            i++;
        } while (i < (int)DAT_00a58455);
    }
    mgr[0x8ec] = *(uint8_t*)&arg;
    if (DAT_0064a908[0] != -1) {
        if (gp4::thiscall_<0x0044f0a0, int>((void*)DAT_00a58b20[1], 0x78, 8, 0x102, 0,
                (int)(uint32_t)&DAT_00a58b2c, (int)(uint32_t)STR_HW_ENVMAP) >= 0) {
            if (DAT_00a58b2c->Lock(0, 0, (uint8_t**)&arg, 0) >= 0) {
                float*& f = *(float**)&arg;
                f[0] = -DAT_0064a960; f[1] = DAT_0064a960; f[2] = DAT_0064a960;
                ((uint32_t*)f)[3] = 0; ((uint32_t*)f)[4] = 0;
                f += 5;
                *(uint32_t*)&f[0] = *(uint32_t*)&DAT_0064a960;
                f[1] = DAT_0064a960; f[2] = DAT_0064a960;
                ((uint32_t*)f)[3] = 0x3f800000; ((uint32_t*)f)[4] = 0;
                f += 5;
                f[0] = -DAT_0064a960; f[1] = -DAT_0064a960; f[2] = DAT_0064a960;
                ((uint32_t*)f)[3] = 0; ((uint32_t*)f)[4] = 0x3f800000;
                f += 5;
                *(uint32_t*)&f[0] = *(uint32_t*)&DAT_0064a960;
                f[1] = DAT_0064a960; f[2] = DAT_0064a960;
                ((uint32_t*)f)[3] = 0x3f800000; ((uint32_t*)f)[4] = 0;
                f += 5;
                *(uint32_t*)&f[0] = *(uint32_t*)&DAT_0064a960;
                f[1] = -DAT_0064a960; f[2] = DAT_0064a960;
                ((uint32_t*)f)[3] = 0x3f800000; ((uint32_t*)f)[4] = 0x3f800000;
                f += 5;
                f[0] = -DAT_0064a960; f[1] = -DAT_0064a960; f[2] = DAT_0064a960;
                ((uint32_t*)f)[3] = 0; ((uint32_t*)f)[4] = 0x3f800000;
                f += 5;
                DAT_00a58b2c->Unlock();
            }
        }
    }
    for (uint32_t face = 0; face < 6; ++face) {
        float pitch;
        float& yaw = *(float*)&arg;
        yaw = DAT_005f0420;
        pitch = yaw;
        switch (face) {
        case 0: pitch = 1.5707963267948966f; yaw = DAT_005f0420; break;
        case 1: pitch = -1.5707963267948966f; yaw = DAT_005f0420; break;
        case 2: pitch = DAT_005f0420; yaw = -1.5707963267948966f; break;
        case 3: pitch = DAT_005f0420; yaw = 1.5707963267948966f; break;
        case 4: pitch = DAT_005f0420; yaw = DAT_005f0420; break;
        case 5: pitch = 3.14159265358979323846f; yaw = DAT_005f0420; break;
        }
        gp4::stdcall_<0x0055d1c9, int>(DAT_00a56db0 + face * 0x40, pitch, yaw, 0);
    }
    gp4::thiscall_<0x0044f5c0, void>(mgr);
    gp4::thiscall_<0x0044f4f0, void>(mgr, STR_RESOURCES);
    DAT_00a58440 = gp4::thiscall_<0x00450710, int>(
        mgr, (int)(uint32_t)STR_DYNAMICBASE, 2, 0x7fffffff, 0x7fffffff, 0, 0, 0);
    gp4::thiscall_<0x0044f5e0, void>(mgr);
}
GP4_IMPL(0x004a19d0, FUN_004a19d0,
    "cdecl(ptr[8]:{4:ptr[0x1000]:{4:ptr[0x24c0]:{4:ptr[0x28]:{0x24:ptr[0x200]:{0x44:u32{=0}}}, "
    "8:ptr[16]:com=IDirect3DDevice8}, "
    "8:u32{=0}, 0x24:u32{=0}, 0x30:u32{=0xffffffff}, 0x3c:u32{=0}, "
    "0xb80:u32{=0}, 0xb90:u32{=0}, 0xb98:u32{=0xffffffff}}}) -> void; "
    "globals=fuzz:i32; "
    "gfields={0x00a4d5e8:u8{=0,1}, 0x00a6648c:u32{=0,1}, "
    "0x00a66490:u32{=0,1,2,3,4,5,6,0x100,0x200,0x300}, "
    "0x0064a908:i32{=0,0xffffffff}, "
    "0x00a58b2c:u32{=0}}; "
    "comfail=off; "
    "emu=skip:win32 GetFullPathNameA")
