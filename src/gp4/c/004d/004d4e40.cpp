#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004d4e40_List {
    void** Vtable00;
    uint16_t Count04;
};
struct Unknown_004d4e40 {
    uint8_t Unknown00[0x54];
    Unknown_004d4e40_List* List54;
    uint8_t Unknown58[8];
    uint32_t* Objects60;
    uint8_t Unknown64;
    uint8_t ObjectCount65;
};
#pragma pack(pop)

typedef int(__fastcall* ListEnumFn)(Unknown_004d4e40_List* list, void* edx, int index, int* outItem, uint16_t* arg);

// Calls 0x005aa600 on every non-null object of the array at +0x60, then recurses into each item the
// list at +0x54 reports through its enumeration slot (+8). Returns 0.
// FUNCTION: GP4 0x004d4e40
int __fastcall FUN_004d4e40(Unknown_004d4e40* self) {
    gp4::cdecl_<0x005ae990, void>();
    int i = 0;
    if (self->ObjectCount65 != 0) {
        do {
            if (self->Objects60[i] != 0) {
                gp4::Regs r = {};
                r.eax = reinterpret_cast<uint32_t>(self->Objects60);
                r.ecx = self->Objects60[i];
                gp4::call_regs(0x005aa600, r);
            }
            ++i;
        } while (i < (int)self->ObjectCount65);
    }
    Unknown_004d4e40_List* list = self->List54;
    int index = 0;
    if (list->Count04 != 0) {
        do {
            uint16_t arg;
            int item = 0;
            ((ListEnumFn)list->Vtable00[2])(list, 0, index, &item, &arg);
            if (item != 0) {
                gp4::thiscall_<0x004d4e40, int>(reinterpret_cast<void*>(item));
            }
            list = self->List54;
            ++index;
        } while ((uint16_t)index < list->Count04);
    }
    return 0;
}
GP4_IMPL(0x004d4e40, FUN_004d4e40, "thiscall(ptr[0x100]:{0x54:ptr[0x20]:{0:u32{=0x005f9c4c}, 4:u16{=0,1,2,3}, 6:u16{=3}, 8:ptr[0xc]:{0*3/4:nptr[0x100]:{0x54:ptr[0x20]:{0:u32{=0x005f9c4c}, 4:u16{=0}, 6:u16{=0}, 8:ptr[0x20]:bytes, 0xc:ptr[0x20]:bytes}, 0x60:ptr[0x20]:u32{=0}, 0x65:u8{=0}}}, 0xc:ptr[6]:{0*3/2:u16}}, 0x60:ptr[0x20]:{0*4/4:nptr[0x60]:{0x1c:ptr[0x40]:{0*4/4:ptr[0x100]:{0x3c:u32{=0x005a82b0}, 0x2c:u32{=0x005a82b0,0x005a8270}, 0x78:u32{=0x005a82b0,0x005a8270}, 0x80:u32{=0x005a82b0}}}, 0x3b:u8{=0,1}, 0x54:u16{=0xffff,1,2}, 0x56:u8{=0,1}}}, 0x65:u8{=0,1,2}}) -> i32")
