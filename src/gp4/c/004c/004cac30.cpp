#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004cac30 {
    uint8_t Unknown00[4];
    void* Child04;
};
#pragma pack(pop)

// Runs the empty routine 0x005ae990, then tail-calls 0x004d6b60 on the object at +4 and returns its result.
// FUNCTION: GP4 0x004cac30
int __fastcall FUN_004cac30(Unknown_004cac30* self, void* /*edx*/) {
    gp4::cdecl_<0x005ae990, void>();
    return gp4::thiscall_<0x004d6b60, int>(self->Child04);
}
GP4_IMPL(0x004cac30, FUN_004cac30, "thiscall(ptr[0x20]:{4:ptr[0x260]:{0x224:u32{=0}, 0x238:ptr[0x10]:{8:ptr[0x10]:{4:u32{=0}}}, 0x248:u32{=0}}}) -> i32")
