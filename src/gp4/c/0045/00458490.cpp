#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Table_00458490 {
    uint8_t* Flags00;  // 0x14-byte records, bit 0 of the first byte selects the box test
};

struct Link_00458490 {      // 0x34 bytes
    uint8_t Unknown00[8];
    Table_00458490* Table08;
    int32_t Index0c;
    uint8_t Unknown10[0x24];
};

struct Box_00458490 {       // 0x3c bytes
    float Unknown00;
    float Value04;
    float Origin08[3];
    float Extent14[3];
    float Extent20[3];
    uint8_t Unknown2c[0x10];
};

struct Self_00458490 {
    uint8_t Unknown00[0x1b4];
    Link_00458490* Links1b4;
    uint8_t Unknown1b8[4];
    Box_00458490* Boxes1bc;
    uint8_t Unknown1c0[0x38];
    uint8_t UseBox1f8;
    uint8_t Unknown1f9[3];
    int32_t Lod1fc;
};
#pragma pack(pop)

// Returns true when object `index` passes the view frustum test (box or sphere).
// FUNCTION: GP4 0x00458490
void __cdecl FUN_00458490(gp4::Regs* r, void* frustum, int32_t index) {
    Self_00458490* self = reinterpret_cast<Self_00458490*>(r->ecx);
    Link_00458490* links = self->Links1b4;
    if (links == 0 || index == -1) {
        r->eax &= 0xffffff00;  // only al is cleared
        return;
    }
    uint8_t visible = 0;
    int32_t result;
    if (self->UseBox1f8 &&
        (links[self->Lod1fc].Table08->Flags00[links[self->Lod1fc].Index0c * 0x14] & 1)) {
        Box_00458490* box = &self->Boxes1bc[index];
        float upper[3];
        float lower[3];
        upper[0] = box->Extent14[0] + box->Origin08[0];
        upper[1] = box->Origin08[1] + box->Extent14[1];
        upper[2] = box->Origin08[2] + box->Extent14[2];
        lower[0] = box->Origin08[0] + box->Extent20[0];
        lower[1] = box->Origin08[1] + box->Extent20[1];
        lower[2] = box->Origin08[2] + box->Extent20[2];
        result = gp4::cdecl_<0x00446620, int32_t>(frustum, &box->Value04, box->Origin08, upper, lower, 0);
    } else {
        float centre[3];
        gp4::thiscall_<0x0045b260, int32_t>(&links[index], centre, &index);
        result = gp4::cdecl_<0x00446620, int32_t>(frustum, &index, centre, 0, 0, 0);
    }
    if (result == 0) {
        visible = 1;
    }
    // al carries the answer; the upper bits are the callee's, as callers see them.
    r->eax = (result & ~0xff) | visible;
}
GP4_IMPL(0x00458490, FUN_00458490, "regs(eax:u32, ecx:ptr[0x208]:{0x1b4:ptr[0xd8]:{0x4*4/0x34:ptr[0x208]:{0x1b4:ptr[0xd8]:{0x8*4/0x34:ptr[0x10]:{8:ptr[0x260]:f32}, 0xc*4/0x34:i32[0..3]}, 0x1f8:u8{=0,1}, 0x1fc:i32[0..3]}, 0x8*4/0x34:ptr[0x10]:{0:ptr[0x50]:bytes, 4:ptr[0x100]:{*bytes, 0x4*4/0x3c:f32{=0.0,1e-20,1e-6,0.5,-3.0}, 0x8*4/0x3c:f32, 0xc*4/0x3c:f32, 0x10*4/0x3c:f32, 0x38*4/0x3c:u8{=0,1}}, 8:ptr[0x260]:{*bytes, 0x8c*4/0x94:ptr[0x48]:f32, 0x90*4/0x94:u8{=0,1}}}, 0xc*4/0x34:i32[0..3]}, 0x1bc:ptr[0xf8]:f32, 0x1f8:u8{=0,1}, 0x1fc:i32[0..3]}, arg0:ptr[0x100]:{0x0*24/4:f32{=1.0,-1.0,0.5,0.0,-3.0,10.0}, 0x60*24/4:i32[0..7]}, arg1:i32{=0,1,2,3,0xffffffff}) -> (eax); pop=8")
