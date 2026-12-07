#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005c3e90 {
    uint8_t Unknown00[0x40];
    const uint8_t* Vptr40;
    uint8_t Unknown44[0x62c - 0x44];
    uint8_t Flag62c;
};
#pragma pack(pop)

typedef int32_t(__fastcall* Method_005c3e90)(void* self, void* /*edx*/);

// NO MATCH v1: the flags after the tail jump into 0x005cd4d0 depend on its stack use; the only caller
// (0x005c4390) ignores eax and flags, so write it as a plain thiscall.
// Dispatches on the byte flag at +0x62c: when set, tail-calls virtual method +8 of the sub-object at +0x40
// (this = object + 0x40); otherwise tail-calls 0x005cd4d0.
// FUNCTION: GP4 0x005c3e90
int32_t __fastcall FUN_005c3e90(Unknown_005c3e90* self, void* /*edx*/) {
    if (self->Flag62c != 0) {
        const Method_005c3e90 method = *reinterpret_cast<const Method_005c3e90*>(self->Vptr40 + 8);
        return method(reinterpret_cast<uint8_t*>(self) + 0x40, nullptr);
    }
    return gp4::thiscall_<0x005cd4d0, int32_t>(self);
}
GP4_IMPL(0x005c3e90, FUN_005c3e90, "thiscall(ptr[0x700]:{0x40:ptr[0x20]:{8:u32{=0x005cb680}}, 0x62c:u8{=0,1}}) -> i32; globals=layout=d3ddev_00b2e808; comfail=off")
