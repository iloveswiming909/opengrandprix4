#include <gp4/gp4.h>

#pragma pack(push, 1)
struct MeshObjectState {  // 0x14 bytes
    uint32_t Flags00;
    uint8_t Unknown04[0x10];
};
struct MeshObjectTable {
    MeshObjectState* States00;
};
struct MeshObjectRef {
    uint8_t Unknown00[8];
    MeshObjectTable* Table08;
    int32_t Index0C;
};
#pragma pack(pop)

// Tests bit 4 of the object's state flags.
// FUNCTION: GP4 0x004b1390
uint32_t __fastcall FUN_004b1390(MeshObjectRef* self, void* /*edx*/) {
    return (self->Table08->States00[self->Index0C].Flags00 >> 4) & 1;
}
GP4_IMPL(0x004b1390, FUN_004b1390, "thiscall(ptr[0x10]:{*bytes, 8:ptr[0x10]:{0:ptr[0xa0]:bytes}, 0xc:i32[0..7]}) -> u32")
