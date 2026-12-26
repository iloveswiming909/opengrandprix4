#include <gp4/gp4.h>

#define DAT_00a94ba4 GP4_GLOBAL(uint8_t, 0x00a94ba4)
#define DAT_00663aa0 GP4_GLOBAL(uint8_t, 0x00663aa0)
#define DAT_00a96a80 GP4_GLOBAL(uint8_t, 0x00a96a80)
#define g_nCrewSys_LastGameTime GP4_GLOBAL(int32_t, 0x00a96a84)
#define g_nCrewSys_FrameDeltaMs GP4_GLOBAL(int32_t, 0x00a96a88)
#define g_bCrewSys_TimeWentBackwards GP4_GLOBAL(uint8_t, 0x00a96a8c)
#define DAT_00a96a8d GP4_GLOBAL(uint8_t, 0x00a96a8d)
#define DAT_00a96a98 GP4_GLOBAL(int32_t, 0x00a96a98)
#define DAT_00a96a9c GP4_GLOBAL(int32_t, 0x00a96a9c)
#define DAT_00a96aa0 GP4_GLOBAL(int32_t, 0x00a96aa0)
#define DAT_00a96aa4 GP4_GLOBAL(uint8_t, 0x00a96aa4)

#pragma pack(push, 1)
struct Unknown_004d9c20 {
    uint8_t Unknown00[4];
    void* Object;                 // +0x04
    uint8_t Unknown08[0x64];
    void* Field6c;                // +0x6c
};
#pragma pack(pop)

// FUNCTION: GP4 0x004d9c20
void __fastcall FUN_004d9c20(Unknown_004d9c20* self, void* /*edx*/, int32_t time) {
    gp4::cdecl_<0x004dc1d0, void>(&DAT_00a94ba4);
    gp4::thiscall_<0x004e8ae0, int>(self->Field6c);
    DAT_00a96a9c = time;
    DAT_00a96aa0 = 0;
    g_nCrewSys_LastGameTime = time;
    g_bCrewSys_TimeWentBackwards = 1;
    DAT_00a96a80 = 1;
    g_nCrewSys_FrameDeltaMs = 0;
    DAT_00a96a98 = time;
    gp4::thiscall_<0x004dcbd0, void>(self, time);
    gp4::thiscall_<0x004d8c30, void>(self);
    gp4::thiscall_<0x004fc4b0, int>(self->Object);
    gp4::thiscall_<0x004f4860, int>(self->Object, 0);
    gp4::thiscall_<0x004dd1f0, void>(self);
    DAT_00a96a8d = 0;
    g_bCrewSys_TimeWentBackwards = 0;
    g_nCrewSys_FrameDeltaMs = 0;
    DAT_00663aa0 = 0;
    DAT_00a96aa4 = 1;
}
GP4_IMPL(0x004d9c20, FUN_004d9c20, "thiscall(ptr[0x78]:{4:ptr[0x670]:{0x10:ptr[0x24]:u8{=0,1}, 0x14:ptr[0x10]:i32[0..3], 0x18:ptr[0x10]:i32[0..0x10], 0x24:ptr[4]:bytes, 0x28:ptr[4]:bytes, 0x2c:ptr[0x10]:bytes, 0x30:i32[0..3], 0x54:i32[0..3], 0x188:ptr[8]:{4:i32[0..3]}, 0x194:ptr[0x100]:{0x28:ptr[0x400]:u8{=0}, 0x30:i32{=0}, 0x38:i32[0..3]}, 0x1f8:ptr[0x100]:{0x7c:i32{=0}, 0x84:ptr[0x80]:bytes, 0x88:ptr[0x160]:{0*88/4:ptr[0x80]:bytes}, 0x8c:ptr[0x300]:f32, 0x90:ptr[0x300]:f32, 0x94:ptr[0xc0]:f32, 0x98:ptr[0xc0]:f32, 0x9c:f32[0..3]}, 0x1fc:ptr[0x10]:u8{=0,1}, 0x200:ptr[0x10]:bytes, 0x20c:ptr[0x20]:u8{=0,1}, 0x210:ptr[0xc0]:bytes, 0x214:ptr[0x10]:bytes, 0x218:ptr[0xC00]:i32[0..1], 0x224:i32[0..4], 0x650:ptr[0x300]:{0*96/4:i32[0..1], 0x4*0x18/0x20:i32[0..3], 0x1c*0x18/0x20:ptr[0x90]:{0:i32[1..3], 4:ptr[0x100]:i32[0..3]}}, 0x654:ptr[0x200]:u32{=0,1}, 0x658:ptr[0x20]:i32[0..1], 0x65c:ptr[0x80]:i32{=0}, 0x660:ptr[0x80]:i32[0..3], 0x664:ptr[0x20]:u8{=0,1}, 0x668:u32[0..4]}, 0xc:u32{=2,5}, 0x30:ptr[0xb0]:{0x20:i32{=0,1}, 0x24:ptr[0x100]+0x60:{0:i32[0..100]}, 0x28:ptr[0x10]:{0:i32{=1}}}, 0x38:i32{=0,1,2}, 0x44:u32{=0x00a94b8c}, 0x48:ptr[0x8c0]:bytes, 0x58:ptr[0x400]:bytes, 0x5c:u8{=0,0,0,1}, 0x60:ptr[0x300]:{0*16/36:u32{=0,1,2,3,0x11,0x13,0x15,0x17,0x18,0x23,0x2f,0x3b,0x14,0x34,5,0x26,0x24,0x50,0,0,0x17,0x15,2,1,3,9}, 4*16/36:i32[0..12], 8*16/36:u32{=0,0x10000,0x20000,0x30001,0,0x10002}, 12*16/36:i32[0..3], 16*16/36:u32{=2}, 20*16/36:i32[0..3], 24*16/36:i32[0..3], 28*16/36:i32[0..3], 32*16/36:u32{=0,1,2}}, 0x64:i32{=0}, 0x68:u32{=0,1}, 0x6c:ptr[0x50]:{0:u32[0..8], 4:i32{=0x40000000}, 0xc:u32{=0x00a94bac,0x00a95000}, 0x10:i32{=0}}}, i32[0..16]) -> void; gfields={0x00a94ba4:ptr[0x40]:{0:ptr[0x40]:{0:ptr[0x40]:{0:ptr[0x40]:{0x10:i32[0..200]}, 4:i32{=1}, 8:i32[0..3], 0xc:i32[0..3], 0x10:i32[0..200], 0x14:i32[0..100]}, 4:i32{=1}, 8:i32[0..3], 0xc:i32[0..3], 0x10:i32[0..200], 0x14:i32[0..100]}, 4:i32{=1}, 8:i32[0..3], 0xc:i32[0..3], 0x10:i32[0..200], 0x14:i32[0..100]}, 0x00a94bac:i32{=0,1,2,3}, 0x00661e78*94/4:u32{=9}, 0x00661e7c:u32{=8}, 0x00661e84:u32{=8}, 0x006a1e78:u32{=9}, 0x006a1e80:u32{=9}, 0x006e1e78:u32{=9}, 0x00721e7c:u32{=9}, 0x00a94b8c:u8{=0,1}, 0x00a94b8d:u8{=1}, 0x00a94b8e:u8{=0}, 0x00a94b8f:u8{=1}, 0x00a94b94:i32{0x3f800000}, 0x00a9f520:u32{=0}, 0x00a9f524:u32{=0}, 0x00a9f528:u8{=0,1}, 0x00a9ec64:ptr[0x40]:{0x00:i32[0..2], 0x08:ptr[0x10]:i32{=8,0x11}, 0x10:i32[0..2], 0x18:ptr[0x10]:i32{=8,0x11}, 0x20:i32[0..2], 0x28:ptr[0x10]:i32{=8,0x11}, 0x30:i32[0..2], 0x38:ptr[0x10]:i32{=8,0x11}}, 0x00a539c0:ptr[0x70]:{0x44:ptr[0x220]:i32[0..21], 0x48:ptr[0xdc0]:f32}, 0x00aa1b54:u8{=0,1}, 0x00aa1b56:u8{=0}, 0x00aa1b20:i32[0..4], 0x00a539bc:ptr[0x10]:{0:u8{=0,1}}, 0x00aa0820:ptr[0x30]:f32, 0x00aa1ae8:ptr[0x100]:f32, 0x00662380*48/4:f32, 0x00662440*44/4:f32}")
