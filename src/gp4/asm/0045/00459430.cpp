#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00459430 {
    uint8_t Unknown00[4];
    int32_t Key04;
    uint32_t Group08;
    int32_t Index0c;
    int32_t Field10;
    uint8_t Unknown14[0x1ec - 0x14];
    uint32_t GroupCount1ec;
    uint8_t* Groups1f0;
};
#pragma pack(pop)

// Advances a lookup cursor through groups of 0x40-byte entries until an entry's key (+0x24) equals the
// cursor key; returns the table value at entry*16 + field, or -1 when the groups run out.
// FUNCTION: GP4 0x00459430
void __cdecl FUN_00459430(gp4::Regs* r)
{
    Unknown_00459430* self = (Unknown_00459430*)r->ecx;
    uint8_t* groups = self->Groups1f0;
    int32_t result = -1;
    int32_t count = *(int32_t*)(groups + self->Group08 * 0x1cc + 0x170);
    int32_t* entries = *(int32_t**)(groups + self->Group08 * 0x1cc + 0x174);
    do {
        int32_t idx = ++self->Index0c;
        if (idx >= count) {
            uint32_t g = ++self->Group08;
            if (g >= self->GroupCount1ec) {
                break;
            }
            count = *(int32_t*)(groups + g * 0x1cc + 0x170);
            entries = *(int32_t**)(groups + g * 0x1cc + 0x174);
            self->Index0c = 0;
        }
        idx = self->Index0c;
        if (*(int32_t*)((uint8_t*)entries + idx * 0x40 + 0x24) == self->Key04) {
            result = entries[idx * 16 + self->Field10];
        }
    } while (result == -1);
    r->eax = (uint32_t)result;
}
GP4_IMPL(0x00459430, FUN_00459430, "regs(eax:u32, ecx:ptr[0x200]:{4:u32{=1,2},8:u32{=0,1},0xc:i32{=-1,0,1},0x10:u32[0..1],0x1ec:u32{=1,2},0x1f0:ptr[0x600]:{0x170:i32{=0,1,2},0x174:ptr[0x100]:{*bytes,0x24:u32{=1,2},0x64:u32{=1,2},0:u32{=0xffffffff,7},4:u32{=0xffffffff,9}},0x33c:i32{=0,1,2},0x340:ptr[0x100]:{*bytes,0x24:u32{=1,2},0x64:u32{=1,2},0:u32{=0xffffffff,7},4:u32{=0xffffffff,9}}}}) -> (eax, cf, pf, af, zf, sf, of)")
