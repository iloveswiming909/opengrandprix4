#include <gp4/gp4.h>
#include <gp4/types/SampleBank.h>
#include <gp4/types/SlotTable.h>

// Destructor body: stamps the vtable, drains the index table's voice entries, then
// deleting-destructs both owned SlotTables. Returns void; no caller reads a register.
// (after gp4-decomp's note, deoka31)
// FUNCTION: GP4 0x005b1ad0
void __fastcall SampleBank_Destructor(SampleBank* self, void* /*edx*/) {
    self->vtable = (const void*)0x005f9e88;
    if (self->index_008 != 0) {
        if (self->index_008->capacity != 0) {
            uint16_t i = 0;
            do {
                int entry = gp4::thiscall_<0x005b1b70, int>(self, (int32_t)i);
                if (entry != 0) {
                    gp4::Regs r = {};
                    r.ecx = (uint32_t)entry;
                    gp4::call_regs(0x005aa600, r);
                    for (;;) {
                        gp4::Regs p = {};
                        p.ecx = (uint32_t)entry;
                        gp4::call_regs(0x005aaf70, p);
                        if ((uint8_t)p.eax == 0) {
                            break;
                        }
                    }
                }
                ++i;
            } while (i < self->index_008->capacity);
        }
        uint16_t j = 0;
        if (self->index_008->capacity != 0) {
            do {
                void* entry = gp4::thiscall_<0x005b1b70, void*>(self, (int32_t)j);
                if (entry != 0) {
                    const uint32_t* vtbl = *(const uint32_t* const*)entry;
                    gp4::Regs r = {};
                    r.ecx = (uint32_t)entry;
                    const uint32_t args[1] = {1};
                    gp4::call_regs_stdcall(vtbl[0], r, args);
                }
                ++j;
            } while (j < self->index_008->capacity);
        }
        SlotTable* table = self->index_008;
        self->index_008 = 0;
        if (table != 0) {
            const uint32_t* vtbl = table->vtable;
            gp4::Regs r = {};
            r.ecx = (uint32_t)table;
            const uint32_t args[1] = {1};
            gp4::call_regs_stdcall(vtbl[0x2c / 4], r, args);
        }
    }
    SlotTable* aux = self->aux_00c;
    self->aux_00c = 0;
    if (aux != 0) {
        const uint32_t* vtbl = aux->vtable;
        gp4::Regs r = {};
        r.ecx = (uint32_t)aux;
        const uint32_t args[1] = {1};
        gp4::call_regs_stdcall(vtbl[0x2c / 4], r, args);
    }
}
GP4_IMPL(0x005b1ad0, SampleBank_Destructor, "thiscall(ptr[0x10]:{0:u32{=0x005f9e88},4:u16{=1,2},8:nptr[0x10]:{0:u32{=0x005f9a10},4:u16{=1,2},6:u16{=1,2},8:ptr[0x20]:{0:nptr[0x100]:{0:ptr[0x40]:{0:u32{=0x0046b3c0}},0x1c:ptr[0x100]:{0*4/4:ptr[0x100]:{0x2c:u32{=0x005a8270},0x3c:u32{=0x005a82b0},0x78:u32{=0x005a8270},0x80:u32{=0x005a82b0}}},0x3b:u8{=0,1},0x54:u16{=0xffff,1},0x56:u8{=0,1}}},0xc:ptr[0x20]:bytes},0xc:nptr[0x10]:{0:u32{=0x005f9a10},4:u16{=0},6:u16{=0},8:u32{=0},0xc:u32{=0}}}) -> void")
