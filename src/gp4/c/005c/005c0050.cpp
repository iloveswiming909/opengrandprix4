#include <gp4/gp4.h>

#pragma pack(push, 1)
struct MenuText_005c0050 {
    struct Methods {
        void* Unknown00[7];
        void(__fastcall* Release1c)(MenuText_005c0050*, void*);
        void* Unknown20[9];
        float(__fastcall* Draw44)(MenuText_005c0050*, void*);
    };
    const Methods* methods;
    uint8_t Unknown04[0x24];
    uint32_t number28;
    uint8_t Unknown2c[0x20];
    int32_t state4c;
    uint8_t Unknown50[0x4c];
    void* effects9c[48];  // one for each state
    uint8_t released15c;
    uint8_t Unknown15d[0x1b];
    uint32_t text178;
};
#pragma pack(pop)
static_assert(sizeof(MenuText_005c0050) == 0x17c, "layout");

enum { kStateShown = 2, kStateChanged = 3, kEffectSelected = 5 };

// Draws the text of a menu item again after a change, and starts the effect of its state.
// FUNCTION: GP4 0x005c0050
void __fastcall FUN_005c0050(MenuText_005c0050* self, void* /*edx*/)
{
    const int32_t state = self->state4c;
    if (!gp4::thiscall_<0x005baee0, bool>(reinterpret_cast<void*>(0x00b308d8), self->text178)) return;
    self->released15c = 0;
    self->methods->Release1c(self, nullptr);
    self->methods->Draw44(self, nullptr);
    self->released15c = 1;
    self->state4c = state == kStateShown ? static_cast<int32_t>(kStateChanged) : state;
    if (void* effect = self->effects9c[self->state4c]) gp4::thiscall_<0x005c3aa0, void>(effect, self, 1);
    gp4::thiscall_<0x005be310, void>(self, 0);
    if (GP4_GLOBAL(uint32_t, 0x00b47650) == self->number28) {
        if (void* effect = self->effects9c[kEffectSelected]) gp4::thiscall_<0x005c3aa0, void>(effect, self, 1);
    }
}
GP4_IMPL(0x005c0050, FUN_005c0050, "thiscall(ptr[0x180]:{*bytes, 0:u32{=0x005fa138}, 0x28:u32{=0,1}, 0x4c:i32{=0,1,2,2,3,7}, 0x9c*13/4:u32{=0,0x00a30000,0x00a30100}}) -> void; gfields={0x00b47650:u32{=0,1}}; model=0x5baee0+0x5be0e0+0x5bd540+0x5c3aa0+0x5be310")
