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
// Callers can read edx after the call, so edx is passed along and returned with eax as the original leaves it.
// FUNCTION: GP4 0x005cfd20
uint64_t __fastcall FUN_005cfd20(Unknown_005cfd20* self, uint32_t edx)  {
    if (self->Buffer18 != nullptr) {
        edx = static_cast<uint32_t>(gp4::cdecl_<0x00446a60, uint64_t>(self->Buffer18) >> 32);
        self->Buffer18 = nullptr;
    }
    typedef uint64_t(__fastcall* Slot1c_t)(void*, uint32_t);
    const Slot1c_t* vtable = *reinterpret_cast<const Slot1c_t**>(self->Object24);
    vtable[0x1c / 4](self->Object24, edx);
    vtable = *reinterpret_cast<const Slot1c_t**>(self->Objectbe4);
    edx = static_cast<uint32_t>(vtable[0x1c / 4](self->Objectbe4, reinterpret_cast<uint32_t>(vtable)) >> 32);
    vtable = *reinterpret_cast<const Slot1c_t**>(self->Object604);
    vtable[0x1c / 4](self->Object604, edx);
    vtable = *reinterpret_cast<const Slot1c_t**>(self->Object17a4);
    edx = static_cast<uint32_t>(vtable[0x1c / 4](self->Object17a4, reinterpret_cast<uint32_t>(vtable)) >> 32);
    vtable = *reinterpret_cast<const Slot1c_t**>(self->Object11c4);
    return vtable[0x1c / 4](self->Object11c4, edx);
}
#define V_ "ptr[0x40]:{0x1c:u32{=0x005cb680}}"
GP4_IMPL(0x005cfd20, FUN_005cfd20, "thiscall(ptr[0x1d90]:{0x18:nptr[0x40]:bytes, 0x24:" V_ ", 0x604:" V_ ", 0xbe4:" V_ ", 0x11c4:" V_ ", 0x17a4:" V_ "}) -> void")
