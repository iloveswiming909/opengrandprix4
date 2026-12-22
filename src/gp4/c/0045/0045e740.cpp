#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_0045e740 {
    uint8_t Unknown00[4];
    void* Child04;
    uint8_t Unknown08[0x14];
    int32_t Index1c;
    uint8_t Unknown20[0x20];
    int32_t Handle40;
    uint8_t Entries44[1];
};
#pragma pack(pop)

// Calls 0x0044c4c0(1) on the child at +4, releases the 0x18-byte entry selected by +0x1c through 0x0044cad0
// unless the handle at +0x40 is -1, then resets that handle to -1.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0045e740
void __fastcall EndAndPopViewportRender(Unknown_0045e740* self, void* /*edx*/) {
    gp4::thiscall_<0x0044c4c0, void>(self->Child04, 1);
    if (self->Handle40 != -1) {
        gp4::thiscall_<0x0044cad0, void>(self->Child04, self->Entries44 + self->Index1c * 0x18);
    }
    self->Handle40 = -1;
}
GP4_IMPL(0x0045e740, EndAndPopViewportRender, "thiscall(ptr[0x100]:{4:ptr[0x2500]:{8:ptr[16]:com=IDirect3DDevice8, 0x24b9:u8{=0}}, 0x1c:i32[0..3], 0x40:i32{=-1,0,1}}) -> void")
