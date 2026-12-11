#include <gp4/gp4.h>
#include <gp4/flags.h>

#pragma pack(push, 1)
struct Unknown_0045b070_Tables {
    uint8_t Unknown00[4];
    uint8_t* Records04;  // 0x3c-byte records
    uint8_t* Records08;  // 0x94-byte records
};
struct Unknown_0045b070 {
    uint8_t Unknown00[8];
    Unknown_0045b070_Tables* Tables08;
    int32_t Index0c;
};
#pragma pack(pop)

// Copies the 16 dwords at the stack argument into record Index (0x94-byte stride, +0xc) of the table at
// Tables->+8, then clears the byte at +0x91 of that record and the byte at +0x38 of the 0x3c-byte record of
// the table at Tables->+4. eax leaves holding Tables->+4, edx the Tables pointer with its low byte cleared.
// FUNCTION: GP4 0x0045b070
void __cdecl FUN_0045b070(gp4::Regs* r, const uint32_t* src) {
    Unknown_0045b070* self = reinterpret_cast<Unknown_0045b070*>(r->ecx);
    uint32_t* dst = reinterpret_cast<uint32_t*>(self->Tables08->Records08 + self->Index0c * 0x94 + 0xc);
    for (int i = 0; i < 16; ++i) {
        dst[i] = src[i];
    }
    self->Tables08->Records08[self->Index0c * 0x94 + 0x91] = 0;
    Unknown_0045b070_Tables* tables = self->Tables08;
    tables->Records04[self->Index0c * 0x3c + 0x38] = 0;
    r->eax = reinterpret_cast<uint32_t>(tables->Records04);
    r->edx = reinterpret_cast<uint32_t>(tables) & ~0xffu;
    r->eflags = (r->eflags & ~0x8d5u) | gp4::flags::logic8(0);
}
GP4_IMPL(0x0045b070, FUN_0045b070, "regs(ecx:ptr[0x40]:{8:ptr[0x10]:{4:ptr[0x200]:bytes, 8:ptr[0x400]:bytes}, 0xc:i32[0..3]}, arg0:ptr[0x40]:bytes) -> (eax, edx, cf, pf, af, zf, sf, of); pop=4")
