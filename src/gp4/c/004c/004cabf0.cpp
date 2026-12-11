#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004cabf0 {
    uint8_t Unknown00[4];
    void* Child04;
};
#pragma pack(pop)

// Runs the empty routine 0x005ae990, then tail-calls 0x004d6c60 on the object at +4 and returns its result.
// FUNCTION: GP4 0x004cabf0
int __fastcall FUN_004cabf0(Unknown_004cabf0* self, void* /*edx*/) {
    gp4::cdecl_<0x005ae990, void>();
    return gp4::thiscall_<0x004d6c60, int>(self->Child04);
}
GP4_IMPL(0x004cabf0, FUN_004cabf0, "thiscall(ptr[0x20]:{4:ptr[0x268]:{0:ptr[0x40]:{0xc:u32{=0x0046b3c0}}, 0x24c:u32{=0}}}) -> i32")
