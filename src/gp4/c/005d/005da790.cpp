#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005da790 { void* Unknown00; uint8_t Unknown04[0x34]; int32_t Unknown38; int32_t Unknown3C; };
#pragma pack(pop)

typedef void (__stdcall* BinkGoto_t)(void*, uint32_t, int32_t);

// Sets +0x3c to 1 and +0x38 to 0, then seeks the Bink video at +0 to frame 1.
// FUNCTION: GP4 0x005da790
void __fastcall FUN_005da790(Unknown_005da790* self, void* /*edx*/) {
    void* bink = self->Unknown00;
    self->Unknown3C = 1;
    self->Unknown38 = 0;
    GP4_IAT(BinkGoto_t, 0x005f03d0)(bink, 1, 0);
}
GP4_IMPL(0x005da790, FUN_005da790, "thiscall(ptr[0x100]:bytes) -> void; emu=skip:win32 _BinkGoto@12")
