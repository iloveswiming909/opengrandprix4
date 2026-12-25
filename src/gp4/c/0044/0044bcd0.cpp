#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_0044bcd0_Entry {
    void* Object00;
    uint8_t Unknown04[0x4c - 4];
};
struct Unknown_0044bcd0_Table {
    uint8_t Unknown00[0x44];
    Unknown_0044bcd0_Entry Entries44[1];
};
struct Unknown_0044bcd0_Owner {
    uint8_t Unknown00[0x24];
    Unknown_0044bcd0_Table* Table24;
};
#pragma pack(pop)

// COM-convention method in vtable slot 9 (+0x24); the interface is not identified.
typedef int32_t(__stdcall* Unknown_0044bcd0_Method)(void*, void*);

// Flushes the queued draw items, then calls slot 9 of the selected entry's object with `arg`.
// Returns whether that call succeeded (HRESULT >= 0).
// FUNCTION: GP4 0x0044bcd0
uint8_t __fastcall FUN_0044bcd0(uint8_t* self, void* /*edx*/, void* arg) {
    Unknown_0044bcd0_Owner* owner = *reinterpret_cast<Unknown_0044bcd0_Owner**>(self + 4);
    void* object = owner->Table24->Entries44[*reinterpret_cast<uint32_t*>(self + 0x24bc)].Object00;
    gp4::thiscall_<0x0044c080, void>(self);
    Unknown_0044bcd0_Method method = (*reinterpret_cast<Unknown_0044bcd0_Method**>(object))[9];
    return method(object, arg) >= 0;
}
GP4_IMPL(0x0044bcd0, FUN_0044bcd0, "thiscall(ptr[0x24c0]:{4:ptr[0x28]:{0x24:ptr[0xe0]:{0x44:ptr[16]:com=IDirectSoundBuffer, 0x90:ptr[16]:com=IDirectSoundBuffer}}, 0x24a8:u32{=0}, 0x24bc:u32{=0,1}}, ptr[0x40]:bytes) -> u8")
