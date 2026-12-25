#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Matrix_0049cc70 {
    uint32_t m[12];
    uint32_t pos[3];
    uint32_t w;
};
#pragma pack(pop)

#define g_pD3DEngine GP4_GLOBAL(uint8_t*, 0x00a4dc28)

// Redraws the viewed car's cockpit parts (nodes 0x11..0x14 that are flagged, then node 1) with the
// car root moved to the matrix at +0x334 translated into the cockpit matrix.
// The spec pins car+0x4a04 = 0 (0x00488ed0's early return): the node lists it receives are not observed.
// FUNCTION: GP4 0x0049cc70
void __cdecl FUN_0049cc70(int view)
{
    if (GP4_GLOBAL(uint8_t, 0x00a4d5e8) != 0) {
        gp4::cdecl_<0x0045ee70, uint8_t*>(0x12)[0x60] = 0;
    }
    gp4::thiscall_<0x0044d290, int>(g_pD3DEngine, 7, 1);
    gp4::thiscall_<0x0044d290, int>(g_pD3DEngine, 0xe, 1);
    gp4::thiscall_<0x0044d290, int>(g_pD3DEngine, 0x17, 4);
    gp4::thiscall_<0x0044d290, int>(g_pD3DEngine, 0x89, 1);
    {
        uint8_t* engine = g_pD3DEngine;
        IDirect3DDevice8* device = *(IDirect3DDevice8**)(engine + 8);
        if (device->LightEnable(0, 1) >= 0) {
            *(uint32_t*)(engine + 0x534) = 1;
        }
    }

    uint8_t* car = GP4_ARRAY(uint8_t*, 0x00a51fd8)[GP4_ARRAY(int32_t, 0x00a5110c)[view]];
    int second[2] = {1, 0x19};
    int candidates[5] = {0x11, 0x13, 0x12, 0x14, 0x19};
    int visible[5];
    int count = 0;
    int node = candidates[0];
    const int* next = candidates;
    do {
        uint8_t* record = car + node * 0x2a0;
        if (record[0x174] != 0 && record[0x2d4] != 0) {
            visible[count++] = node;
        }
        node = *++next;
    } while (node != 0x19);
    visible[count] = 0x19;

    Matrix_0049cc70 unused;
    Matrix_0049cc70 moved;
    gp4::thiscall_<0x0046ff00, int>(GP4_GLOBAL(void*, 0x00a4fcc8), &unused, &moved);

    Matrix_0049cc70 original = *(Matrix_0049cc70*)(car + 0x334);
    moved.pos[0] = original.pos[0];
    moved.pos[1] = original.pos[1];
    moved.pos[2] = original.pos[2];
    gp4::thiscall_<0x00487530, void>(car, 0, &moved);
    gp4::thiscall_<0x004877e0, int>(car);
    gp4::thiscall_<0x00488ed0, int>(car, 0, visible);
    gp4::thiscall_<0x00488ed0, int>(car, 0, second);
    gp4::thiscall_<0x00487530, void>(car, 0, &original);

    gp4::thiscall_<0x0044d290, int>(g_pD3DEngine, 0x89, 0);
    {
        uint8_t* engine = g_pD3DEngine;
        IDirect3DDevice8* device = *(IDirect3DDevice8**)(engine + 8);
        if (device->LightEnable(0, 0) >= 0) {
            *(uint32_t*)(engine + 0x534) = 0;
        }
    }
}
GP4_IMPL(0x0049cc70, FUN_0049cc70, "cdecl(i32{=0,1}) -> void; globals=fuzz:i32; gfields={0x00a4d5e8:u8{0,1}, 0x009fb440:ptr[0x68]:bytes, 0x00a4dc28:ptr[0xe80]:{8:ptr[4]:com=IDirect3DDevice8, 0x34*138/4:i32{=0,1,2}, 0x434*138/1:u8, 0x574*138/1:u8{0xff,0,1,2}, 0xe74:u8}, 0x00a5110c*2/4:u32{=0,1}, 0x00a51fd8*2/4:ptr[0x5000]:{*bytes, 0x168*25/0x2a0:u32{=0}, 0x16c*25/0x2a0:u32{=25}, 0x170*25/0x2a0:u32{=25}, 0x168:u32{=25}, 0x174*25/0x2a0:u8{0,1,1}, 0x2d4*25/0x2a0:u8{0,1,1}, 0x4a04:u8{=0}},0x00a4fcc8:ptr[0xd48]:bytes}")
