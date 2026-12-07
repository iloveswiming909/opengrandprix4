#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005c7af0 { uint8_t Unknown00[4]; void** Target04; };
#pragma pack(pop)

// Calls 0x005c7960 on the sub-object at +8, then calls virtual slot +0x28 of the object at +4 with
// (obj, 0x14, 0, &local(-1), 0), eax holding the vptr on entry, and returns its eax.
// FUNCTION: GP4 0x005c7af0
int32_t __fastcall FUN_005c7af0(Unknown_005c7af0* self, void* /*edx*/) {
    int32_t local;
    gp4::thiscall_<0x005c7960, void>((uint8_t*)self + 8);
    void** obj = self->Target04;
    local = -1;
    void** vptr = (void**)obj[0];
    gp4::Regs c = {};
    c.eax = (uint32_t)vptr;
    const uint32_t args[5] = {(uint32_t)obj, 0x14, 0, (uint32_t)&local, 0};
    gp4::call_regs_stdcall((uint32_t)vptr[0x28 / 4], c, args);
    return (int32_t)c.eax;
}
GP4_IMPL(0x005c7af0, FUN_005c7af0, "thiscall(ptr[0x40]:{4:ptr[0x40]:{0:ptr[0x40]:{0x28:u32{=0x00448f80}}}}) -> i32")
