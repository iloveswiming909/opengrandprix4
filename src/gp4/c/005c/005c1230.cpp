#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005c1230 {
    uint8_t Unknown00[0x10];
    int32_t Field10;
};
#pragma pack(pop)

// When the active-slot index DAT_00b47654 is non-zero and this->Field10 is zero, hands the slot's object
// (table at 0x00b3d52c, indexed by the active slot) to FUN_005d3190 (a tail jump in the original).
// The slot object is pinned to the short path of that callee (byte +0xe0 = 0) in the spec: strengthen.
// FUNCTION: GP4 0x005c1230
void __fastcall FUN_005c1230(Unknown_005c1230* self, void* /*edx*/) {
    uint32_t slot = GP4_GLOBAL(uint32_t, 0x00b47654);
    if (slot == 0 || self->Field10 != 0) {
        return;
    }
    gp4::thiscall_<0x005d3190, void>(GP4_ARRAY(void*, 0x00b3d52c)[slot]);
}
GP4_IMPL(0x005c1230, FUN_005c1230, "thiscall(ptr[0x20]:{0x10:u32{=0,1}}) -> void; gfields={0x00b47654:u32{=0,1}, 0x00b3d530:ptr[0x100]:{0xe0:u8{=0}}}")
