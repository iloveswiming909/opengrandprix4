#include <gp4/gp4.h>

typedef int32_t(__fastcall* Slot_t)(void* self, void* edx);

// Calls virtual slot 0x30, then 0x005ae990, then tail-calls virtual slot 0x10 on the same object.
// FUNCTION: GP4 0x004caf10
void __fastcall FUN_004caf10(void* self, void* edx) {
    uint8_t* vtbl = *(uint8_t**)self;
    (*(Slot_t*)(vtbl + 0x30))(self, edx);
    ((Slot_t)0x005ae990)(self, edx);
    vtbl = *(uint8_t**)self;
    (*(Slot_t*)(vtbl + 0x10))(self, vtbl);
}
GP4_IMPL(0x004caf10, FUN_004caf10, "thiscall(ptr[0x100]:{0:ptr[0x40]:{0x10:u32{=0x005cb680}, 0x30:u32{=0x005cb680}}}) -> void")
