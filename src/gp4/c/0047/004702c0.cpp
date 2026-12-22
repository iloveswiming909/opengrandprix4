#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004702c0 {
    uint8_t Unknown00[0xa6e];
    uint8_t Flag0a6e;
    uint8_t Pad0a6f;
    uint8_t Flag0a70;
    uint8_t Pad0a71;
    uint8_t Flag0a72;
    uint8_t Pad0a73;
    uint8_t Flag0a74;
    uint8_t Pad0a75;
    uint8_t Flag0a76;
    uint8_t Pad0a77;
    uint8_t Flag0a78;
    uint8_t Pad0a79;
    uint8_t Flag0a7a;
    uint8_t Pad0a7b;
    uint8_t Flag0a7c;
    uint8_t Pad0a7d;
    uint8_t Flag0a7e;
    uint8_t Pad0a7f;
    uint8_t Flag0a80;
};
#pragma pack(pop)

#define playerDynamicData GP4_GLOBAL(uint32_t, 0x0066d820)
#define g_dwView_CockpitCarPtr GP4_GLOBAL(uint32_t, 0x00679d2c)
#define g_dwBridgeVar_87C GP4_GLOBAL(uint32_t, 0x00a6987c)

// Decodes a button bit mask into the per-button flags (-1 = none; only for the matching player).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_dwBridgeVar_87C, g_dwView_CockpitCarPtr.
// FUNCTION: GP4 0x004702c0
void __fastcall Cockpit_DecodeButtonMask(Unknown_004702c0* self, void* /*edx*/, uint32_t mask) {
    self->Flag0a6e = 0;
    self->Flag0a70 = 0;
    self->Flag0a72 = 0;
    self->Flag0a74 = 0;
    self->Flag0a76 = 0;
    self->Flag0a78 = 0;
    self->Flag0a7a = 0;
    self->Flag0a7c = 0;
    self->Flag0a7e = 0;
    self->Flag0a80 = 0;
    if (mask != 0xffffffffu && playerDynamicData == g_dwView_CockpitCarPtr) {
        if (mask & 1) self->Flag0a6e = 1;
        if (mask & 2) self->Flag0a70 = 1;
        if (mask & 4) self->Flag0a72 = 1;
        if (mask & 8) self->Flag0a74 = 1;
        if (mask & 0x10) self->Flag0a76 = 1;
        if (mask & 0x20) self->Flag0a78 = 1;
        if (mask & 0x40) self->Flag0a7e = 1;
        if (static_cast<int8_t>(mask) < 0) {
            gp4::Regs r{};
            gp4::call_regs(0x00515bd9, r);
            if (g_dwBridgeVar_87C == 1) {
                self->Flag0a80 = 1;
            } else {
                self->Flag0a7a = 1;
            }
        }
        if (mask & 0x100) self->Flag0a7c = 1;
    }
}
GP4_IMPL(0x004702c0, Cockpit_DecodeButtonMask, "thiscall(ptr[0xa90]:bytes, i32{=0xffffffff,0,1,2,4,8,0x10,0x20,0x40,0x80,0x100,0x1ff,0x7f,0xff,0x180}) -> void; globals=layout=carbg_0066fef0+state_0044334d; gfields={0x0066d820:u32{=0,1}, 0x00679d2c:u32{=0,1}}")
