#include <gp4/gp4.h>

typedef void* (__stdcall *GetProcessHeap_t)();
typedef void* (__stdcall *HeapAlloc_t)(void*, uint32_t, uint32_t);
typedef int (__stdcall *HeapFree_t)(void*, uint32_t, void*);

// Widens the ANSI string (sign-extending each byte, terminator included) into a heap buffer, draws it with
// CGP4Font_DrawTextWide and frees the buffer.
// FUNCTION: GP4 0x00474cb0
void __fastcall CGP4Font_DrawTextAnsi(void* self, void* /*edx*/, int x, int y, const char* text, int color) {
    const char* end = text;
    while (*end != '\0') ++end;
    const int32_t count = (int32_t)(end - text) + 1;
    uint16_t* wide = (uint16_t*)GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, count * 2);
    for (int32_t i = 0; i < count; i++) {
        wide[i] = (uint16_t)(int16_t)(signed char)text[i];
    }
    gp4::thiscall_<0x00473b20, int>(self, x, y, wide, color);
    GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, wide);
}
GP4_IMPL(0x00474cb0, CGP4Font_DrawTextAnsi, "thiscall(ptr[0x4a0]:{*bytes,0:nptr[16]:bytes,4:nptr[16]:bytes,8:nptr[16]:bytes,0xc:nptr[16]:bytes,0x24:f32{=0.25,0.5,1.0,2.0},0x28:f32{=0.25,0.5,1.0,2.0},0x30:i32[0..0x960],0x68*0x100/4:ptr[0x14]:{0:u8[0..3],4:f32[-100..100],8:f32[-100..100],0xc:f32[-100..100],0x10:f32[-100..100]},0x468:nptr[0x14]:{0:u8[0..3],4:f32[-100..100],8:f32[-100..100],0xc:f32[-100..100],0x10:f32[-100..100]},0x470:ptr[16]:com=IDirect3DVertexBuffer8,0x474:ptr[0x2060]:{*bytes,8:ptr[16]:com=IDirect3DDevice8,0x1c*6/4:i32[0..0x400],0x34*256/4:u32{=0,1},0x8c:i32{=0,1,2,3},0x434*256/1:u8{0,1,2,0xff},0x44a:u8{=0,0x80},0x554:u32{=0,1,2,3},0x56c:u8{=0,1},0x56d:u8{=0,1},0x574*8/1:u8{0xff,0,1,2},0x58a:u8{=0xff,0xff,3},0x674*256/8:u32{=0,1},0xe74:u8[0..3],0xe78*256/4:u32{=0,1,2},0x1278*256/1:i8[-2..2],0x1378*256/4:u32{=0xffffffff,0,1,2},0x1778*256/8:u32{=0,1},0x1f78:u8[0..3],0x1f7c:u32{=0,1},0x1f80:u32{=0,1},0x1f9c:u8{0x80,0x80,1},0x1f9d:u8{=0,1,0x80},0x1fa4:u8{=0,1},0x1fa8:u32{0xa4a260,0x1234,0},0x1fac:u8{=1,0x81},0x1fb0:u32{=0},0x1fc0:u32{=0x1c,0}},0x47c:u8{=0,1},0x47d:u8{=0,1},0x47e:u8{=0,1},0x480:u32,0x484:u32,0x488:u8{0,0x80,0xff},0x489:u8{=0,1}}, f32[-2..2], f32[-2..2], ptr[0x40]:{0*0x1f:u8{=0,0x20,0x41,0x61,0x62,0x63,0x64}, 0x1f:u8{=0}}, i32{=0,1,2}) -> void; gfields={0x009fa9e0:u32{=0,1}}; comfail=off; maxinsn=40000000; wall=1200")
