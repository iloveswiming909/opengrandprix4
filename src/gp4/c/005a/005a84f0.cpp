#include <gp4/gp4.h>

struct Unknown_005a84f0;
typedef int32_t(__fastcall* Unknown_005a84f0_Slot)(Unknown_005a84f0* self, void* edx);

#pragma pack(push, 1)
struct Unknown_005a84f0 {
    Unknown_005a84f0_Slot* Vtable00;
    uint8_t Unknown04[0x30];
    uint16_t Sample34;
    uint8_t Unknown36[0xb4];
    uint16_t Average_ea;
    uint8_t Unknownec[0xc];
    uint16_t History_f8[3];
    uint16_t HistoryIndex_fe;
};
#pragma pack(pop)

// Calls slot 3, records the sample into a 3-entry history, resets the sample, stores the history average, then tail-calls slot 5.
// FUNCTION: GP4 0x005a84f0
int32_t __fastcall FUN_005a84f0(Unknown_005a84f0* self, void* /*edx*/) {
    self->Vtable00[0xc / 4](self, 0);
    self->History_f8[self->HistoryIndex_fe] = self->Sample34;
    self->Average_ea = 0;
    self->HistoryIndex_fe = (uint16_t)(self->HistoryIndex_fe + 1) % 3;
    for (int i = 0; i < 3; i++) {
        self->Average_ea = (uint16_t)(self->Average_ea + self->History_f8[i]);
    }
    self->Sample34 = 0;
    self->Average_ea = (uint16_t)(self->Average_ea / 3);
    return self->Vtable00[0x14 / 4](self, 0);
}
GP4_IMPL(0x005a84f0, FUN_005a84f0, "thiscall(ptr[0x100]:{0:ptr[0x40]:{0xc:u32{=0x005cb680}, 0x14:u32{=0x005cb680}}, 0xfe:u16{=0,1,2}}) -> i32")
