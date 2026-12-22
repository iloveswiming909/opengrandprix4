#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Node_005cf650 {
    int32_t Id00;
    uint8_t Unknown04[4];
    int32_t Value08;
    uint8_t Colour0c[0x44];
    Node_005cf650* Next50;
    int32_t Value54;
};
struct Unknown_005cf650 {
    uint8_t Unknown00[8];
    Node_005cf650* List08;
    Node_005cf650* Cursor0c;
};
#pragma pack(pop)

// Finds the node whose id equals `id` in the list at +8 (cursor kept at +0xc); if found sets its +8 to
// `color`, +0x54 to `value` and unpacks the colour via 0x005cf020 (whose registers the callers read).
// FUNCTION: GP4 0x005cf650
void __cdecl MenuStyle_SetColorById(gp4::Regs* r, int32_t id, int32_t /*unused*/, int32_t color, int32_t value) {
    Unknown_005cf650* self = (Unknown_005cf650*)r->ecx;
    self->Cursor0c = self->List08;
    if (self->Cursor0c != nullptr) {
        r->edx = (uint32_t)id;
        while (self->Cursor0c != nullptr && self->Cursor0c->Id00 != id) {
            self->Cursor0c = self->Cursor0c->Next50;
        }
    }
    r->eax = (uint32_t)(uintptr_t)self->Cursor0c;
    if (self->Cursor0c != nullptr) {
        self->Cursor0c->Value08 = color;
        self->Cursor0c->Value54 = value;
        uint32_t args[2] = {(uint32_t)(uintptr_t)self->Cursor0c->Colour0c, (uint32_t)color};
        gp4::call_regs_stdcall(0x005cf020, *r, args);
    }
}
GP4_IMPL(0x005cf650, MenuStyle_SetColorById, "regs(ecx:ptr[0x40]:{8:nptr[0x60]:{0:u32{=1,2}, 0x50:nptr[0x60]:{0:u32{=1,2}, 0x50:nptr[0x60]:{0:u32{=1,2}, 0x50:u32{=0}}}}}, edx:u32, arg0:i32{=1,2,3}, arg1:i32, arg2:i32, arg3:i32) -> (eax, ecx, edx); pop=16")
