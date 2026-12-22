#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005a9190_Sub {
    uint8_t Unknown00[4];
    void* Obj04;
};
struct Unknown_005a9190_Item {
    uint8_t Unknown00[4];
    uint16_t Count04;
};
struct Unknown_005a9190 {
    uint32_t* Vtable;
    uint8_t Unknown04[4];
    Unknown_005a9190_Sub* Sub08;
    uint8_t Unknown0c[0xc];
    Unknown_005a9190_Item** Table18;
    uint8_t Unknown1c[0xcc];
    uint8_t Flag00e8;
    uint8_t Unknowne9;
    uint16_t Valueea;
};
#pragma pack(pop)

typedef void(__fastcall* Slot_t)(Unknown_005a9190*, void*);

// FUNCTION: GP4 0x005a9190
void __fastcall SoundBank_RefreshEntry(Unknown_005a9190* self, void* /*edx*/) {
    reinterpret_cast<Slot_t>(self->Vtable[0xc / 4])(self, nullptr);
    void* obj = self->Sub08->Obj04;
    if (obj == nullptr) {
        return;
    }
    uint32_t cnt = gp4::thiscall_<0x005b1ca0, uint32_t>(obj);
    if (static_cast<uint16_t>(cnt) != 0) {
        uint16_t i = 0;
        do {
            uint32_t out = 0;
            int r = gp4::thiscall_<0x005b1c50, int>(obj, static_cast<uint32_t>(i), &out);
            (void)cnt;
            if (r != 1) {
                uint8_t* rec = gp4::thiscall_<0x005b1b70, uint8_t*>(obj, out);
                if (rec != 0) {
                    int16_t idx = *reinterpret_cast<int16_t*>(rec + 0x54);
                    if (idx != -1) {
                        Unknown_005a9190_Item* item = self->Table18[idx];
                        if (item != 0) {
                            gp4::thiscall_<0x005b1e50, int>(item, static_cast<uint32_t>(self->Valueea));
                            if (self->Table18[idx]->Count04 != 0) {
                                gp4::thiscall_<0x005b1e60, int>(self->Table18[idx]);
                            }
                        }
                    }
                }
            }
            i++;
        } while (i < static_cast<uint16_t>(cnt));
    }
    reinterpret_cast<Slot_t>(self->Vtable[0x14 / 4])(self, nullptr);
    reinterpret_cast<Slot_t>(self->Vtable[4 / 4])(self, nullptr);
    if (self->Flag00e8 == 1) {
        self->Flag00e8 = 0;
        reinterpret_cast<Slot_t>(self->Vtable[0x13c / 4])(self, nullptr);
    }
}
GP4_IMPL(0x005a9190, SoundBank_RefreshEntry, "thiscall(ptr[0x100]:{0:ptr[0x200]:{4:u32{=0x005cb680}, 0xc:u32{=0x005cb680}, 0x14:u32{=0x005cb680}, 0x13c:u32{=0x005cb680}}, 8:ptr[8]:{4:nptr[0x20]:{8:ptr[0x18]:{0:u32{=0x005f9a10}, 4:u16[0..8], 6:u16[1..3], 8:ptr[0x10]:{0*4/4:nptr[0x100]:{*bytes, 0x54:u16{=0xffff,0,1,2}}}, 0xc:ptr[0x20]:u16[1..4]}, 0xc:nptr[0x18]:{0:u32{=0x005f9a10}, 4:u16[0..8], 6:u16[1..3], 8:ptr[0x10]:{0*4/4:nptr[0x100]:{*bytes, 0x54:u16{=0xffff,0,1,2}}}, 0xc:ptr[0x20]:u16[1..4]}}}, 0x18:ptr[0x80]:{0*4/4:nptr[0x40]:{4:u16{0,1,2}}}, 0xe8:u8{0,1}}) -> void")
