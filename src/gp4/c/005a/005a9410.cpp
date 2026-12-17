#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005a9410 { const uint32_t* Vptr00; uint8_t Unknown04[0x48]; int32_t Mode4c; uint8_t Unknown50[0xb0]; uint32_t Dst[12]; uint32_t Src[12]; };
#pragma pack(pop)

// FUNCTION: GP4 0x005a9410
int32_t __fastcall FUN_005a9410(Unknown_005a9410* self, void* /*edx*/) {
    int32_t mode = self->Mode4c;
    if (mode == 0) {
        return 1;
    }
    // Dst = [0x100..0x12c), Src = [0x130..0x15c)
    for (int i = 0; i < 3; i++) self->Dst[i] = self->Src[i];
    for (int i = 0; i < 3; i++) self->Dst[9 + i] = self->Src[9 + i];
    for (int i = 0; i < 3; i++) self->Dst[3 + i] = self->Src[3 + i];
    for (int i = 0; i < 3; i++) self->Dst[6 + i] = self->Src[6 + i];
    typedef int32_t(__fastcall * Slot)(Unknown_005a9410*, void*);
    if (mode == 1) return ((Slot)self->Vptr00[0xe8 / 4])(self, nullptr);
    if (mode == 2) return ((Slot)self->Vptr00[0xec / 4])(self, nullptr);
    if (mode == 4) return ((Slot)self->Vptr00[0xf0 / 4])(self, nullptr);
    return 1;
}
GP4_IMPL(0x005a9410, FUN_005a9410, "thiscall(ptr[0x170]:{0:ptr[0x100]:{0xe8:u32{=0x00446ae0}, 0xec:u32{=0x004480e0}, 0xf0:u32{=0x00449010}}, 0x4c:i32{=0,1,2,3,4,5,-1}}) -> i32")
