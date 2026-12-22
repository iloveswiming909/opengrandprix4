#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);

#pragma pack(push, 1)
struct Owner_0046d440 { uint8_t Unknown00[0x1ac]; void* Table1ac; };
struct Table_0046d440 { uint32_t Unknown00; void* Slots04; };
struct MeshHolder_0046d440 { void* Mesh00; void* Unknown04; };
struct Group_0046d440 {
    uint32_t Count00;
    uint32_t Unknown04;
    uint32_t Items08[1][9];     // 0x24-byte records; word 0 is the slot index released
};
struct MeshSet_0046d440 {
    MeshHolder_0046d440* Holder00;     // object whose +0x18..+0x24 hold four mesh ids
    Group_0046d440* Groups04[20];
};
#pragma pack(pop)

// Frees the 20 groups of the list (releasing each record's slot through 0x00451220 on the table reached
// through the group's owner: +0x224 -> +0x1ac -> +4), then removes the four meshes of the holder at +0 (0x00450e90
// on the object's +4) and frees the holder. A regs routine: the caller reads eax, which is 0 without a holder,
// else the result of the last HeapFree.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0046d440
void __cdecl CCrowdManager_Dtor(gp4::Regs* r) {
    MeshSet_0046d440* self = reinterpret_cast<MeshSet_0046d440*>(r->ecx);
    for (int g = 0; g < 20; g++) {
        uint8_t* group = reinterpret_cast<uint8_t*>(self->Groups04[g]);
        if (group != nullptr) {
            Owner_0046d440* owner = *reinterpret_cast<Owner_0046d440**>(group + 0x224);
            Table_0046d440* table = static_cast<Table_0046d440*>(owner->Table1ac);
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
    }
    uint8_t* holder = reinterpret_cast<uint8_t*>(self->Holder00);
    if (holder == nullptr) {
        r->eax = 0;
        return;
    }
    const uint32_t* meshes = reinterpret_cast<const uint32_t*>(holder + 0x18);
    for (int m = 0; m < 4; m++) {
        if (meshes[m] != 0) {
            gp4::thiscall_<0x00450e90, void>(*reinterpret_cast<void**>(*reinterpret_cast<uint8_t**>(holder) + 4), meshes[m]);
        }
    }
    r->eax = static_cast<uint32_t>(GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, holder));
}
GP4_IMPL(0x0046d440, CCrowdManager_Dtor, "regs(eax:u32, ecx:ptr[0x60]:{0:nptr[0x40]:{0:ptr[0x40]:{4:ptr[0x40]:{0x2c:ptr[0x40]:{0*8/4:nptr[0x40]:{0:u32{=0x005f0d14}, 4:ptr[0x20]:{0:u32{=0x005f0d14}}}}}}, 0x18*4/4:u32[0..7]}, 4*20/4:nptr[0x240]:{0:u32{=0,1,2}, 8*2/0x24:u32{=0xffffffff,0,1}, 0x224:ptr[0x1b0]:{0x1ac:ptr[8]:{4:ptr[0x40]:{0x24:ptr[0xa0]:{0*2/0x4c:u32{=0,1,2}, 4*2/0x4c:nptr[0x10]:bytes, 0x38*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x40*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x44*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}}}}}}}) -> (eax)")
