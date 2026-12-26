#include <gp4/gp4.h>

#define DAT_005fa0d0 GP4_GLOBAL(float, 0x005fa0d0)
#define DAT_00b471c4 GP4_GLOBAL(void*, 0x00b471c4)
#define DAT_00b304d4 GP4_ARRAY(uint8_t, 0x00b304d4)
#define DAT_00b2f494 GP4_ARRAY(uint32_t, 0x00b2f494)
#define g_apGuiControlById GP4_ARRAY(void*, 0x00b3d52c)

#pragma pack(push, 1)
struct Unknown_005c60a0 {
    uint8_t Unknown00[0x28];
    uint32_t Value28;
    uint8_t Unknown2c[0x2b4 - 0x2c];
    float Divisor2b4;
    uint8_t Unknown2b8[8];
    float Divisor2c0;
    uint8_t Unknown2c4[0x3b4 - 0x2c4];
    int32_t Control3b4;
    int32_t Control3b8;
    int32_t Id3bc;
    int32_t Id3c0;
};
#pragma pack(pop)

typedef void(__fastcall* SetRate_t)(void* self, void* edx, float value, int flag, int zero);

// Applies DAT_005fa0d0 / divisor to the two objects named by the ids at +0x3bc and +0x3c0 and refreshes their controls.
// FUNCTION: GP4 0x005c60a0
void __cdecl FUN_005c60a0(gp4::Regs* r) {
    Unknown_005c60a0* self = (Unknown_005c60a0*)r->ecx;
    float rate = DAT_005fa0d0 / self->Divisor2b4;
    if (self->Id3bc != 0) {
        gp4::thiscall_<0x005bb230, int>((void*)0x00b36aa0, self->Id3bc);
        void* obj = gp4::thiscall_<0x005bcd00, void*>(DAT_00b471c4, self->Id3bc);
        ((SetRate_t)(*(void***)obj)[5])(obj, 0, rate, 1, 0);
        DAT_00b304d4[self->Id3bc] = 1;
        DAT_00b2f494[self->Id3bc] = self->Value28;
        gp4::Regs c = {};
        c.eax = self->Id3bc;
        c.edx = self->Id3bc;
        c.ecx = 0x00b348f8;
        const uint32_t args[2] = { (uint32_t)self->Id3bc, 1 };
        gp4::call_regs_stdcall(0x005bb130, c, args);
        r->edx = c.edx;
        if (self->Control3b4 != 0) {
            gp4::Regs d = {};
            d.ecx = (uint32_t)g_apGuiControlById[self->Control3b4];
            d.edx = c.edx;
            d.eax = self->Control3b4;
            gp4::call_regs(0x005d5db0, d);
            r->edx = d.edx;
        }
    }
    rate = DAT_005fa0d0 / self->Divisor2c0;
    if (self->Id3c0 != 0) {
        gp4::thiscall_<0x005bb230, int>((void*)0x00b36aa0, self->Id3c0);
        void* obj = gp4::thiscall_<0x005bcd00, void*>(DAT_00b471c4, self->Id3c0);
        ((SetRate_t)(*(void***)obj)[5])(obj, 0, rate, 1, 0);
        DAT_00b304d4[self->Id3c0] = 1;
        DAT_00b2f494[self->Id3c0] = self->Value28;
        gp4::Regs c = {};
        c.eax = self->Id3c0;
        c.edx = self->Id3c0;
        c.ecx = 0x00b348f8;
        const uint32_t args[2] = { (uint32_t)self->Id3c0, 1 };
        gp4::call_regs_stdcall(0x005bb130, c, args);
        r->edx = c.edx;
        int32_t control = self->Control3b8;
        if (control != 0) {
            gp4::Regs d = {};
            d.ecx = (uint32_t)g_apGuiControlById[control];
            d.edx = c.edx;
            d.eax = self->Id3c0;
            gp4::call_regs(0x005d5db0, d);
            r->edx = d.edx;
        }
    }
}
#define OBJ_ "ptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=4,4,5}, 0x20:i32[-1..4], 0x28:ptr[0x20]:u32{=0,1,2,3,4,5,6,7}}"
#define M0_ "0x160:u32{=0x005fa138}, 0x1fa:u8{=0,1}, 0x1a8:u32{=0,2,10}, 0x1ac:u32{=0,2,10}, 0x200:u32{=0}, 0x204:u32{=0}, 0x228:u32{=0}, 0x1e4:f32{=0,10.5,-3.0,100.0}, 0x1e8:f32{=0,7.25,50.0}, 0x1ec:f32{=1.0,20.0}, 0x1f0:f32{=1.0,30.0}, 0x254:nptr[16]:com=IDirect3DVertexBuffer8, 0x25c:u32{=0}, 0x298:ptr[0x21490]:{0x21480:f32{=1.0,2.0}}, 0x2a0:u32{=0,1,2,0x10000,0x10001}, 0x2bc:u8{=0,1}, 0x2c4:f32, 0x2e4:f32{=1.0,0.5}, 0x2ec:i32{=1}, 0x2f0:i32[0..3], 0x2f4:i32[0..3], 0x2f8:u8{=0,1}, 0x31c:f32, 0x728:nptr[0x100]:bytes, 0x72c:u32{=0}, 0x734:u32{=0,1}"
#define M1_ "0x740:u32{=0x005fa138}, 0x7da:u8{=0,1}, 0x788:u32{=0,2,10}, 0x78c:u32{=0,2,10}, 0x7e0:u32{=0}, 0x7e4:u32{=0}, 0x808:u32{=0}, 0x7c4:f32{=0,10.5,-3.0,100.0}, 0x7c8:f32{=0,7.25,50.0}, 0x7cc:f32{=1.0,20.0}, 0x7d0:f32{=1.0,30.0}, 0x834:nptr[16]:com=IDirect3DVertexBuffer8, 0x83c:u32{=0}, 0x878:ptr[0x21490]:{0x21480:f32{=1.0,2.0}}, 0x880:u32{=0,1,2,0x10000,0x10001}, 0x89c:u8{=0,1}, 0x8a4:f32, 0x8c4:f32{=1.0,0.5}, 0x8cc:i32{=1}, 0x8d0:i32[0..3], 0x8d4:i32[0..3], 0x8d8:u8{=0,1}, 0x8fc:f32, 0xd08:nptr[0x100]:bytes, 0xd0c:u32{=0}, 0xd14:u32{=0,1}"
#define M2_ "0xd20:u32{=0x005fa138}, 0xdba:u8{=0,1}, 0xd68:u32{=0,2,10}, 0xd6c:u32{=0,2,10}, 0xdc0:u32{=0}, 0xdc4:u32{=0}, 0xde8:u32{=0}, 0xda4:f32{=0,10.5,-3.0,100.0}, 0xda8:f32{=0,7.25,50.0}, 0xdac:f32{=1.0,20.0}, 0xdb0:f32{=1.0,30.0}, 0xe14:nptr[16]:com=IDirect3DVertexBuffer8, 0xe1c:u32{=0}, 0xe58:ptr[0x21490]:{0x21480:f32{=1.0,2.0}}, 0xe60:u32{=0,1,2,0x10000,0x10001}, 0xe7c:u8{=0,1}, 0xe84:f32, 0xea4:f32{=1.0,0.5}, 0xeac:i32{=1}, 0xeb0:i32[0..3], 0xeb4:i32[0..3], 0xeb8:u8{=0,1}, 0xedc:f32, 0x12e8:nptr[0x100]:bytes, 0x12ec:u32{=0}, 0x12f4:u32{=0,1}"
#define M3_ "0x1300:u32{=0x005fa138}, 0x139a:u8{=0,1}, 0x1348:u32{=0,2,10}, 0x134c:u32{=0,2,10}, 0x13a0:u32{=0}, 0x13a4:u32{=0}, 0x13c8:u32{=0}, 0x1384:f32{=0,10.5,-3.0,100.0}, 0x1388:f32{=0,7.25,50.0}, 0x138c:f32{=1.0,20.0}, 0x1390:f32{=1.0,30.0}, 0x13f4:nptr[16]:com=IDirect3DVertexBuffer8, 0x13fc:u32{=0}, 0x1438:ptr[0x21490]:{0x21480:f32{=1.0,2.0}}, 0x1440:u32{=0,1,2,0x10000,0x10001}, 0x145c:u8{=0,1}, 0x1464:f32, 0x1484:f32{=1.0,0.5}, 0x148c:i32{=1}, 0x1490:i32[0..3], 0x1494:i32[0..3], 0x1498:u8{=0,1}, 0x14bc:f32, 0x18c8:nptr[0x100]:bytes, 0x18cc:u32{=0}, 0x18d4:u32{=0,1}"
#define M4_ "0x18e0:u32{=0x005fa138}, 0x197a:u8{=0,1}, 0x1928:u32{=0,2,10}, 0x192c:u32{=0,2,10}, 0x1980:u32{=0}, 0x1984:u32{=0}, 0x19a8:u32{=0}, 0x1964:f32{=0,10.5,-3.0,100.0}, 0x1968:f32{=0,7.25,50.0}, 0x196c:f32{=1.0,20.0}, 0x1970:f32{=1.0,30.0}, 0x19d4:nptr[16]:com=IDirect3DVertexBuffer8, 0x19dc:u32{=0}, 0x1a18:ptr[0x21490]:{0x21480:f32{=1.0,2.0}}, 0x1a20:u32{=0,1,2,0x10000,0x10001}, 0x1a3c:u8{=0,1}, 0x1a44:f32, 0x1a64:f32{=1.0,0.5}, 0x1a6c:i32{=1}, 0x1a70:i32[0..3], 0x1a74:i32[0..3], 0x1a78:u8{=0,1}, 0x1a9c:f32, 0x1ea8:nptr[0x100]:bytes, 0x1eac:u32{=0}, 0x1eb4:u32{=0,1}"
#define IMG_ "0xe0*4/4:nptr[16]:com=IDirect3DVertexBuffer8, 0x108:i32{=0}, 0x120*4/4:nptr[16]:com=IDirect3DVertexBuffer8, 0x148:i32{=0}"
#define S_ "0x48:u32{=0,2,10}, 0x4c:u32{=0,2,10}, 0x9a:u8{=0,1}, 0xa0:u32{=0}, 0xa4:u32{=0}, 0xc8:u32{=0}, 0x74:u32, 0x78:u32, 0x7c:u32{=0,0xff000000,0xffffffff}, 0x80:u32{=0,0xff000000,0xffffffff}, 0x84:f32{=0,10.5,-3.0,100.0}, 0x88:f32{=0,7.25,50.0}, 0x8c:f32{=1.0,20.0}, 0x90:f32{=1.0,30.0}, 0x1ed4:i32{=0,1}, 0x1ee8:u32{=0}, 0x1eec:u32{=0}, 0x1ef0:i32{=0,1}, 0x1ef4:i32{=0,1}, 0x1f1c:f32{=0.25,1.0,4.0}, 0x1f20:i32{=1,2}, 0x1f3c:f32[-4..4], 0x1f40:i32[0..40], 0x1f44:i32[0..100], 0x1f48:i32[0..3], 0x1f50:i32[0..7]"
#define G_ "ptr[0x1f60]:{" IMG_ ", " S_ ", " M0_ ", " M1_ ", " M2_ ", " M3_ ", " M4_ "}"
GP4_IMPL(0x005c60a0, FUN_005c60a0, "regs(ecx:ptr[0x400]:{0x28:u32[0..100], 0x2b4:f32{=0.25,4.0,3.0,-7.0}, 0x2c0:f32{=0.5,3.0,11.0}, 0x3b4:i32{=0,1,2}, 0x3b8:i32{=0,1,2}, 0x3bc:i32{=0,1,2,0x38}, 0x3c0:i32{=0,3,4,0x37}}, edx:u32) -> (edx); globals=layout=fontmgr_00b2ec28+fontstyles_00b36ab8+d3ddev_00b2e808; comfail=off; gfields={0x00b3d530:" G_ ", 0x00b3d534:" G_ ", 0x00b36aa4:u32{=0}, 0x00b47664:u32{=0}, 0x00b47668:u32{=0,7}, 0x00b4766c:f32{=0,2.5}, 0x00b47630:i32{=1,2}, 0x00b36b0c*4/4:u32{=0}, 0x009ed5d0:ptr[16]:u8{=0}, 0x009ed5b8:i32{=480,600}, 0x009ed5bc:i32{=480,600}, 0x00b2e5b4:u32{=0}, 0x00b2e7c0:ptr[0x1700]+0x80:bytes, 0x00b471c4:ptr[0x100]:{0x10*57/4:" OBJ_ "}}")
