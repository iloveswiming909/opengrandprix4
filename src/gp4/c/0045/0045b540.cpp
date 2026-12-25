#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_0045b540_Record {
    uint8_t Unknown00[0x14];
    float Min14[3];
    float Max20[3];
    uint8_t Unknown2c[0x10];
};
struct Unknown_0045b540_Table { uint8_t Unknown00[4]; Unknown_0045b540_Record* Records04; };
struct Unknown_0045b540 { uint8_t Unknown00[8]; Unknown_0045b540_Table* Table08; int32_t Index0c; };
#pragma pack(pop)

// Widens the min/max triples of record `Index0c` (stride 0x3c) to include the point (x, y, z).
// FUNCTION: GP4 0x0045b540
void __fastcall FUN_0045b540(Unknown_0045b540* self, void* /*edx*/, float x, float y, float z) {
    float* f = &self->Table08->Records04[self->Index0c].Min14[0];
    *f = *f < x ? *f : x;
    f = &self->Table08->Records04[self->Index0c].Min14[1];
    *f = *f < y ? *f : y;
    f = &self->Table08->Records04[self->Index0c].Min14[2];
    *f = *f < z ? *f : z;
    f = &self->Table08->Records04[self->Index0c].Max20[0];
    *f = *f > x ? *f : x;
    f = &self->Table08->Records04[self->Index0c].Max20[1];
    *f = *f > y ? *f : y;
    f = &self->Table08->Records04[self->Index0c].Max20[2];
    *f = *f > z ? *f : z;
}
GP4_IMPL(0x0045b540, FUN_0045b540, "thiscall(ptr[0x10]:{8:ptr[0x10]:{4:ptr[0x200]:f32{=-2.0,-1.0,0.0,1.0,2.0}}, 0xc:i32[0..7]}, f32{=-2.0,-1.0,0.0,1.0,2.0}, f32{=-2.0,-1.0,0.0,1.0,2.0}, f32{=-2.0,-1.0,0.0,1.0,2.0}) -> void")
