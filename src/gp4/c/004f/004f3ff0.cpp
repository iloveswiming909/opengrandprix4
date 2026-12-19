#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Entry20_004f3ff0 { uint8_t Unknown00[0xc]; uint8_t Flag0c; uint8_t Unknown0d[0x13]; };
struct Entry18_004f3ff0 { uint8_t Unknown00[0xc]; uint8_t Flag0c; uint8_t Unknown0d[0xb]; };
struct Unknown_004f3ff0 {
    uint8_t Unknown00[0x18];
    int32_t* Indices18;
    uint8_t Unknown1c[0x634];
    Entry20_004f3ff0* Table650;
    Entry18_004f3ff0* Table654;
};
#pragma pack(pop)

// For the record chosen through the index table at +0x18, true when each of the next four
// 0x20-byte table entries (+0x650) has its flag set while the matching 0x18-byte table entries
// (+0x654) have it clear. Written as a regs routine: callers read eax (upper bits kept from
// entry) and edx (the record index, or three times it with the last flag byte loaded in dl).
// FUNCTION: GP4 0x004f3ff0
void __cdecl FUN_004f3ff0(gp4::Regs* r, int32_t slot) {
    Unknown_004f3ff0* self = reinterpret_cast<Unknown_004f3ff0*>(r->ecx);
    int32_t rec = self->Indices18[slot];
    const Entry20_004f3ff0* a = self->Table650 + rec;
    const Entry18_004f3ff0* b = self->Table654 + rec;
    uint32_t al = 0;
    uint32_t edx = static_cast<uint32_t>(rec);
    if (a[4].Flag0c != 0) {
        edx = static_cast<uint32_t>(rec) * 3;
        edx = (edx & 0xffffff00u) | b[4].Flag0c;
        if (b[4].Flag0c == 0) {
            edx = (edx & 0xffffff00u) | a[5].Flag0c;
            if (a[5].Flag0c != 0) {
                edx = (edx & 0xffffff00u) | b[5].Flag0c;
                if (b[5].Flag0c == 0) {
                    edx = (edx & 0xffffff00u) | a[6].Flag0c;
                    if (a[6].Flag0c != 0) {
                        edx = (edx & 0xffffff00u) | b[6].Flag0c;
                        if (b[6].Flag0c == 0) {
                            edx = (edx & 0xffffff00u) | a[7].Flag0c;
                            if (a[7].Flag0c != 0) {
                                edx = (edx & 0xffffff00u) | b[7].Flag0c;
                                if (b[7].Flag0c == 0) {
                                    al = 1;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    r->eax = (r->eax & 0xffffff00u) | al;
    r->edx = edx;
}
GP4_IMPL(0x004f3ff0, FUN_004f3ff0, "regs(eax:u32, ecx:ptr[0x660]:{0x18:ptr[0x40]:i32[0..3], 0x650:ptr[0x400]:u8{0,1}, 0x654:ptr[0x400]:u8{0,1}}, arg0:i32[0..15]) -> (eax, edx); pop=4")
