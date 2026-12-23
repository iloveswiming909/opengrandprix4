#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_0045b4c0_Record {
    uint8_t Unknown00[0x14];
    uint32_t Min14[3];
    uint32_t Max20[3];
    uint8_t Unknown2c[0x10];
};
struct Unknown_0045b4c0_Table { uint8_t Unknown00[4]; Unknown_0045b4c0_Record* Records04; };
struct Unknown_0045b4c0 { uint8_t Unknown00[8]; Unknown_0045b4c0_Table* Table08; int32_t Index0c; };
#pragma pack(pop)

// Resets the min/max triples of record `Index0c` (stride 0x3c) to +FLT_MAX / -FLT_MAX.
// FUNCTION: GP4 0x0045b4c0
void __fastcall FUN_0045b4c0(Unknown_0045b4c0* self, void* /*edx*/) {
    self->Table08->Records04[self->Index0c].Min14[0] = 0x7f7fffff;
    self->Table08->Records04[self->Index0c].Min14[1] = 0x7f7fffff;
    self->Table08->Records04[self->Index0c].Min14[2] = 0x7f7fffff;
    self->Table08->Records04[self->Index0c].Max20[0] = 0xff7fffff;
    self->Table08->Records04[self->Index0c].Max20[1] = 0xff7fffff;
    self->Table08->Records04[self->Index0c].Max20[2] = 0xff7fffff;
}
GP4_IMPL(0x0045b4c0, FUN_0045b4c0, "thiscall(ptr[0x10]:{8:ptr[0x10]:{4:ptr[0x200]:bytes}, 0xc:i32[0..7]}) -> void")
