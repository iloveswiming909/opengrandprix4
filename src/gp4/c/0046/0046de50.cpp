#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);

#pragma pack(push, 1)
struct Owner_0046de50 { uint8_t Unknown00[0x1ac]; void* Table1ac; };
struct Table_0046de50 { uint32_t Unknown00; void* Slots04; };
struct Group_0046de50 {
    uint32_t Count00;
    uint32_t Unknown04;
    uint32_t Items08[1][9];     // 0x24-byte records; word 0 is the slot index released
    // (the array continues for Count00 records; the owner pointer sits at +0x224)
};
struct List_0046de50 {
    Group_0046de50* Groups00[20];
    uint8_t Unknown50;
    uint8_t Enabled51;
    uint8_t Unknown52[2];
    uint32_t Count54;
};
#pragma pack(pop)

// Frees every group of the list (when enabled): releases each record's slot through 0x00451220
// on the table reached through the group's owner (+0x224 -> +0x1ac -> +4), then frees the group.
// A regs routine: the caller reads eax, which is the entry eax (low byte cleared) when disabled,
// 0 for an empty list, else the group count.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0046de50
void __cdecl CFlagManager_Dtor(gp4::Regs* r) {
    List_0046de50* self = reinterpret_cast<List_0046de50*>(r->ecx);
    if (self->Enabled51 == 0) {
        r->eax &= 0xffffff00u;
        return;
    }
    const uint32_t count = self->Count54;
    r->eax = 0;
    if (count == 0) {
        return;
    }
    uint32_t i = 0;
    do {
        uint8_t* group = reinterpret_cast<uint8_t*>(self->Groups00[i]);
        if (group != nullptr) {
            Owner_0046de50* owner = *reinterpret_cast<Owner_0046de50**>(group + 0x224);
            Table_0046de50* table = static_cast<Table_0046de50*>(owner->Table1ac);
            const uint32_t n = *reinterpret_cast<uint32_t*>(group);
            const uint32_t* item = reinterpret_cast<uint32_t*>(group + 8);
            for (uint32_t k = 0; k < n; k++) {
                gp4::Regs c = *r;
                c.ecx = reinterpret_cast<uint32_t>(table->Slots04);
                const uint32_t args[1] = {*item};
                gp4::call_regs_stdcall(0x00451220, c, args);
                item += 9;
            }
            GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, group);
        }
        i++;
    } while (i < self->Count54);
    r->eax = i;
}
GP4_IMPL(0x0046de50, CFlagManager_Dtor, "regs(eax:u32, ecx:ptr[0x60]:{0x51:u8{=0,1}, 0x54:u32{=0,1,2}, 0*4/4:nptr[0x240]:{0:u32{=0,1,2}, 8*2/0x24:u32{=0xffffffff,0,1}, 0x224:ptr[0x1b0]:{0x1ac:ptr[8]:{4:ptr[0x40]:{0x24:ptr[0xa0]:{0*2/0x4c:u32{=0,1,2}, 4*2/0x4c:nptr[0x10]:bytes, 0x38*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x40*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x44*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}}}}}}}) -> (eax)")
