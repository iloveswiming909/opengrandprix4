#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Pool_00459290 {
    uint8_t Unknown00[4];
    void* Handles04;
};
struct Unknown_00459290 {
    uint8_t Unknown00[0x1ac];
    Pool_00459290* Pool1ac;
    uint8_t Unknown1b0[0x5c];
    int32_t* Slots20c;
};
#pragma pack(pop)

// Stores `value` into slot `index` of the table at +0x20c. With `release` set, a previously stored id is first
// released (0x00451220 on the pool's handle table) when its 0x4c-byte record has a nonzero pointer at +4.
// Callers read ecx afterwards: it is the slot table, the object (empty slot), or the value (record without
// pointer), depending on the path, so this is a regs routine.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00459290
void __cdecl Mesh_SetMaterialTexture(gp4::Regs* r, int32_t index, int32_t value, uint32_t release) {
    Unknown_00459290* self = reinterpret_cast<Unknown_00459290*>(r->ecx);
    if ((release & 0xff) != 0) {
        int32_t id = self->Slots20c[index];
        if (id == -1) {
            self->Slots20c[index] = value;
            return;
        }
        uint8_t* records = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(self->Pool1ac->Handles04) + 0x24);
        if (*reinterpret_cast<int32_t*>(records + id * 0x4c + 4) == 0) {
            self->Slots20c[index] = value;
            r->ecx = static_cast<uint32_t>(value);
            return;
        }
        gp4::thiscall_<0x00451220, int>(self->Pool1ac->Handles04, id);
    }
    self->Slots20c[index] = value;
    r->ecx = reinterpret_cast<uint32_t>(self->Slots20c);
}
GP4_IMPL(0x00459290, Mesh_SetMaterialTexture,
         "regs(ecx:ptr[0x210]:{0x1ac:ptr[0x10]:{4:ptr[0x40]:{0x24:ptr[0xa0]:{0*2/0x4c:u32{=0,1,2}, 4*2/0x4c:nptr[0x10]:bytes, 0x38*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x40*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x44*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}}}}, 0x20c:ptr[0x20]:{0*4/4:i32{=-1,0,1}}}, arg0:i32[0..3], arg1:i32, arg2:u32{=0,1}) -> (ecx); pop=12")
