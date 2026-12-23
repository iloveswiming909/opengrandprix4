#include <gp4/gp4.h>
#include <string.h>

#pragma pack(push, 1)
struct Unknown_005af450;
typedef void(__fastcall* Method_005af450)(Unknown_005af450* self, void* edx);
typedef void(__fastcall* IndexMethod_005af450)(Unknown_005af450* self, void* edx, int32_t index);
struct Unknown_005af450_Vtbl {
    uint8_t Unknown00[0x24];
    Method_005af450 Method24;
    Method_005af450 Method28;
    Method_005af450 Method2c;
    uint8_t Unknown30[8];
    IndexMethod_005af450 Method38;
};
struct Unknown_005af450 {
    Unknown_005af450_Vtbl* Vtbl00;
    uint8_t Unknown04[0x10];
    int32_t Count14;
    uint8_t Unknown18[0x18];
    int32_t File30;
};
#pragma pack(pop)

// Saves the mixer settings to the file `name`, resolved for writing against the default base
// path. With `binary` set it writes the binary chunks (the name chunk only when `withNames` is 1),
// otherwise it runs the object's virtual text writers, one call of slot +0x38 per entry counted
// at +0x14. Returns true only when the file cannot be opened.
// FUNCTION: GP4 0x005af450
bool __fastcall FUN_005af450(Unknown_005af450* self, void* /*edx*/, int32_t /*unused*/, const char* name,
                             char binary, char withNames) {
    if (name == 0) {
        return false;
    }
    if (strlen(name) == 0) {
        return false;
    }
    uint32_t previous = gp4::cdecl_<0x004d47f0, uint32_t>();
    gp4::cdecl_<0x004d47d0, uint32_t>(0x009fb2d4u);
    self->File30 = gp4::cdecl_<0x004d4690, int>(name, 1);
    gp4::cdecl_<0x004d47d0, uint32_t>(previous);
    if (self->File30 == 0) {
        return true;
    }
    if (binary == 0) {
        self->Vtbl00->Method2c(self, 0);
        self->Vtbl00->Method28(self, 0);
        for (int32_t i = 0; i < self->Count14; ++i) {
            self->Vtbl00->Method38(self, 0, i);
        }
        self->Vtbl00->Method24(self, 0);
    } else {
        gp4::thiscall_<0x005b05f0, void>(self);
        if (withNames == 1) {
            gp4::thiscall_<0x005b0660, void>(self);
        }
        gp4::thiscall_<0x005b0820, void>(self);
        gp4::thiscall_<0x005b0970, int>(self);
    }
    gp4::cdecl_<0x004d4710, int>(self->File30);
    self->File30 = 0;
    return false;
}
GP4_IMPL(0x005af450, FUN_005af450, "thiscall(ptr[0x40]:{0:ptr[0x40]:{0x24:u32{=0x005cb680}, 0x28:u32{=0x005cb680}, 0x2c:u32{=0x005cb680}, 0x38:u32{=0x0046b3c0}}, 4:u32, 8:i32[-1..3], 0xc:i32[-1..3], 0x10:u32, 0x14:i32[-1..3], 0x20:ptr[0x40]:{0*4/16:ptr[0x20]:bytes, 4*4/16:ptr[0x20]:bytes}, 0x24:ptr[0x10]:{0:ptr[0x20]:{0*8/4:nptr[0x40]:{*bytes, 0x10:u8{0,0x41}, 0x3f:u8{=0}}}, 4:ptr[0x20]:{0*8/4:nptr[0x40]:{*bytes, 0x10:u8{0,0x41}, 0x3f:u8{=0}}}, 8:ptr[0x20]:{0*8/4:nptr[0x40]:{*bytes, 0x10:u8{0,0x41}, 0x3f:u8{=0}}}}, 0x28:ptr[0x20]:bytes, 0x2c:ptr[0x20]:bytes, 0x30:u32}, i32, nptr[0x10]:{0:u8{=0,0x61,0x62}, 1:u8{=0,0x63}}, i32{=0,1,0x100}, i32{=0,1,2,0x101}) -> u8")
