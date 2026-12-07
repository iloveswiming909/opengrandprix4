#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005baeb0 {
    uint8_t Unknown00[8];
    void* Slot08[8];
};
#pragma pack(pop)

// Looks up the pointer in slot `index` of the table at +8 and, when it is not null, forwards
// (a, b) to 0x005bad20 on it; returns 0 when the slot is empty (`ret 0xc`).
// FUNCTION: GP4 0x005baeb0
int32_t __fastcall FUN_005baeb0(Unknown_005baeb0* self, void* /*edx*/, int32_t index, int32_t a, int32_t b) {
    void* list = self->Slot08[index];
    if (list != 0) {
        return gp4::thiscall_<0x005bad20, int32_t>(list, a, b);
    }
    return 0;
}
GP4_IMPL(0x005baeb0, FUN_005baeb0,
         "thiscall(ptr[0x40]:{8*4/4:nptr[0x20]:{0x10:nptr[0x20]:{0:nptr[0x20]:{0:u32{=0}, 8:i32, 0x10:u32{=5,6}}, 8:i32, 0x10:u32{=5,6}}}}, i32[0..7], i32[0..3], i32) -> i32")
