#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005b3d30 { void** Vtable; uint8_t Unknown04[0x190]; uint8_t Flag194; uint8_t Flag195; uint8_t Unknown196[0x6a]; };
#pragma pack(pop)

// FUNCTION: GP4 0x005b3d30
int __fastcall FUN_005b3d30(Unknown_005b3d30* self, void* /*edx*/) {
    self->Flag194 = 0;
    self->Flag195 = 0;
    typedef void(__fastcall* Fn)(Unknown_005b3d30*, void*);
    ((Fn)self->Vtable[0xb4 / 4])(self, nullptr);
    return 0;
}
GP4_IMPL(0x005b3d30, FUN_005b3d30, "thiscall(ptr[0x200]:{0:ptr[0x100]:{0xb4:u32{=0x005b3d50}}}) -> i32")
