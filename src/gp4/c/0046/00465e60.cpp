#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00465e60_Elem {
    uint32_t type;
    uint32_t size;
    uint32_t Unknown08;
    uint32_t Unknown0c;
};
struct Unknown_00465e60 {
    uint8_t Unknown00[0x2c];
    Unknown_00465e60_Elem elems[16];
};
#pragma pack(pop)

// Walks a vertex shader declaration token stream (register tokens have type 2 in the top three
// bits, type 7 ends it), records type, size and usage of the registers it knows, and returns a
// mask of those registers (bits 8 and up: count of registers 7 and 8) and the total byte size.
// FUNCTION: GP4 0x00465e60
void __fastcall FUN_00465e60(Unknown_00465e60* self, void* /*edx*/, const uint32_t* stream,
                             uint32_t* outMask, uint32_t* outSize) {
    uint32_t total = 0;
    uint32_t mask = 0;
    uint32_t count = 0;
    uint32_t* clear = (uint32_t*)self->elems;
    for (int i = 0; i < 0x40; i++) {
        clear[i] = 0;
    }
    uint32_t kind;
    do {
        uint32_t token = *stream;
        kind = token >> 0x1d;
        if (kind == 2) {
            uint32_t reg = token & 0x1f;
            uint32_t type = ((const uint8_t*)stream)[2] & 0xf;
            uint32_t size;
            switch (type) {
            case 0:
            case 4:
            case 5:
            case 6:
                size = 4;
                break;
            case 1:
            case 7:
                size = 8;
                break;
            case 2:
                size = 0xc;
                break;
            case 3:
                size = 0x10;
                break;
            default:
                size = 0;
                break;
            }
            total += size;
            if (reg == 0) {
                self->elems[0].type = type;
                self->elems[0].size = size;
                self->elems[0].Unknown08 = 2;
                self->elems[0].Unknown0c = 0xc;
                mask |= 2;
            } else if (reg == 3) {
                self->elems[3].type = type;
                self->elems[3].size = size;
                self->elems[3].Unknown08 = 2;
                self->elems[3].Unknown0c = 0xc;
                mask |= 0x10;
            } else if (reg == 5) {
                self->elems[5].size = size;
                self->elems[5].type = type;
                self->elems[5].Unknown08 = 4;
                self->elems[5].Unknown0c = 4;
                mask |= 0x40;
            } else if (reg == 6) {
                self->elems[6].size = size;
                self->elems[6].type = type;
                self->elems[6].Unknown08 = 4;
                self->elems[6].Unknown0c = 4;
                mask |= 0x80;
            } else if (reg == 7) {
                self->elems[7].type = type;
                self->elems[7].size = size;
                self->elems[7].Unknown08 = 1;
                self->elems[7].Unknown0c = 8;
                count++;
            } else if (reg == 8) {
                self->elems[8].type = type;
                self->elems[8].size = size;
                self->elems[8].Unknown08 = 1;
                self->elems[8].Unknown0c = 8;
                count++;
            }
        }
        stream++;
    } while (kind != 7);
    *outMask = (count << 8) | mask;
    *outSize = total;
}
GP4_IMPL(0x00465e60, FUN_00465e60, "thiscall(ptr[0x130]:bytes, ptr[0x40]:{0*15/4:u32{=0x40000000,0x40010003,0x40020005,0x40030006,0x40040007,0x40050008,0x40060000,0x40070003,0x40080005,0x40020001,0x40030008,0x40010007,0x20000000,0x00000005,0x40090006}, 0x3c:u32{=0xffffffff}}, ptr[8]:bytes, ptr[8]:bytes) -> void")
