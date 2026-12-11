#include <gp4/gp4.h>
#include <gp4/types/Class_005fa958.h>

// Slot 7 of Class_005fa958: runs 0x005cd720 on the members at +0xe0 and +0x120, then calls
// virtual slot +0x1c of the embedded objects at +0x160 and +0x740.
// FUNCTION: GP4 0x005d6560
void __fastcall FUN_005d6560(Class_005fa958* self, void* /*edx*/) {
    gp4::thiscall_<0x005cd720, void>(&self->member_0e0);
    gp4::thiscall_<0x005cd720, void>(&self->member_120);
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    void* a = base + 0x160;
    void* b = base + 0x740;
    typedef void(__fastcall* Slot)(void*, void*);
    (*reinterpret_cast<Slot**>(a))[7](a, 0);
    (*reinterpret_cast<Slot**>(b))[7](b, 0);
}
GP4_IMPL(0x005d6560, FUN_005d6560, "thiscall(ptr[0x800]:{0xe0*4/4:nptr[0x20]:{0*4/4:ptr[0x20]:{8:u32{=0x0046b3c0}}}, 0x120*4/4:nptr[0x20]:{0*4/4:ptr[0x20]:{8:u32{=0x0046b3c0}}}, 0x160*4/4:ptr[0x40]:{0x1c:u32{=0x005cb680}}, 0x740*4/4:ptr[0x40]:{0x1c:u32{=0x005cb680}}}) -> void; globals=layout=d3ddev_00b2e808; comfail=off; gfields={0x00b2e5b4:u32{=0}}")
