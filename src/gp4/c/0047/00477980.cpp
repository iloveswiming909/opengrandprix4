#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00477980 { void* Slots[0x10]; };
#pragma pack(pop)

// Forwards (second, third) to FUN_00472d60 on the object in slot `index` of this pointer table.
// Callers read edx, which holds the second argument going in and whatever the callee leaves.
// FUNCTION: GP4 0x00477980
void __cdecl FUN_00477980(gp4::Regs* r, int32_t index, int32_t second, int32_t third) {
    Unknown_00477980* self = reinterpret_cast<Unknown_00477980*>(r->ecx);
    gp4::Regs c = {};
    c.ecx = reinterpret_cast<uint32_t>(self->Slots[index]);
    c.edx = static_cast<uint32_t>(second);
    const uint32_t args[2] = {static_cast<uint32_t>(second), static_cast<uint32_t>(third)};
    gp4::call_regs_stdcall(0x00472d60, c, args);
    r->edx = c.edx;
}
GP4_IMPL(0x00477980, FUN_00477980, "regs(ecx:ptr[0x40]:layout=objs_004779a0, arg0:i32[0..2], arg1:i32, arg2:i32) -> (edx); pop=12")
