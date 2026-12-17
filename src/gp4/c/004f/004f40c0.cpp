#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Entry20_004f40c0 { uint8_t Unknown00[0xc]; uint8_t Flag0c; uint8_t Unknown0d[0x13]; };
struct Entry18_004f40c0 { uint8_t Unknown00[0xc]; uint8_t Flag0c; uint8_t Unknown0d[0xb]; };
struct Unknown_004f40c0 {
    uint8_t Unknown00[0x14];
    int32_t* Counts14;
    int32_t* Indices18;
    uint8_t Unknown1c[0x634];
    Entry20_004f40c0* Table650;
    Entry18_004f40c0* Table654;
};
#pragma pack(pop)

// Walks Counts14[slot] consecutive records starting at Indices18[slot]: al = 1 when every one has its flag set in
// the 0x20-byte table (+0x650) and clear in the 0x18-byte table (+0x654); 0 at the first one that does not.
// Callers read eax (upper bits kept from entry), ecx (kept) and edx (the running offset into the 0x18-byte table,
// or the slot when the count is not positive).
// FUNCTION: GP4 0x004f40c0
void __cdecl FUN_004f40c0(gp4::Regs* r, int32_t slot) {
    Unknown_004f40c0* self = reinterpret_cast<Unknown_004f40c0*>(r->ecx);
    int32_t count = self->Counts14[slot];
    int32_t first = self->Indices18[slot];
    uint32_t al = 1;
    uint32_t edx = static_cast<uint32_t>(slot);
    if (count > 0) {
        edx = static_cast<uint32_t>(first) * 0x18;
        for (int32_t i = 0; i < count; i++) {
            if (self->Table650[first + i].Flag0c == 0 || self->Table654[first + i].Flag0c != 0) {
                al = 0;
                break;
            }
            edx += 0x18;
        }
    }
    r->eax = (r->eax & 0xffffff00u) | al;
    r->edx = edx;
}
GP4_IMPL(0x004f40c0, FUN_004f40c0, "regs(eax:u32, ecx:ptr[0x660]:{0x14:ptr[0x40]:i32[0..4], 0x18:ptr[0x40]:i32[0..3], 0x650:ptr[0x200]:u8{0,1,1,1}, 0x654:ptr[0x200]:u8{0,0,0,1}}, arg0:i32[0..15]) -> (eax, ecx, edx); pop=4")
