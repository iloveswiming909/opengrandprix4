#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa958.h>

#define DAT_005fa0d0 GP4_GLOBAL(float, 0x005fa0d0)
#define DAT_009ed5b8 GP4_GLOBAL(int32_t, 0x009ed5b8)
#define DAT_009ed5bc GP4_GLOBAL(int32_t, 0x009ed5bc)
#define DAT_00b471c4 GP4_GLOBAL(void*, 0x00b471c4)

static __forceinline uint32_t Bits_005d5a40(const float& f) {
    return *reinterpret_cast<const uint32_t*>(&f);
}

// Vtable slot 17 of Class_005fa958: re-lays the gadget out. Sets the margins at +0x1f34/+0x1f38 from the
// pixel size at +0x1f40, rebuilds the two image members (0x005cd2c0, 0x005cd6f0), draws the text member
// at +0x160 and its four offset copies in black (0x005bd760), takes the range and value from record
// +0x1f50 of the table at 0x00b471c4 and returns what 0x005ced80 leaves in st0.
// FUNCTION: GP4 0x005d5a40
double __fastcall FUN_005d5a40(Class_005fa958* self, void* /*edx*/) {
    using namespace gp4::x87;
    {
        Ext size = ext_i32(GP4_FIELD(int32_t, self, 0x1f40));
        GP4_FIELD(float, self, 0x1f34) = narrow_f32(size / ext_i32(DAT_009ed5b8));
        GP4_FIELD(float, self, 0x1f38) = narrow_f32(size / ext_i32(DAT_009ed5bc));
    }
    gp4::thiscall_<0x005d6690, void>(self);  // Gadget_UpdateLayoutRect

    void* image = &self->member_0e0;
    gp4::thiscall_<0x005cd2c0, int32_t>(image, 0, Bits_005d5a40(self->field_84), Bits_005d5a40(self->field_88),
                                        Bits_005d5a40(self->field_8c), Bits_005d5a40(self->field_90),
                                        self->field_74[2], self->field_1ee8, self->field_1ef0, 1, 1);
    gp4::thiscall_<0x005cd6f0, void>(image, self->field_1ef0);

    image = &self->member_120;
    gp4::thiscall_<0x005cd2c0, int32_t>(image, 0, GP4_FIELD(uint32_t, self, 0x1f24),
                                        GP4_FIELD(uint32_t, self, 0x1f28), GP4_FIELD(uint32_t, self, 0x1f2c),
                                        GP4_FIELD(uint32_t, self, 0x1f30), self->field_74[3], self->field_1eec,
                                        self->field_1ef4, 1, 1);
    gp4::thiscall_<0x005cd6f0, void>(image, self->field_1ef4);

    gp4::thiscall_<0x005bd760, int32_t>(
        &self->member_160[0], 0, 0, Bits_005d5a40(self->field_84), Bits_005d5a40(self->field_88),
        Bits_005d5a40(self->field_8c), Bits_005d5a40(self->field_90), GP4_FIELD(uint32_t, self, 0x1f20),
        GP4_FIELD(uint32_t, self, 0x1f1c), GP4_FIELD(uint32_t, self, 0x1f48), self->field_74[0],
        self->field_74[1], self->field_74[1], 0x22, 0, 0, 2, 0);

    float x;
    float y;
    y = narrow_f32(ext_f32(DAT_005fa0d0) / ext_i32(DAT_009ed5bc) + ext_f32(self->field_88));
    x = narrow_f32(ext_f32(DAT_005fa0d0) / ext_i32(DAT_009ed5b8) + ext_f32(self->field_84));
    gp4::thiscall_<0x005bd760, int32_t>(
        &self->member_160[1], 0, 0, x, y, Bits_005d5a40(self->field_8c), Bits_005d5a40(self->field_90),
        GP4_FIELD(uint32_t, self, 0x1f20), GP4_FIELD(uint32_t, self, 0x1f1c), GP4_FIELD(uint32_t, self, 0x1f48),
        0xff000000u, 0xff000000u, 0xff000000u, 0x22, 0, 0, 2, 0);

    y = narrow_f32(ext_f32(self->field_88) - ext_f32(DAT_005fa0d0) / ext_i32(DAT_009ed5bc));
    x = narrow_f32(ext_f32(self->field_84) - ext_f32(DAT_005fa0d0) / ext_i32(DAT_009ed5b8));
    gp4::thiscall_<0x005bd760, int32_t>(
        &self->member_160[2], 0, 0, x, y, Bits_005d5a40(self->field_8c), Bits_005d5a40(self->field_90),
        GP4_FIELD(uint32_t, self, 0x1f20), GP4_FIELD(uint32_t, self, 0x1f1c), GP4_FIELD(uint32_t, self, 0x1f48),
        0xff000000u, 0xff000000u, 0xff000000u, 0x22, 0, 0, 2, 0);

    y = narrow_f32(ext_f32(DAT_005fa0d0) / ext_i32(DAT_009ed5bc) + ext_f32(self->field_88));
    x = narrow_f32(ext_f32(self->field_84) - ext_f32(DAT_005fa0d0) / ext_i32(DAT_009ed5b8));
    gp4::thiscall_<0x005bd760, int32_t>(
        &self->member_160[3], 0, 0, x, y, Bits_005d5a40(self->field_8c), Bits_005d5a40(self->field_90),
        GP4_FIELD(uint32_t, self, 0x1f20), GP4_FIELD(uint32_t, self, 0x1f1c), GP4_FIELD(uint32_t, self, 0x1f48),
        0xff000000u, 0xff000000u, 0xff000000u, 0x22, 0, 0, 2, 0);

    y = narrow_f32(ext_f32(self->field_88) - ext_f32(DAT_005fa0d0) / ext_i32(DAT_009ed5bc));
    x = narrow_f32(ext_f32(DAT_005fa0d0) / ext_i32(DAT_009ed5b8) + ext_f32(self->field_84));
    gp4::thiscall_<0x005bd760, int32_t>(
        &self->member_160[4], 0, 0, x, y, Bits_005d5a40(self->field_8c), Bits_005d5a40(self->field_90),
        GP4_FIELD(uint32_t, self, 0x1f20), GP4_FIELD(uint32_t, self, 0x1f1c), GP4_FIELD(uint32_t, self, 0x1f48),
        0xff000000u, 0xff000000u, 0xff000000u, 0x22, 0, 0, 2, 0);

    const int32_t* record = reinterpret_cast<const int32_t*>(
        gp4::thiscall_<0x005bcd00, int32_t>(DAT_00b471c4, GP4_FIELD(uint32_t, self, 0x1f50)));
    if (record != 0) {
        if (record[1] == 1) {
            gp4::thiscall_<0x005d6c10, void>(self, record[7] - record[6]);  // Gadget_SetMaxValue
            gp4::thiscall_<0x005d6aa0, void>(self, record[8] - record[6]);  // Gadget_SetValueClamped
            return gp4::thiscall_<0x005ced80, double>(self);
        }
        gp4::thiscall_<0x005d6c10, void>(self, record[8] - record[7]);
        gp4::thiscall_<0x005d6aa0, void>(self, record[9] - record[7]);
    }
    return gp4::thiscall_<0x005ced80, double>(self);
}
#define M0_ "0x160:u32{=0x005fa138}, 0x1fa:u8{=0,1}, 0x1a8:u32{=0,2,10}, 0x1ac:u32{=0,2,10}, 0x200:u32{=0}, 0x204:u32{=0}, 0x228:u32{=0}, 0x1e4:f32{=0,10.5,-3.0,100.0}, 0x1e8:f32{=0,7.25,50.0}, 0x1ec:f32{=1.0,20.0}, 0x1f0:f32{=1.0,30.0}, 0x254:nptr[16]:com=IDirect3DVertexBuffer8, 0x25c:u32{=0}, 0x298:ptr[0x21490]:{0x21480:f32{=1.0,2.0}}, 0x2a0:u32{=0,1,2,0x10000,0x10001}, 0x2bc:u8{=0,1}, 0x2c4:f32, 0x2e4:f32{=1.0,0.5}, 0x2ec:i32{=1}, 0x2f0:i32[0..3], 0x2f4:i32[0..3], 0x2f8:u8{=0,1}, 0x31c:f32, 0x728:nptr[0x100]:bytes, 0x72c:u32{=0,0,1}, 0x734:u32{=0,1}"
#define M1_ "0x740:u32{=0x005fa138}, 0x7da:u8{=0,1}, 0x788:u32{=0,2,10}, 0x78c:u32{=0,2,10}, 0x7e0:u32{=0}, 0x7e4:u32{=0}, 0x808:u32{=0}, 0x7c4:f32{=0,10.5,-3.0,100.0}, 0x7c8:f32{=0,7.25,50.0}, 0x7cc:f32{=1.0,20.0}, 0x7d0:f32{=1.0,30.0}, 0x834:nptr[16]:com=IDirect3DVertexBuffer8, 0x83c:u32{=0}, 0x878:ptr[0x21490]:{0x21480:f32{=1.0,2.0}}, 0x880:u32{=0,1,2,0x10000,0x10001}, 0x89c:u8{=0,1}, 0x8a4:f32, 0x8c4:f32{=1.0,0.5}, 0x8cc:i32{=1}, 0x8d0:i32[0..3], 0x8d4:i32[0..3], 0x8d8:u8{=0,1}, 0x8fc:f32, 0xd08:nptr[0x100]:bytes, 0xd0c:u32{=0,0,1}, 0xd14:u32{=0,1}"
#define M2_ "0xd20:u32{=0x005fa138}, 0xdba:u8{=0,1}, 0xd68:u32{=0,2,10}, 0xd6c:u32{=0,2,10}, 0xdc0:u32{=0}, 0xdc4:u32{=0}, 0xde8:u32{=0}, 0xda4:f32{=0,10.5,-3.0,100.0}, 0xda8:f32{=0,7.25,50.0}, 0xdac:f32{=1.0,20.0}, 0xdb0:f32{=1.0,30.0}, 0xe14:nptr[16]:com=IDirect3DVertexBuffer8, 0xe1c:u32{=0}, 0xe58:ptr[0x21490]:{0x21480:f32{=1.0,2.0}}, 0xe60:u32{=0,1,2,0x10000,0x10001}, 0xe7c:u8{=0,1}, 0xe84:f32, 0xea4:f32{=1.0,0.5}, 0xeac:i32{=1}, 0xeb0:i32[0..3], 0xeb4:i32[0..3], 0xeb8:u8{=0,1}, 0xedc:f32, 0x12e8:nptr[0x100]:bytes, 0x12ec:u32{=0,0,1}, 0x12f4:u32{=0,1}"
#define M3_ "0x1300:u32{=0x005fa138}, 0x139a:u8{=0,1}, 0x1348:u32{=0,2,10}, 0x134c:u32{=0,2,10}, 0x13a0:u32{=0}, 0x13a4:u32{=0}, 0x13c8:u32{=0}, 0x1384:f32{=0,10.5,-3.0,100.0}, 0x1388:f32{=0,7.25,50.0}, 0x138c:f32{=1.0,20.0}, 0x1390:f32{=1.0,30.0}, 0x13f4:nptr[16]:com=IDirect3DVertexBuffer8, 0x13fc:u32{=0}, 0x1438:ptr[0x21490]:{0x21480:f32{=1.0,2.0}}, 0x1440:u32{=0,1,2,0x10000,0x10001}, 0x145c:u8{=0,1}, 0x1464:f32, 0x1484:f32{=1.0,0.5}, 0x148c:i32{=1}, 0x1490:i32[0..3], 0x1494:i32[0..3], 0x1498:u8{=0,1}, 0x14bc:f32, 0x18c8:nptr[0x100]:bytes, 0x18cc:u32{=0,0,1}, 0x18d4:u32{=0,1}"
#define M4_ "0x18e0:u32{=0x005fa138}, 0x197a:u8{=0,1}, 0x1928:u32{=0,2,10}, 0x192c:u32{=0,2,10}, 0x1980:u32{=0}, 0x1984:u32{=0}, 0x19a8:u32{=0}, 0x1964:f32{=0,10.5,-3.0,100.0}, 0x1968:f32{=0,7.25,50.0}, 0x196c:f32{=1.0,20.0}, 0x1970:f32{=1.0,30.0}, 0x19d4:nptr[16]:com=IDirect3DVertexBuffer8, 0x19dc:u32{=0}, 0x1a18:ptr[0x21490]:{0x21480:f32{=1.0,2.0}}, 0x1a20:u32{=0,1,2,0x10000,0x10001}, 0x1a3c:u8{=0,1}, 0x1a44:f32, 0x1a64:f32{=1.0,0.5}, 0x1a6c:i32{=1}, 0x1a70:i32[0..3], 0x1a74:i32[0..3], 0x1a78:u8{=0,1}, 0x1a9c:f32, 0x1ea8:nptr[0x100]:bytes, 0x1eac:u32{=0,0,1}, 0x1eb4:u32{=0,1}"
#define IMG_ "0xe0*4/4:nptr[16]:com=IDirect3DVertexBuffer8, 0x108:i32{=0}, 0x120*4/4:nptr[16]:com=IDirect3DVertexBuffer8, 0x148:i32{=0}"
#define S_ "0x48:u32{=0,2,10}, 0x4c:u32{=0,2,10}, 0x9a:u8{=0,1}, 0xa0:u32{=0}, 0xa4:u32{=0}, 0xc8:u32{=0}, 0x74:u32, 0x78:u32, 0x7c:u32{=0,0xff000000,0xffffffff}, 0x80:u32{=0,0xff000000,0xffffffff}, 0x84:f32{=0,10.5,-3.0,100.0}, 0x88:f32{=0,7.25,50.0}, 0x8c:f32{=1.0,20.0}, 0x90:f32{=1.0,30.0}, 0x1ed4:i32{=0,1}, 0x1ee8:u32{=0}, 0x1eec:u32{=0}, 0x1ef0:i32{=0,1}, 0x1ef4:i32{=0,1}, 0x1f1c:f32{=0.25,1.0,4.0}, 0x1f20:i32{=1,2}, 0x1f3c:f32[-4..4], 0x1f40:i32[0..40], 0x1f44:i32[0..100], 0x1f48:i32[0..3], 0x1f50:i32[0..7]"
GP4_IMPL(0x005d5a40, FUN_005d5a40,
    "thiscall(ptr[0x1f60]:{" IMG_ ", " S_ ", " M0_ ", " M1_ ", " M2_ ", " M3_ ", " M4_ "}) -> f64; "
    "globals=layout=fontmgr_00b2ec28+fontstyles_00b36ab8+d3ddev_00b2e808; comfail=off; "
    "gfields={0x00b47664:u32{=0}, 0x00b47668:u32{=0,7}, 0x00b4766c:f32{=0,2.5}, 0x00b47630:i32{=1,2}, 0x00b36b0c*4/4:u32{=0}, 0x009ed5d0:ptr[16]:u8{=0}, 0x009ed5b8:i32{=480,600}, 0x009ed5bc:i32{=480,600}, 0x00b2e5b4:u32{=0}, 0x00b2e7c0:ptr[0x1700]+0x80:bytes, 0x00b471c4:ptr[0x40]:{0x10*8/4:nptr[0x40]:{4:u32{=0,1}, 0x18:i32[0..5], 0x1c:i32[5..10], 0x20:i32[10..20], 0x24:i32[20..40]}}}")
