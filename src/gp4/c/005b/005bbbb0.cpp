#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005bbbb0 {
    uint8_t Unknown00[4];
    int32_t Handle04;
};
#pragma pack(pop)

// Writes one tagged value to the stream at +4: the type, the id, then the payload by type.
// FUNCTION: GP4 0x005bbbb0
uint8_t __fastcall FUN_005bbbb0(Unknown_005bbbb0* self, void* /*edx*/, int32_t id, int32_t type, const uint16_t* data) {
    if (self->Handle04 == 0) {
        return 0;
    }
    gp4::cdecl_<0x005c2910, int>(&type, 4, 1, self->Handle04);
    gp4::cdecl_<0x005c2910, int>(&id, 4, 1, self->Handle04);
    switch (type) {
    case 1:
    case 4:
        gp4::cdecl_<0x005c2910, int>(data, 4, 1, self->Handle04);
        return 1;
    case 2:
        gp4::cdecl_<0x005c2910, int>(data, 4, 1, self->Handle04);
        return 1;
    case 5:
        gp4::cdecl_<0x005c2910, int>(data, 1, 1, self->Handle04);
        return 1;
    case 3:
        while (*data != 0) {
            gp4::cdecl_<0x005c2910, int>(data, 2, 1, self->Handle04);
            data++;
        }
        gp4::cdecl_<0x005c2910, int>(data, 2, 1, self->Handle04);
        break;
    }
    return 1;
}
GP4_IMPL(0x005bbbb0, FUN_005bbbb0, "thiscall(ptr[0x100]:{4:u32[0..7]}, i32, i32[0..7], ptr[0x20]:{0:u16{=0,0x41},2:u16{=0,0x42},4:u16{=0}}) -> u8; gfields={0x00b476f8*8/4:ptr[0x40]:{0:ptr[0x400]:bytes, 4:u32{=0x200}, 8:ptr[0x400]:bytes, 0xc:u32{=0x10a}, 0x18:u32{=0x400}}}")
