#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005bd0f0 {
    uint8_t Unknown00[0xa4];
    uint32_t* List_a4;
    uint8_t Member_a8[0x20];
};
#pragma pack(pop)

// Destructor body: frees every node of the list at +0xa4, then runs the member and base teardown.
// The last callee leaves edx, which callers read, so it is called with its registers.
// FUNCTION: GP4 0x005bd0f0
void __cdecl FUN_005bd0f0(gp4::Regs* r) {
    Unknown_005bd0f0* self = reinterpret_cast<Unknown_005bd0f0*>(r->ecx);
    uint32_t* node;
    uint32_t edx = r->edx;
    while ((node = self->List_a4) != nullptr) {
        self->List_a4 = reinterpret_cast<uint32_t*>(*node);
        gp4::thiscall_<0x005ae990, void>(node);
        edx = static_cast<uint32_t>(gp4::cdecl_<0x00446a60, uint64_t>(node) >> 32);
    }
    gp4::Regs c = {};
    c.ecx = r->ecx;
    c.edx = edx;
    gp4::call_regs(0x005c8c30, c);
    c.ecx = r->ecx + 0xa8;
    gp4::call_regs(0x005ae990, c);
    c.ecx = r->ecx;
    gp4::call_regs(0x005c7d90, c);
    r->edx = c.edx;
}
GP4_IMPL(0x005bd0f0, FUN_005bd0f0, "regs(edx:u32, ecx:ptr[0x100]:{4:nptr[16]:com=IDirectInputDevice8A, 0xc:nptr[0x84]+4:{0:u32[0..3]}, 0xa4:nptr[0x40]:{0:nptr[0x40]:{0:u32{=0}}}}) -> (edx); gfields={0x00b2e80c:u32{=0,1,1}}")
