#include <gp4/gp4.h>

struct Unknown_005bb4d0_Sub;
typedef void(__fastcall* Unknown_005bb4d0_Slot)(Unknown_005bb4d0_Sub* self, void* edx);

#pragma pack(push, 1)
struct Unknown_005bb4d0_Sub {
    const Unknown_005bb4d0_Slot* Vtable00;
};
struct Unknown_005bb4d0 {
    uint8_t Unknown00[0x40];
    Unknown_005bb4d0_Sub Sub40;
    uint8_t Unknown44[0x5f4];
    uint8_t Loaded638;
};
#pragma pack(pop)

// Destructor body: when the flag at +0x638 is set, releases the image buffer, calls virtual slot +0x1c of the
// member at +0x40 and clears the flag; then destroys that member (0x005bd470) and the base (0x005ae990).
// FUNCTION: GP4 0x005bb4d0
void __fastcall FUN_005bb4d0(Unknown_005bb4d0* self) {
    if (self->Loaded638 != 0) {
        gp4::thiscall_<0x005cd720, int>(self);
        self->Sub40.Vtable00[7](&self->Sub40, nullptr);
        self->Loaded638 = 0;
    }
    gp4::thiscall_<0x005bd470, void>(&self->Sub40);
    gp4::thiscall_<0x005ae990, void>(self);
}
#define V_ "ptr[0x40]:{0x1c:u32{=0x005cb680}}"
#define H_ "nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}"
GP4_IMPL(0x005bb4d0, FUN_005bb4d0, "thiscall(ptr[0x640]:{0*4/4:nptr[16]:com=IDirect3DVertexBuffer8, 0x14:u32{=0,1,2}, 0x1c:nptr[0x40]:bytes, 0x40:ptr[0x40]:{0x1c:u32{=0x005cb680}}, 0x110:" H_ ", 0x19c:u8{=0}, 0x198:nptr[0x1d90]:{0x18:nptr[0x40]:bytes, 0x24:" V_ ", 0x604:" V_ ", 0xbe4:" V_ ", 0x11c4:" V_ ", 0x17a4:" V_ "}, 0x1b0:u32{=0}, 0x178:u32{=0}, 0x60c:u32{=0}, 0x1b4:nptr[0x40]:{0x10:" H_ ", 0x14:" H_ ", 0x18:nptr[0x40]:{0x10:" H_ ", 0x14:" H_ ", 0x18:u32{=0}}}, 0x638:u8{=0,1}}) -> void; globals=layout=d3ddev_00b2e808; comfail=off")
