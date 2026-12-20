#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00457f10 {
    uint8_t Unknown00[0x1c0];
    uint8_t* Records1c0;   // 0x94-byte records start at +0x4c
    uint8_t Unknown1c4[0x34];
    uint8_t UseFixed1f8;
    uint8_t Unknown1f9[3];
    int32_t Fixed1fc;
};
#pragma pack(pop)

// Runs MeshUpdateTransforms(-1, 0), then returns the address of a 0x94-byte record inside the
// block at +0x1c0 (offset 0x4c): record `index`, or the record at +0x1fc when the flag at +0x1f8 is set.
// FUNCTION: GP4 0x00457f10
uint8_t* __fastcall FUN_00457f10(Unknown_00457f10* self, void* /*edx*/, int32_t index) {
    gp4::thiscall_<0x00457e70, int32_t>(self, -1, 0);
    const int32_t i = self->UseFixed1f8 ? self->Fixed1fc : index;
    return self->Records1c0 + 0x4c + i * 0x94;
}
GP4_IMPL(0x00457f10, FUN_00457f10, "thiscall(ptr[0x200]:bytes, i32[0..7]) -> u32")
