#include <gp4/gp4.h>
#include <string.h>

#pragma pack(push, 1)
struct Unknown_005b7920 {
    uint8_t Unknown00[0x694];
    uint32_t Buffer694[0x800];
    uint8_t Unknown2694[0x26cc - 0x2694];
    void* Object26cc;
};
#pragma pack(pop)

// Clears the 0x800-dword buffer at +0x694, lets the object at +0x26cc (when set) fill it through 0x005c2360 and
// returns the buffer.
// FUNCTION: GP4 0x005b7920
uint32_t* __fastcall FUN_005b7920(Unknown_005b7920* self) {
    memset(self->Buffer694, 0, sizeof(self->Buffer694));
    if (self->Object26cc != nullptr) {
        gp4::thiscall_<0x005c2360, uint32_t*>(self->Object26cc, self->Buffer694);
    }
    return self->Buffer694;
}
GP4_IMPL(0x005b7920, FUN_005b7920, "thiscall(ptr[0x26d0]:{*bytes, 0x26cc:nptr[0x40]:{0xc:u32{=0}, 0x18:u32{=0}}}) -> u32")
