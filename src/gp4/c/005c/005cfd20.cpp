#include <gp4/gp4.h>

struct Unknown_005cfd20_Object {
    virtual void Slot00() = 0;
    virtual void Slot04() = 0;
    virtual void Slot08() = 0;
    virtual void Slot0c() = 0;
    virtual void Slot10() = 0;
    virtual void Slot14() = 0;
    virtual void Slot18() = 0;
    virtual void Slot1c() = 0;
};

#pragma pack(push, 1)
struct Unknown_005cfd20 {
    uint8_t Unknown00[0x18];
    void* Buffer18;
    uint8_t Unknown1c[8];
    uint8_t Object24[0x5e0];
    uint8_t Object604[0x5e0];
    uint8_t Objectbe4[0x5e0];
    uint8_t Object11c4[0x5e0];
    uint8_t Object17a4[0x5e0];
};
#pragma pack(pop)

// Frees the buffer at +0x18 (0x00446a60) if set and clears it, then calls virtual slot +0x1c on the five embedded
// objects at +0x24, +0xbe4, +0x604, +0x17a4 and +0x11c4, in that order.
// FUNCTION: GP4 0x005cfd20
void __fastcall FUN_005cfd20(Unknown_005cfd20* self, void* /*edx*/) {
    if (self->Buffer18 != nullptr) {
        gp4::cdecl_<0x00446a60, int>(self->Buffer18);
        self->Buffer18 = nullptr;
    }
    reinterpret_cast<Unknown_005cfd20_Object*>(self->Object24)->Slot1c();
    reinterpret_cast<Unknown_005cfd20_Object*>(self->Objectbe4)->Slot1c();
    reinterpret_cast<Unknown_005cfd20_Object*>(self->Object604)->Slot1c();
    reinterpret_cast<Unknown_005cfd20_Object*>(self->Object17a4)->Slot1c();
    reinterpret_cast<Unknown_005cfd20_Object*>(self->Object11c4)->Slot1c();
}
#define V_ "ptr[0x40]:{0x1c:u32{=0x005cb680}}"
GP4_IMPL(0x005cfd20, FUN_005cfd20, "thiscall(ptr[0x1d90]:{0x18:nptr[0x40]:bytes, 0x24:" V_ ", 0x604:" V_ ", 0xbe4:" V_ ", 0x11c4:" V_ ", 0x17a4:" V_ "}) -> void")
