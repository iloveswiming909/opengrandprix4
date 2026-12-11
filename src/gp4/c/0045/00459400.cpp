#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00459400 {
    uint8_t Unknown00[4];
    int32_t Key04;
    int32_t Group08;
    int32_t Index0c;
    int32_t Field10;
};
#pragma pack(pop)

// Resets a lookup cursor (key, group 0, index -1, field) and runs the search step FUN_00459430, which
// takes the key still in eax and the cursor in ecx; its eax result is the caller's result.
// The cursor's group table is pinned to an empty one in the spec: strengthen.
// FUNCTION: GP4 0x00459400
void __cdecl FUN_00459400(gp4::Regs* r, int32_t key, int32_t field) {
    Unknown_00459400* self = (Unknown_00459400*)r->ecx;
    self->Key04 = key;
    self->Group08 = 0;
    self->Index0c = -1;
    self->Field10 = field;
    gp4::Regs c = *r;
    c.eax = (uint32_t)key;
    c.edx = (uint32_t)field;
    c.st_in = 0;
    c.st_out = 0;
    gp4::call_regs(0x00459430, c);
    r->eax = c.eax;
}
GP4_IMPL(0x00459400, FUN_00459400, "regs(ecx:ptr[0x200]:{0x1ec:u32{=0}, 0x1f0:ptr[0x400]:{0x170:u32{=0}}}, arg0:i32, arg1:i32) -> (eax); pop=8")
