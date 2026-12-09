#include <gp4/gp4.h>

struct Releasable { void** vtbl; };
struct Unknown_00450e90 {
    uint8_t Unknown00[0x2c];
    Releasable** Items2c;
    uint8_t Unknown30[8];
    int32_t Current38;
};

// v2: real vtable. Releases the object stored in slot `index` of the table at +0x2c (virtual call +8 with argument 1,
// the deleting destructor), clears the slot, and makes `index` the current one at +0x38.
// FUNCTION: GP4 0x00450e90
void __fastcall FUN_00450e90(Unknown_00450e90* self, void* /*edx*/, int index) {
    Releasable* item = self->Items2c[index];
    if (item != nullptr) {
        typedef void(__thiscall * Fn)(Releasable*, int);
        ((Fn)item->vtbl[2])(item, 1);
        self->Items2c[index] = nullptr;
    }
    self->Current38 = index;
}
GP4_IMPL(0x00450e90, FUN_00450e90, "thiscall(ptr[0x40]:{0x2c:ptr[0x40]:{0*8/4:nptr[0x40]:{0:u32{=0x005f0d14}, 4:ptr[0x20]:{0:u32{=0x005f0d14}}}}}, i32[0..7]) -> void")
