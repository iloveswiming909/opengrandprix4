#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005bb420 {
    uint8_t Unknown00[4];
    uint8_t* Child04;
};
#pragma pack(pop)

// NO MATCH v7: the original returns whatever eax 0x005cd180 leaves (it never writes eax on some paths; eax
// holds the child pointer on entry), so call it with live registers.
// When the object pointer at +4 is set, hands the argument to 0x005cd180 on the sub-object at that pointer + 4 and
// returns the eax that leaves; returns 0 (the null pointer) otherwise.
// FUNCTION: GP4 0x005bb420
int32_t __fastcall FUN_005bb420(Unknown_005bb420* self, void* /*edx*/, int32_t arg) {
    uint8_t* child = self->Child04;
    if (child == nullptr) {
        return 0;
    }
    gp4::Regs c = {};
    c.eax = (uint32_t)(uintptr_t)child;
    c.ecx = (uint32_t)(uintptr_t)(child + 4);
    const uint32_t args[1] = {(uint32_t)arg};
    gp4::call_regs_stdcall(0x005cd180, c, args);
    return (int32_t)c.eax;
}
GP4_IMPL(0x005bb420, FUN_005bb420, "thiscall(ptr[0x20]:{4:nptr[0x40]:{4:nptr[0x20]:{0:nptr[0x20]:{0:u32{=0}, 4:i32{=1,2,3}, 8:i32{=6}, 0xc:ptr[0x20]:bytes}, 4:i32{=1,2,3}, 8:i32{=6}, 0xc:ptr[0x20]:bytes}}}, i32{=1,2,3}) -> i32; gfields={0x00b471c4:ptr[0x100]:{0x10*57/4:ptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=4,4,5}, 0x20:i32[-1..4], 0x28:ptr[0x20]:u32{=0,1,2,3,4,5,6,7}}}}")
