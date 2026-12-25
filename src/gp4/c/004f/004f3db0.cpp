#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004f3db0 {
    uint8_t Unknown00[0x18];
    int32_t* Indices18;
    uint8_t Unknown1c[0x634];
    uint8_t* Table650;
    uint8_t* Table654;
};
#pragma pack(pop)

// For the record chosen through the index table at +0x18, true when a long alternating series of
// flag bytes is set in the 0x20-byte records at +0x650 and clear in the 0x18-byte records at +0x654.
// Written as a regs routine: callers read eax (upper bits kept from entry) and edx (the 0x650
// record pointer, with its low byte replaced by the last +0x654 flag once that check is reached).
// FUNCTION: GP4 0x004f3db0
void __cdecl FUN_004f3db0(gp4::Regs* r, int32_t slot) {
    Unknown_004f3db0* self = reinterpret_cast<Unknown_004f3db0*>(r->ecx);
    int32_t rec = self->Indices18[slot];
    uint8_t* a = self->Table650 + rec * 0x20;
    uint8_t* b = self->Table654 + rec * 0x18;
    uint32_t al = 0;
    uint32_t edx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a));
    if (a[0x26c] != 0 && b[0x1d4] == 0 && a[0x24c] != 0 && b[0x1bc] == 0 &&
        a[0x1ac] != 0 && b[0x144] == 0 && a[0x18c] != 0 && b[0x12c] == 0 &&
        a[0x1cc] != 0 && b[0x15c] == 0 && a[0x22c] != 0 && b[0x1a4] == 0 &&
        a[0x0c] != 0 && b[0x0c] == 0 && a[0x2c] != 0 && b[0x24] == 0 &&
        a[0x4c] != 0 && b[0x3c] == 0 && a[0x6c] != 0 && b[0x54] == 0 &&
        a[0x8c] != 0 && b[0x6c] == 0 && a[0xac] != 0 && b[0x84] == 0 &&
        a[0xcc] != 0 && b[0x9c] == 0 && a[0xec] != 0 && b[0xb4] == 0 &&
        a[0x10c] != 0 && b[0xcc] == 0 && a[0x12c] != 0 && b[0xe4] == 0 &&
        a[0x14c] != 0 && b[0xfc] == 0 && a[0x16c] != 0) {
        edx = (edx & 0xffffff00u) | b[0x114];
        if (b[0x114] == 0) {
            al = 1;
        }
    }
    r->eax = (r->eax & 0xffffff00u) | al;
    r->edx = edx;
}
GP4_IMPL(0x004f3db0, FUN_004f3db0, "regs(eax:u32, ecx:ptr[0x660]:{0x18:ptr[0x40]:i32[0..3], 0x650:ptr[0x400]:u8{=1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0}, 0x654:ptr[0x400]:u8{=0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1}}, arg0:i32[0..15]) -> (eax, edx); pop=4")
