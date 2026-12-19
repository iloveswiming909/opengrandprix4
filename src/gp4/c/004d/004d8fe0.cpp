#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004d8fe0 {
    uint8_t Unknown00[0x48];
    uint8_t* Records;   // array of 0xa0-byte records
};
#pragma pack(pop)

// Packs selected bits of the flag dword at record +8 into the summary byte at record +3
// of the `index`-th 0xa0-byte record in the table at this+0x48. Returns that byte in al;
// the upper bits of eax keep the scaled index (index * 0xa0), as callers read eax.
// FUNCTION: GP4 0x004d8fe0
uint32_t __fastcall FUN_004d8fe0(Unknown_004d8fe0* self, void* /*edx*/, int32_t index) {
    const uint32_t offset = (uint32_t)index * 0xa0;
    uint8_t* record = self->Records + offset;
    record[3] = 0;
    const uint32_t flags = *(uint32_t*)(record + 8);
    if (flags & 0x40000)  record[3] |= 0x01;
    if (flags & 0x400000) record[3] |= 0x02;
    if (flags & 0x1000000) record[3] |= 0x04;
    if (flags & 0x100000) record[3] |= 0x08;
    if (flags & 0x1000)   record[3] |= 0x10;
    if (flags & 0x100)    record[3] |= 0x20;
    return (offset & 0xffffff00u) | record[3];
}
GP4_IMPL(0x004d8fe0, FUN_004d8fe0, "thiscall(ptr[0x100]:{0x48:ptr[0x600]:bytes}, i32[0..7]) -> i32")
