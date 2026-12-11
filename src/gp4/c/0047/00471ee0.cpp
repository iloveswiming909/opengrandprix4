#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00471ee0 { uint32_t Unknown00; uint8_t* Data04; uint32_t Length08; };
#pragma pack(pop)

// Sets the length field at +8 and writes a terminating zero byte at Data04[length].
// Callers read eax (the length), ecx (the data pointer) and edx (kept).
// FUNCTION: GP4 0x00471ee0
void __cdecl FUN_00471ee0(gp4::Regs* r, int32_t length) {
    Unknown_00471ee0* self = reinterpret_cast<Unknown_00471ee0*>(r->ecx);
    self->Length08 = length;
    uint8_t* data = self->Data04;
    data[length] = 0;
    r->eax = length;
    r->ecx = reinterpret_cast<uint32_t>(data);
}
GP4_IMPL(0x00471ee0, FUN_00471ee0, "regs(ecx:ptr[0x20]:{4:ptr[0x40]:bytes}, arg0:i32[0..0x30]) -> (eax, ecx); pop=4")
