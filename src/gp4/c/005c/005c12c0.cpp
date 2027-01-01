#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Gadget_005c12c0 {
    const uint32_t* Vtable00;
    uint8_t Unknown04[8];
    Gadget_005c12c0* Next0c;
    uint8_t Unknown10[0x20];
    int32_t Type30;
};
struct Screen_005c12c0 {
    uint8_t Unknown00[0xc];
    void* Actions0c;
    int32_t Mode10;
    Gadget_005c12c0* Default14;
    Gadget_005c12c0* Gadgets18;
    Gadget_005c12c0* Current1c;
    uint8_t Unknown20[8];
    uint32_t Height28;
    uint8_t Unknown2c[0x40];
    uint8_t AutoHeight6c;
};
#pragma pack(pop)

#define DAT_00b348e8 GP4_ARRAY(uint8_t, 0x00b348e8)   // timer object 0x005bb9d0 restarts

// Opens a menu screen: lays every gadget out (virtual slot 17 returns its height), takes the largest height for
// an auto-height screen, closes the current gadget, runs the screen's opening actions (0x005d1fa0), selects the
// first gadget unless the actions did, and restarts the menu timer. Callers read edx, which is what the timer
// call 0x005bb9d0 leaves (the high half of its result).
// FUNCTION: GP4 0x005c12c0
int64_t __fastcall FUN_005c12c0(Screen_005c12c0* self, void* /*edx*/) {
    using namespace gp4::x87;
    bool selected = false;
    float height = 0.0f;
    for (Gadget_005c12c0* gadget = self->Gadgets18; gadget != nullptr; gadget = gadget->Next0c) {
        gp4::Regs c = {};
        c.ecx = reinterpret_cast<uint32_t>(gadget);
        c.st_out = 1;
        gp4::call_regs(gadget->Vtable00[0x44 / 4], c);
        const Ext own = out_st(c, 0);
        if ((fcom(own, ext_f32(height)) & 0x4100) == 0) {
            height = narrow_f32(own);
        }
    }
    if (self->AutoHeight6c != 0) {
        self->Height28 = *reinterpret_cast<uint32_t*>(&height);
    }
    gp4::thiscall_<0x005c2010, void>(self);
    if (self->Actions0c != nullptr) {
        if (static_cast<uint8_t>(gp4::thiscall_<0x005d1fa0, uint32_t>(self->Actions0c, 1, 1)) != 0) {
            selected = true;
            self->Default14 = self->Current1c;
        }
    }
    if (self->Mode10 != 1) {
        if (!selected) {
            gp4::thiscall_<0x005c20b0, void>(self);
        }
        Gadget_005c12c0* current = self->Current1c;
        if (current != nullptr && current->Type30 == 3) {
            gp4::thiscall_<0x005bfc20, void>(current);
        }
    }
    return gp4::thiscall_<0x005bb9d0, int64_t>(DAT_00b348e8);
}
GP4_IMPL(0x005c12c0, FUN_005c12c0, "thiscall(ptr[0x80]:layout=screen_005c12c0) -> i64; cases=200; wall=1800; globals=layout=fontmgr_00b2ec28+fontstyles_00b36ab8+d3ddev_00b2e808+menustate_00b3d52c; comfail=off")
