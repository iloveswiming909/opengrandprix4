#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005ac000_Table { const uint32_t* Vptr00; uint16_t Count04; };
struct Unknown_005ac000 {
    uint8_t Unknown00[0x1a];
    uint8_t Flag1a;
    uint8_t Unknown1b;
    Unknown_005ac000_Table* Table1c;
    uint8_t Unknown20[4];
    void* Target24;
};
#pragma pack(pop)

typedef void(__stdcall* Slot8_t)(Unknown_005ac000_Table*, uint32_t, void*, void*);

// For every entry index below the table's count (word at +4 of the object at +0x1c), asks the table (virtual
// method at vtable +8, thiscall with (index, &a, &b)) and passes the dword it leaves in the third output to
// 0x005a77a0 on the object at +0x24. Afterwards clears the byte at +0x1a. Returns 0.
// FUNCTION: GP4 0x005ac000
int32_t __fastcall FUN_005ac000(Unknown_005ac000* self, void* /*edx*/) {
    uint8_t locals[8];
    uint16_t count = self->Table1c->Count04;
    uint16_t i = 0;
    if (count != 0) {
        do {
            Unknown_005ac000_Table* table = self->Table1c;
            gp4::Regs regs = {};
            regs.ecx = (uint32_t)table;
            regs.edx = table->Vptr00[2];
            const uint32_t args[3] = {i, (uint32_t)(locals + 2), (uint32_t)(locals + 4)};
            gp4::call_regs_stdcall(table->Vptr00[2], regs, args);
            uint32_t value = *(uint32_t*)(locals + 4);
            gp4::thiscall_<0x005a77a0, int32_t>(self->Target24, value);
            i = i + 1;
        } while (i < count);
    }
    self->Flag1a = 0;
    return 0;
}
GP4_IMPL(0x005ac000, FUN_005ac000, "thiscall(ptr[0x40]:{0x1c:ptr[0x20]:{0:u32{=0x005f9a10}, 4:u16[0..3], 8:ptr[0x40]:bytes, 0xc:ptr[0x20]:bytes}, 0x24:ptr[0x10]:{4:nptr[0x20]:{8:ptr[0x20]:{0:u32{=0x005f9a10}, 6:u16[0..3], 8:ptr[0x10]:{0*4/4:nptr[0x100]:{0x1c:ptr[656]:layout=sound_005f9eb8, 0x3b:u8{=0}, 0x54:u16{=0xffff,0,1,2}, 0x56:u8{=0,1,2}}}, 0xc:ptr[8]:bytes}}}}) -> i32")
