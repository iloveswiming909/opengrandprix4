#include <gp4/gp4.h>

struct Object_005c4d00;
typedef void(__fastcall* Slot_1c)(Object_005c4d00* self, void* /*edx*/);
typedef void*(__fastcall* Slot_00)(Object_005c4d00* self, void* /*edx*/, int32_t flags);

#pragma pack(push, 1)
struct Object_005c4d00 { const uint32_t* Vptr00; };
struct Holder_005c4d00 { Object_005c4d00* First00; Object_005c4d00* Second04; uint32_t Unknown08; };
#pragma pack(pop)

// Releases the two owned objects (virtual slot 0x1c, then the deleting destructor with flag 1) at +4 and then
// +0, clearing each pointer, and zeroes the dword at +8.
// FUNCTION: GP4 0x005c4d00
void __fastcall FUN_005c4d00(Holder_005c4d00* self, void* /*edx*/) {
    if (self->Second04 != nullptr) {
        ((Slot_1c)self->Second04->Vptr00[0x1c / 4])(self->Second04, nullptr);
        if (self->Second04 != nullptr) {
            ((Slot_00)self->Second04->Vptr00[0])(self->Second04, nullptr, 1);
        }
        self->Second04 = nullptr;
    }
    if (self->First00 != nullptr) {
        ((Slot_1c)self->First00->Vptr00[0x1c / 4])(self->First00, nullptr);
        if (self->First00 != nullptr) {
            ((Slot_00)self->First00->Vptr00[0])(self->First00, nullptr, 1);
        }
        self->First00 = nullptr;
    }
    self->Unknown08 = 0;

}
GP4_IMPL(0x005c4d00, FUN_005c4d00, "thiscall(ptr[0x40]:{0:nptr[0x40]:{0:ptr[0x40]:{0:u32{=0x0046b3c0}, 0x1c:u32{=0x005cb680}}}, 4:nptr[0x40]:{0:ptr[0x40]:{0:u32{=0x0046b3c0}, 0x1c:u32{=0x005cb680}}}}) -> void")
