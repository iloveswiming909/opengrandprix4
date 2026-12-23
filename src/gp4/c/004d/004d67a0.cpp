#include <gp4/gp4.h>

typedef void(__fastcall* Method_t)(void* obj, void* edx);

static Method_t Slot(void* obj, int off) {
    return *reinterpret_cast<Method_t*>(*reinterpret_cast<uint8_t**>(obj) + off);
}

// Every 0x11th call, once the object at +0x228 exists, advances the music track and then calls
// slot 0x58 of the object at +0x238.
// FUNCTION: GP4 0x004d67a0
void __fastcall FUN_004d67a0(uint8_t* self, void* /*edx*/) {
    gp4::cdecl_<0x005ae990, void>();
    void* obj = *reinterpret_cast<void**>(self + 0x238);
    if (obj == nullptr) {
        return;
    }
    if (self[8] == 1) {
        Slot(obj, 0x148)(obj, nullptr);
    }
    uint16_t& ticks = *reinterpret_cast<uint16_t*>(self + 6);
    ++ticks;
    if (ticks <= 0x10) {
        return;
    }
    void* music = *reinterpret_cast<void**>(self + 0x228);
    ticks = 0;
    if (music == nullptr) {
        return;
    }
    gp4::thiscall_<0x004d22a0, int>(music);
    obj = *reinterpret_cast<void**>(self + 0x238);
    if (obj != nullptr) {
        Slot(obj, 0x58)(obj, nullptr);
    }
}
GP4_IMPL(0x004d67a0, FUN_004d67a0, "thiscall(ptr[0x240]:{6:u16{=0,1,0xf,0x10,0x11,0xffff}, 8:u8{=0,1}, 0x228:nptr[0x100]:bytes, 0x238:nptr[0x10]:{0:ptr[0x150]:{0x58:u32{=0x005cb680}, 0x148:u32{=0x005cb680}}}}) -> void")
