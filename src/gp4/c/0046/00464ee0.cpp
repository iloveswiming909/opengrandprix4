#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00464ee0 {
    uint8_t Unknown00[0xc];
    uint32_t Flags0c;
    uint32_t Count10;
};
#pragma pack(pop)

// A regs routine (callers read ecx, left holding the entry count). Packs selected source floats (two vec3,
// two scalars, then up to Count pairs from a table) into a vertex buffer; returns the new write pointer in eax.
// FUNCTION: GP4 0x00464ee0
void __cdecl VertexData_PackSelected(gp4::Regs* r, const float* src, const float* table, float* dst) {
    const Unknown_00464ee0* self = reinterpret_cast<const Unknown_00464ee0*>(r->ecx);
    if (self->Flags0c & 2) {
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst += 3;
    }
    if (self->Flags0c & 0x10) {
        dst[0] = src[3];
        dst[1] = src[4];
        dst[2] = src[5];
        dst += 3;
    }
    if (self->Flags0c & 0x40) {
        *(uint32_t*)dst = *(const uint32_t*)&src[6];
        dst += 1;
    }
    if ((int8_t)self->Flags0c < 0) {
        *(uint32_t*)dst = *(const uint32_t*)&src[7];
        dst += 1;
    }
    uint8_t i = 0;
    if (self->Count10 != 0) {
        do {
            if (((self->Flags0c >> 8) & 0xf) >= i) {
                dst[0] = table[i];
                dst[1] = table[i + 8];
                dst += 2;
            }
            i++;
        } while (i < self->Count10);
    }
    r->eax = reinterpret_cast<uint32_t>(dst);
    r->ecx = self->Count10;
}
GP4_IMPL(0x00464ee0, VertexData_PackSelected, "regs(ecx:ptr[0x100]:{*bytes, 0xc:u32{0x02,0x10,0x40,0x80,0x300,0xf00}, 0x10:u32[0..8]}, arg0:ptr[0x40]:f32, arg1:ptr[0x100]:f32, arg2:ptr[0x100]:bytes) -> (eax, ecx); pop=12")
