#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004bea10_Owner {
    uint8_t Unknown00[4];
    void* Handles04;
};
struct Unknown_004bea10 {
    Unknown_004bea10_Owner* Owner00;
    uint8_t Unknown04[0x20];
    int32_t Count24;
    int32_t Count28;
    int32_t Count2c;
    int32_t Handle30;
    int32_t Handle34;
    int32_t Handle38;
    uint8_t Slot3c[4];
    uint8_t Slot40[4];
    int32_t Count44;
    int32_t Count48;
    int32_t Count4c;
    int32_t Handle50;
    int32_t Handle54;
    int32_t Handle58;
    uint8_t Slot5c[4];
    uint8_t Slot60[4];
};
#pragma pack(pop)

// Releases the handles held at +0x30/+0x34/+0x38 and (when set) +0x50/+0x54/+0x58 through 0x00451220
// on the handle manager at Owner00->Handles04, resets them to -1 and zeroes their counters, then
// releases the four slots at +0x5c, +0x60, +0x3c and +0x40 through 0x0044f350 / 0x0044f3d0.
// FUNCTION: GP4 0x004bea10
void __fastcall HandleSet_Release(Unknown_004bea10* self) {
    gp4::thiscall_<0x00451220, int>(self->Owner00->Handles04, self->Handle30);
    self->Handle30 = -1;
    self->Count24 = 0;
    gp4::thiscall_<0x00451220, int>(self->Owner00->Handles04, self->Handle34);
    self->Handle34 = -1;
    self->Count28 = 0;
    gp4::thiscall_<0x00451220, int>(self->Owner00->Handles04, self->Handle38);
    self->Handle38 = -1;
    self->Count2c = 0;
    if (self->Handle50 != -1) {
        gp4::thiscall_<0x00451220, int>(self->Owner00->Handles04, self->Handle50);
        self->Handle50 = -1;
        self->Count44 = 0;
    }
    if (self->Handle54 != -1) {
        gp4::thiscall_<0x00451220, int>(self->Owner00->Handles04, self->Handle54);
        self->Handle54 = -1;
        self->Count48 = 0;
    }
    if (self->Handle58 != -1) {
        gp4::thiscall_<0x00451220, int>(self->Owner00->Handles04, self->Handle58);
        self->Handle58 = -1;
        self->Count4c = 0;
    }
    gp4::thiscall_<0x0044f350, int>(self->Owner00->Handles04, self->Slot5c);
    gp4::thiscall_<0x0044f3d0, int>(self->Owner00->Handles04, self->Slot60);
    gp4::thiscall_<0x0044f350, int>(self->Owner00->Handles04, self->Slot3c);
    gp4::thiscall_<0x0044f350, int>(self->Owner00->Handles04, self->Slot40);
}
GP4_IMPL(0x004bea10, HandleSet_Release, "thiscall(ptr[0x100]:{0:ptr[0x10]:{4:ptr[0xba0]:{0xb80:u32{=0,1,2,3}, 0xb84:u32[0..3], 0xb90:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}}, 0xb94:ptr[0x40]:{8:u32{=0,0x00a58b88}, 0x14:u32{=0,0x00a58b88}, 0x20:u32{=0,0x00a58b88}}, 0x24:ptr[0xa0]:{0*2/0x4c:u32{=0,1,2}, 4*2/0x4c:nptr[0x10]:bytes, 0x38*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x40*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x44*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}}}}, 0x30:i32{=-1,0,1}, 0x34:i32{=-1,0,1}, 0x38:i32{=-1,0,1}, 0x50:i32{=-1,0,1}, 0x54:i32{=-1,0,1}, 0x58:i32{=-1,0,1}, 0x3c:u32{=0x00a80100,0x00a80200,0x00a80400,0}, 0x40:u32{=0x00a80100,0x00a80200,0x00a80400,0}, 0x5c:u32{=0x00a80100,0x00a80200,0x00a80400,0}, 0x60:u32{=0,0x00a58b88}}) -> void; gfields={0x00a80000*0x500/1:u8, 0x00a80100:u32{=0x00a80300}, 0x00a80200:u32{=0x00a80300}, 0x00a80308:u32{=0x0046b3c0}, 0x00a58b88:ptr[0x40]:{8:u32{=0x0046b3c0}}}")
