#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005ab8d0 {
    uint8_t Unknown00[0x14];
    void* Table14;
    uint16_t Count18;
    uint8_t Flag1a;
    uint8_t Unknown1b;
    void* Object1c;
};
#pragma pack(pop)

#define DAT_009ecef4 GP4_GLOBAL(uint32_t, 0x009ecef4)
#define DAT_009ecef8 GP4_GLOBAL(uint32_t, 0x009ecef8)
#define DAT_009ecefc GP4_GLOBAL(uint32_t, 0x009ecefc)
#define DAT_009ecf00 GP4_GLOBAL(uint32_t, 0x009ecf00)
#define DAT_009ecf04 GP4_GLOBAL(uint32_t, 0x009ecf04)
#define DAT_009ecf08 GP4_GLOBAL(uint32_t, 0x009ecf08)
#define DAT_009ecf0c GP4_GLOBAL(uint32_t, 0x009ecf0c)
#define DAT_009ecf10 GP4_GLOBAL(uint32_t, 0x009ecf10)

static int RegisterVoiceEntry(void* table, int id, uint32_t* name, int primary, int slot) {
    void* mem = gp4::cdecl_<0x00446a40, void*>(0x24);
    void* obj = nullptr;
    if (mem != nullptr) {
        obj = (void*)gp4::thiscall_<0x005ab4c0, uint32_t>(mem, id, (int)(uintptr_t)name);
    }
    if (primary != 0) {
        gp4::thiscall_<0x005ab5c0, uint32_t>(obj, 0);
    } else {
        gp4::thiscall_<0x005ab5e0, uint32_t>(obj, 0);
    }
    return gp4::thiscall_<0x005ac750, int>(table, obj, slot);
}

// FUNCTION: GP4 0x005ab8d0
int __fastcall VoiceBank_Init(Unknown_005ab8d0* self, void* /*edx*/) {
    void* mem = gp4::cdecl_<0x00446a40, void*>(0x10);
    // the original pushes ecx, whose high half still holds `this`
    self->Object1c = (mem != nullptr)
        ? (void*)gp4::thiscall_<0x005a7ab0, uint32_t>(
              mem, (int)(((uintptr_t)self & 0xffff0000u) | self->Count18))
        : nullptr;
    mem = gp4::cdecl_<0x00446a40, void*>(0x10);
    self->Table14 = (mem != nullptr)
        ? (void*)gp4::thiscall_<0x005ac700, uint32_t>(mem, self->Count18 * 7 + 8)
        : nullptr;
    RegisterVoiceEntry(self->Table14, 0x2710, &DAT_009ecf10, 1, 0);
    RegisterVoiceEntry(self->Table14, 0x2711, &DAT_009ecf0c, 0, 1);
    RegisterVoiceEntry(self->Table14, 0x2712, &DAT_009ecf08, 0, 2);
    RegisterVoiceEntry(self->Table14, 0x2713, &DAT_009ecf04, 0, 3);
    RegisterVoiceEntry(self->Table14, 0x2714, &DAT_009ecf00, 1, 4);
    RegisterVoiceEntry(self->Table14, 0x2715, &DAT_009ecefc, 0, 5);
    RegisterVoiceEntry(self->Table14, 0x2716, &DAT_009ecef8, 0, 6);
    int last = RegisterVoiceEntry(self->Table14, 0x2717, &DAT_009ecef4, 0, 7);
    for (int i = 0; i < (int)self->Count18; i++) {
        int base = i * 7;
        RegisterVoiceEntry(self->Table14, base + 0x2718, nullptr, 0, base + 8);
        RegisterVoiceEntry(self->Table14, base + 0x2719, nullptr, 0, base + 9);
        RegisterVoiceEntry(self->Table14, base + 0x271a, nullptr, 0, base + 10);
        RegisterVoiceEntry(self->Table14, base + 0x271b, nullptr, 0, base + 11);
        RegisterVoiceEntry(self->Table14, base + 0x271c, nullptr, 0, base + 12);
        RegisterVoiceEntry(self->Table14, base + 0x271d, nullptr, 0, base + 13);
        last = RegisterVoiceEntry(self->Table14, base + 0x271e, nullptr, 1, base + 14);
    }
    self->Flag1a = 0;
    return last;
}
GP4_IMPL(0x005ab8d0, VoiceBank_Init, "thiscall(ptr[0x20]:{*bytes, 0x18:u16[0..3]}) -> i32; allocfail=@1")
