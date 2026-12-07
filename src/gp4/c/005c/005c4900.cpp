#include <gp4/gp4.h>

struct Object_005c4900;
typedef int32_t(__fastcall* Slot_08)(Object_005c4900* self, void* /*edx*/);

#pragma pack(push, 1)
struct Object_005c4900 { const uint32_t* Vptr00; };
struct Unknown_005c4900 { Object_005c4900* First00; Object_005c4900* Second04; uint8_t Unknown08[0xf8]; };
#pragma pack(pop)

// Calls virtual slot 8 of the object at +0 and then (tail jump) of the object at +4, skipping null ones.
// FUNCTION: GP4 0x005c4900
void __fastcall FUN_005c4900(Unknown_005c4900* self, void* /*edx*/) {
    if (self->First00 != nullptr) {
        ((Slot_08)self->First00->Vptr00[8 / 4])(self->First00, nullptr);
    }
    if (self->Second04 != nullptr) {
        ((Slot_08)self->Second04->Vptr00[8 / 4])(self->Second04, nullptr);
    }
}
GP4_IMPL(0x005c4900, FUN_005c4900, "thiscall(ptr[0x100]:{0:nptr[0x40]:{0:ptr[0x50]:{8:u32{=0x005cb680}}}, 4:nptr[0x40]:{0:ptr[0x50]:{8:u32{=0x005cb680}}}}) -> void")
