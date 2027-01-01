#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Screen_005b6ee0 {
    uint8_t Unknown00[0x20];
    uint32_t Id20;
    float Width24;
    float Height28;
    int32_t Placement2c;
    uint32_t X30;
    uint32_t Y34;
};
struct Ui_005b6ee0 {
    uint8_t Unknown00[8];
    Screen_005b6ee0* Current08;
    uint8_t Unknown0c[0x26bc];
    void* Overlay26c8;
};
#pragma pack(pop)

#define g_apGuiScreenById GP4_ARRAY(Screen_005b6ee0*, 0x00b35afc)
#define DAT_00b36aa0      GP4_ARRAY(uint8_t, 0x00b36aa0)   // history list of opened screens
#define DAT_00b2ea18      GP4_ARRAY(uint8_t, 0x00b2ea18)   // event queue
#define DAT_005fa0cc      GP4_GLOBAL(float, 0x005fa0cc)
#define DAT_005fa0d0      GP4_GLOBAL(float, 0x005fa0d0)

// Makes the screen with this id the current one, at (x, y) when placement is 1 and centred otherwise, closes the
// overlay's gadget, opens the screen (0x005c12c0), records it in the history list and queues event 0xb for it.
// Callers read edx, which is what the event call leaves.
// FUNCTION: GP4 0x005b6ee0
void __cdecl FUN_005b6ee0(gp4::Regs* r, int32_t screenId, int32_t placement, uint32_t x, uint32_t y) {
    using namespace gp4::x87;
    Ui_005b6ee0* self = reinterpret_cast<Ui_005b6ee0*>(r->ecx);
    self->Current08 = g_apGuiScreenById[screenId];
    self->Current08->Placement2c = placement;
    if (placement == 1) {
        self->Current08->X30 = x;
        self->Current08->Y34 = y;
    } else {
        *reinterpret_cast<float*>(&self->Current08->X30) =
            narrow_f32((ext_f32(DAT_005fa0d0) - ext_f32(self->Current08->Width24)) * ext_f32(DAT_005fa0cc));
        *reinterpret_cast<float*>(&self->Current08->Y34) =
            narrow_f32((ext_f32(DAT_005fa0d0) - ext_f32(self->Current08->Height28)) * ext_f32(DAT_005fa0cc));
    }
    gp4::thiscall_<0x005c2010, void>(self->Overlay26c8);
    gp4::thiscall_<0x005c12c0, void>(self->Current08);
    gp4::thiscall_<0x005bb260, void>(DAT_00b36aa0, screenId);
    r->edx = static_cast<uint32_t>(
        gp4::thiscall_<0x005b7bf0, uint64_t>(DAT_00b2ea18, 0xb, self->Current08->Id20, 0, 0, 0) >> 32);
}
GP4_IMPL(0x005b6ee0, FUN_005b6ee0, "regs(ecx:ptr[0x2700]:{8:u32, 0x26c8:ptr[0x80]:layout=screen_005c12c0}, arg0:i32[0..2], arg1:i32{=0,1,1,2}, arg2:f32{=0.0,0.25,0.5,-1.0}, arg3:f32{=0.0,0.25,0.5,-1.0}) -> (edx); pop=16; cases=120; wall=1800; globals=layout=fontmgr_00b2ec28+fontstyles_00b36ab8+d3ddev_00b2e808+menustate_00b3d52c; comfail=off")
