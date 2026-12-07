#include <gp4/gp4.h>

// Releases the object pointed to by *self: runs 0x005c41a0 on it, then 0x005c4150 and the deallocator
// 0x00446a60 (cdecl, 1 arg), then clears *self.
// FUNCTION: GP4 0x005c47c0
void __fastcall FUN_005c47c0(void** self, void* /*edx*/) {
    void* obj = *self;
    if (obj == nullptr) {
        return;
    }
    gp4::thiscall_<0x005c41a0, void>(obj);
    void* again = *self;
    if (again != nullptr) {
        gp4::thiscall_<0x005c4150, void>(again);
        gp4::cdecl_<0x00446a60, void>(again);
    }
    *self = nullptr;
}
GP4_IMPL(0x005c47c0, FUN_005c47c0, "thiscall(ptr[0x100]:{0*4/4:nptr[0x80]:{8:u32{=0}}}) -> void; globals=layout=d3ddev_00b2e808; comfail=off")
