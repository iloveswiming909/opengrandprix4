#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_0045b660_Box {
    uint32_t Unknown00;
    float Radius04;
    float CentreX08;
    float CentreY0c;
    float CentreZ10;
    float MinX14;
    float MinY18;
    float MinZ1c;
    float MaxX20;
    float MaxY24;
    float MaxZ28;
    uint8_t Unknown2c[0x10];
};
struct Unknown_0045b660_Table { uint8_t Unknown00[4]; Unknown_0045b660_Box* Boxes04; };
struct Unknown_0045b660 { uint8_t Unknown00[8]; Unknown_0045b660_Table* Table08; int32_t Index0c; };
#pragma pack(pop)

#define DAT_005f0424 GP4_GLOBAL(float, 0x005f0424)
#define DAT_005f0570 GP4_GLOBAL(float, 0x005f0570)

// Sets the centre of box `Index0c` from its minimum and maximum corners, and its radius from
// the largest half extent; an empty box (minimum x still FLT_MAX) gets zeroes.
// FUNCTION: GP4 0x0045b660
void __fastcall FUN_0045b660(Unknown_0045b660* self, void* /*edx*/) {
    using namespace gp4::x87;
    Unknown_0045b660_Box* box = &self->Table08->Boxes04[self->Index0c];
    if (*(uint32_t*)&box->MinX14 == 0x7f7fffff) {
        float zero[3] = { 0.0f, 0.0f, 0.0f };
        box->CentreX08 = zero[0];
        box->CentreY0c = zero[1];
        box->CentreZ10 = zero[2];
        self->Table08->Boxes04[self->Index0c].Radius04 = 0.0f;
        return;
    }
    float centreX = narrow_f32((ext_f32(box->MinX14) + ext_f32(box->MaxX20)) * ext_f32(DAT_005f0424));
    float centreZ = narrow_f32((ext_f32(box->MinZ1c) + ext_f32(box->MaxZ28)) * ext_f32(DAT_005f0424));
    float centreY = narrow_f32((ext_f32(box->MinY18) + ext_f32(box->MaxY24)) * ext_f32(DAT_005f0424));
    float halfX = narrow_f32(ext_f32(box->MaxX20) - ext_f32(centreX));
    Ext halfY = ext_f32(box->MaxY24) - ext_f32(centreY);
    float halfZ = narrow_f32(ext_f32(box->MaxZ28) - ext_f32(centreZ));

    Ext largest = (fcom(halfY, ext_f32(halfZ)) & 0x4100) ? ext_f32(halfZ) : halfY;
    if (!(fcom(ext_f32(halfX), largest) & 0x4100))
        largest = ext_f32(halfX);
    else if (fcom(halfY, ext_f32(halfZ)) & 0x4100)
        largest = ext_f32(halfZ);
    else
        largest = halfY;

    box->CentreX08 = centreX;
    box->CentreY0c = centreY;
    box->CentreZ10 = centreZ;
    self->Table08->Boxes04[self->Index0c].Radius04 =
        narrow_f32(fsqrt(largest * largest * ext_f32(DAT_005f0570)));
}
GP4_IMPL(0x0045b660, FUN_0045b660, "thiscall(ptr[0x10]:{8:ptr[0x10]:{4:ptr[0x100]:{0*60/4:f32{=-7.5,-2.0,0.0,0.5,1.0,3.0,7.25,100.125,1073741824.0,0.0009765625}, 0x14*4/0x3c:u32{=0x7f7fffff,0x3f800000,0xc0400000,0x42c80000,0x3f000001,0x4e800000,0}}}, 0xc:i32[0..3]}) -> void")
