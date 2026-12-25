#include <gp4/gp4.h>
#include <gp4/x87.h>

typedef void(__fastcall* Slot1c_005d5db0)(void* self);

static __forceinline void Slot1c(uint8_t* member) {
    ((Slot1c_005d5db0)(*(void***)member)[7])(member);
}

static __forceinline float Plus(float base, int divisor) {
    return gp4::x87::narrow_f32(gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa0d0)) / gp4::x87::ext_i32(divisor) +
                                gp4::x87::ext_f32(base));
}

static __forceinline float Minus(float base, int divisor) {
    return gp4::x87::narrow_f32(gp4::x87::ext_f32(base) -
                                gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa0d0)) / gp4::x87::ext_i32(divisor));
}

#define I32_(off) (*(int32_t*)(self + (off)))
#define F32_(off) (*(float*)(self + (off)))
#define DRAW_(obj, x, y, c0, c1, c2)                                                                              \
    gp4::thiscall_<0x005bd760, int>(obj, 0, 0, x, y, I32_(0x8c), I32_(0x90), I32_(0x1f20), I32_(0x1f1c),          \
                                    I32_(0x1f48), c0, c1, c2, 0x22, 0, 0, 2, 0)
#define BLACK_ (int32_t)0xff000000

// Refreshes the five embedded gadgets through virtual slot +0x1c, then draws through each of them: the first at the
// position (+0x84, +0x88) in the colours +0x74/+0x78, the other four in black one pixel step off diagonally.
// FUNCTION: GP4 0x005d5db0
void __fastcall FUN_005d5db0(uint8_t* self) {
    Slot1c(self + 0x160);
    Slot1c(self + 0x740);
    Slot1c(self + 0xd20);
    Slot1c(self + 0x1300);
    Slot1c(self + 0x18e0);

    DRAW_(self + 0x160, F32_(0x84), F32_(0x88), I32_(0x74), I32_(0x78), I32_(0x78));
    {
        float y = Plus(F32_(0x88), GP4_GLOBAL(int32_t, 0x009ed5bc));
        float x = Plus(F32_(0x84), GP4_GLOBAL(int32_t, 0x009ed5b8));
        DRAW_(self + 0x740, x, y, BLACK_, BLACK_, BLACK_);
    }
    {
        float y = Minus(F32_(0x88), GP4_GLOBAL(int32_t, 0x009ed5bc));
        float x = Minus(F32_(0x84), GP4_GLOBAL(int32_t, 0x009ed5b8));
        DRAW_(self + 0xd20, x, y, BLACK_, BLACK_, BLACK_);
    }
    {
        float y = Plus(F32_(0x88), GP4_GLOBAL(int32_t, 0x009ed5bc));
        float x = Minus(F32_(0x84), GP4_GLOBAL(int32_t, 0x009ed5b8));
        DRAW_(self + 0x1300, x, y, BLACK_, BLACK_, BLACK_);
    }
    {
        float y = Minus(F32_(0x88), GP4_GLOBAL(int32_t, 0x009ed5bc));
        float x = Plus(F32_(0x84), GP4_GLOBAL(int32_t, 0x009ed5b8));
        DRAW_(self + 0x18e0, x, y, BLACK_, BLACK_, BLACK_);
    }
}

#define VB_ "nptr[0x40]:{0*4/4:nptr[16]:com=IDirect3DVertexBuffer8, 0x14:i32[0..3]}"
#define M0_ "0x160:u32{=0x005fa138}, 0x254:nptr[16]:com=IDirect3DVertexBuffer8, 0x25c:nptr[0x58]:{0x50:u32{=0}}, 0x188:i32[0..3], 0x1a8:u32{=0,2,10}, 0x1ac:u32{=0,2,10}, 0x1e4:f32{=0,10.5,-3.0,100.0}, 0x1e8:f32{=0,7.25,50.0}, 0x1ec:f32{=1.0,20.0}, 0x1f0:f32{=1.0,30.0}, 0x1fa:u8{=0,1}, 0x200:u32{=0}, 0x204:u32{=0}, 0x228:u32{=0}, 0x298:u32[0..3], 0x2a0:u32{=0,0x10000,1}, 0x2b0:" VB_ ", 0x2b4:" VB_ ", 0x2bc:u8{=0,1}, 0x2c4:f32, 0x2d0:u32{=0}, 0x2d8:i32[0..3], 0x2e4:f32{=1.0,0.5}, 0x2ec:i32{=1}, 0x2f0:i32[0..3], 0x2f4:i32[0..3], 0x31c:f32, 0x72c:nptr[0x5d0]:bytes, 0x734:u32{=0,1}"
#define M1_ "0x740:u32{=0x005fa138}, 0x834:nptr[16]:com=IDirect3DVertexBuffer8, 0x83c:nptr[0x58]:{0x50:u32{=0}}, 0x768:i32[0..3], 0x788:u32{=0,2,10}, 0x78c:u32{=0,2,10}, 0x7c4:f32{=0,10.5,-3.0,100.0}, 0x7c8:f32{=0,7.25,50.0}, 0x7cc:f32{=1.0,20.0}, 0x7d0:f32{=1.0,30.0}, 0x7da:u8{=0,1}, 0x7e0:u32{=0}, 0x7e4:u32{=0}, 0x808:u32{=0}, 0x878:u32[0..3], 0x880:u32{=0,0x10000,1}, 0x890:" VB_ ", 0x894:" VB_ ", 0x89c:u8{=0,1}, 0x8a4:f32, 0x8b0:u32{=0}, 0x8b8:i32[0..3], 0x8c4:f32{=1.0,0.5}, 0x8cc:i32{=1}, 0x8d0:i32[0..3], 0x8d4:i32[0..3], 0x8fc:f32, 0xd0c:nptr[0x5d0]:bytes, 0xd14:u32{=0,1}"
#define M2_ "0xd20:u32{=0x005fa138}, 0xe14:nptr[16]:com=IDirect3DVertexBuffer8, 0xe1c:nptr[0x58]:{0x50:u32{=0}}, 0xd48:i32[0..3], 0xd68:u32{=0,2,10}, 0xd6c:u32{=0,2,10}, 0xda4:f32{=0,10.5,-3.0,100.0}, 0xda8:f32{=0,7.25,50.0}, 0xdac:f32{=1.0,20.0}, 0xdb0:f32{=1.0,30.0}, 0xdba:u8{=0,1}, 0xdc0:u32{=0}, 0xdc4:u32{=0}, 0xde8:u32{=0}, 0xe58:u32[0..3], 0xe60:u32{=0,0x10000,1}, 0xe70:" VB_ ", 0xe74:" VB_ ", 0xe7c:u8{=0,1}, 0xe84:f32, 0xe90:u32{=0}, 0xe98:i32[0..3], 0xea4:f32{=1.0,0.5}, 0xeac:i32{=1}, 0xeb0:i32[0..3], 0xeb4:i32[0..3], 0xedc:f32, 0x12ec:nptr[0x5d0]:bytes, 0x12f4:u32{=0,1}"
#define M3_ "0x1300:u32{=0x005fa138}, 0x13f4:nptr[16]:com=IDirect3DVertexBuffer8, 0x13fc:nptr[0x58]:{0x50:u32{=0}}, 0x1328:i32[0..3], 0x1348:u32{=0,2,10}, 0x134c:u32{=0,2,10}, 0x1384:f32{=0,10.5,-3.0,100.0}, 0x1388:f32{=0,7.25,50.0}, 0x138c:f32{=1.0,20.0}, 0x1390:f32{=1.0,30.0}, 0x139a:u8{=0,1}, 0x13a0:u32{=0}, 0x13a4:u32{=0}, 0x13c8:u32{=0}, 0x1438:u32[0..3], 0x1440:u32{=0,0x10000,1}, 0x1450:" VB_ ", 0x1454:" VB_ ", 0x145c:u8{=0,1}, 0x1464:f32, 0x1470:u32{=0}, 0x1478:i32[0..3], 0x1484:f32{=1.0,0.5}, 0x148c:i32{=1}, 0x1490:i32[0..3], 0x1494:i32[0..3], 0x14bc:f32, 0x18cc:nptr[0x5d0]:bytes, 0x18d4:u32{=0,1}"
#define M4_ "0x18e0:u32{=0x005fa138}, 0x19d4:nptr[16]:com=IDirect3DVertexBuffer8, 0x19dc:nptr[0x58]:{0x50:u32{=0}}, 0x1908:i32[0..3], 0x1928:u32{=0,2,10}, 0x192c:u32{=0,2,10}, 0x1964:f32{=0,10.5,-3.0,100.0}, 0x1968:f32{=0,7.25,50.0}, 0x196c:f32{=1.0,20.0}, 0x1970:f32{=1.0,30.0}, 0x197a:u8{=0,1}, 0x1980:u32{=0}, 0x1984:u32{=0}, 0x19a8:u32{=0}, 0x1a18:u32[0..3], 0x1a20:u32{=0,0x10000,1}, 0x1a30:" VB_ ", 0x1a34:" VB_ ", 0x1a3c:u8{=0,1}, 0x1a44:f32, 0x1a50:u32{=0}, 0x1a58:i32[0..3], 0x1a64:f32{=1.0,0.5}, 0x1a6c:i32{=1}, 0x1a70:i32[0..3], 0x1a74:i32[0..3], 0x1a9c:f32, 0x1eac:nptr[0x5d0]:bytes, 0x1eb4:u32{=0,1}"
#define OWN_ "0x728:nptr[0x5e0]:bytes, 0xd08:nptr[0x5e0]:bytes, 0x12e8:nptr[0x5e0]:bytes, 0x18c8:nptr[0x5e0]:bytes, 0x1ea8:nptr[0x5e0]:bytes, 0x74:u32,0x78:u32, 0x84:f32{=0,10.5,-3.0,100.0}, 0x88:f32{=0,7.25,50.0,0.1}, 0x8c:f32{=1.0,200.0}, 0x90:f32{=1.0,30.0}, 0x1f1c:i32[0..3], 0x1f20:i32{=1,2}, 0x1f48:i32[0..3]"
#define FONT_ "ptr[0x21520]:{0x21480:f32{=1.0,2.0}, 0x21490:u8{=0x46}, 0x21491:u8{=0x6f}, 0x21492:u8{=0x6e}, 0x21493:u8{=0x74}, 0x21494:u8{=0x73}, 0x21495:u8{=0x5c}, 0x21496:u8{=0x30}, 0x21497:u8{=0x2e}, 0x21498:u8{=0x67}, 0x21499:u8{=0x70}, 0x2149a:u8{=0x66}, 0x2149b:u8{=0}, 0x21510:u32[0..9], 0x21514:u32{=0}}"
#define NAME_ "ptr[0x90]:{0x80:ptr[16]:u8{=0}, 0x84:ptr[8]:{0:i32{=0}, 4:u32{=0}}, 0x88:u32{=0}}"
#define TEXT_ "ptr[0x10c]:{0:u32{=1}, 4:ptr[16]:u8{=0}, 0x108:u32{=0}}"
GP4_IMPL(0x005d5db0, FUN_005d5db0, "thiscall(ptr[0x1f50]:{*bytes, " M0_ ", " M1_ ", " M2_ ", " M3_ ", " M4_ ", " OWN_ "}) -> void; globals=layout=fontmgr_00b2ec28+fontstyles_00b36ab8+d3ddev_00b2e808; comfail=off; gfields={0x00b3d52c*4/4:nptr[0x5d0]:bytes, 0x00b47664:u32{=0}, 0x00b47668:u32{=0,7}, 0x00b4766c:f32{=0,2.5}, 0x00b47630:i32{=1,2}, 0x009ed5cd:u8{=0,1}, 0x00b47650:u32{=0,1}, 0x00b308e0*4/4:u32{=0}, 0x00b36b0c*4/4:u32{=0}, 0x009ed5bc:i32{=480,600,7}, 0x009ed5b8:i32{=640,800,7}}")
