#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Entry_004594d0 {
    int32_t Id00;
    uint8_t Unknown04[0x24 - 4];
    int32_t Key24;
    uint8_t Unknown28[0x40 - 0x28];
};
struct Group_004594d0 {
    uint8_t Unknown00[0x170];
    uint32_t Count170;
    Entry_004594d0* Entries174;
    uint8_t Unknown178[0x1cc - 0x178];
};
struct Unknown_004594d0 {
    uint8_t Unknown00[0x1ec];
    uint32_t Count1ec;
    Group_004594d0* Groups1f0;
};
#pragma pack(pop)

// Searches the groups in order (entries last to first) for the entry whose key (+0x24) equals `key`; returns the
// id stored in its first dword, or -1 when none matches. A later match within the same group overrides an earlier one
// (the walk goes on until the first match is found: scanning stops at the first hit of the group).
// FUNCTION: GP4 0x004594d0
void __cdecl FUN_004594d0(gp4::Regs* r, int32_t key) {
    const Unknown_004594d0* self = reinterpret_cast<const Unknown_004594d0*>(r->ecx);
    int32_t found = -1;
    for (uint32_t i = 0; i < self->Count1ec; i++) {
        const Group_004594d0& g = self->Groups1f0[i];
        uint32_t n = g.Count170;
        while (found == -1 && n != 0) {
            n--;
            if (g.Entries174[n].Key24 == key) {
                found = g.Entries174[n].Id00;
            }
        }
        if (found != -1) {
            break;
        }
    }
    r->eax = static_cast<uint32_t>(found);
}
GP4_IMPL(0x004594d0, FUN_004594d0, "regs(eax:u32, ecx:ptr[0x200]:{0x1ec:u32{=0,1,2,3}, 0x1f0:ptr[0x600]:{0x170*3/0x1cc:u32{=0,1,2}, 0x174*3/0x1cc:ptr[0xc0]:{0*2/0x40:i32[-1..3], 0x24*2/0x40:i32{=1,2,3}}}}, arg0:i32{=1,2,3}) -> (eax); pop=4")
