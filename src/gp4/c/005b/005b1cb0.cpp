#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005b1cb0 { uint8_t Unknown00[4]; uint16_t Count04; };
struct Unknown_005b1cb0_Entry {
    uint8_t Unknown00[0x7d];
    uint8_t Flag7d;
    uint8_t Unknown7e[0x2a];
    void* Block0a8;
};
#pragma pack(pop)

// For every index below the word at +4, looks the entry up (0x005b1b70); when it exists, its byte +0x7d is zero
// and the pointer at +0xa8 is set, frees that block (0x00446a60) and runs 0x005aae40 on the entry with 0.
// Returns 0.
// FUNCTION: GP4 0x005b1cb0
int32_t __fastcall FUN_005b1cb0(Unknown_005b1cb0* self, void* /*edx*/) {
    uint16_t i = 0;
    while (i < self->Count04) {
        Unknown_005b1cb0_Entry* entry = (Unknown_005b1cb0_Entry*)gp4::thiscall_<0x005b1b70, int32_t>(self, (int32_t)i);
        if (entry != nullptr && entry->Flag7d == 0 && entry->Block0a8 != nullptr) {
            gp4::cdecl_<0x00446a60, int32_t>(entry->Block0a8);
            gp4::thiscall_<0x005aae40, int32_t>(entry, 0);
        }
        i = i + 1;
    }
    return 0;
}
GP4_IMPL(0x005b1cb0, FUN_005b1cb0, "thiscall(ptr[0x20]:{4:u16[0..3], 8:ptr[0x18]:{0:u32{=0x005f9a10}, 4:u16[0..8], 6:u16[0..3], 8:ptr[0x10]:{0*4/4:nptr[0x100]:{0x1c:ptr[656]:layout=sound_005f9eb8, 0x3b:u8{=0}, 0x54:u16{=0xffff,0,1,2}, 0x56:u8{=0,1,2}, 0x7d:u8{=0,1}, 0xa8:nptr[0x40]:bytes}}, 0xc:ptr[0x20]:bytes}}) -> i32")
