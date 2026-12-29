#include <gp4/gp4.h>
#include <string.h>

#pragma pack(push, 1)
struct MenuManager_005b64b0 {
    uint8_t Unknown00[0x660];
    char* LanguageName660;
};
#pragma pack(pop)

#define DAT_00b36ac0 GP4_ARRAY(uint8_t, 0x00b36ac0)  // the table of menu texts

// Switches the menu to another language: releases the texts, loads those of the new language, or those of
// the old one again when the new file cannot be opened, and keeps the new name.
// Callers can read edx after the call; the string copy leaves the size of the name there.
// FUNCTION: GP4 0x005b64b0
uint64_t __fastcall Menu_SetLanguage(MenuManager_005b64b0* self, void* /*edx*/, const char* language) {
    gp4::thiscall_<0x005b8e10, void>(DAT_00b36ac0, 0);
    if (gp4::thiscall_<0x005b90e0, char>(DAT_00b36ac0, language) == 0) {
        gp4::thiscall_<0x005b90e0, char>(DAT_00b36ac0, static_cast<const char*>(self->LanguageName660));
    }
    const uint32_t size = strlen(language) + 1;
    memcpy(self->LanguageName660, language, size);
    return static_cast<uint64_t>(size) << 32;
}
// The text file holds 16-bit characters: a version, the key "1" (or "01", as versions from 0x430 on read one
// word less before it), a text that 0x15 ends, two words, the key "1" to "3" and a last text. Before
// version 0x420 the second text follows without a key. Names that end with Z have an empty file.
#define LETTER "u16{=0x41,0x62,0x37,0xe9}"
GP4_IMPL(0x005b64b0, Menu_SetLanguage,
    "thiscall(ptr[0x668]:{*bytes, 0x660:ptr[0x10]:{0:u8{=0x41,0x5a}, 1:u8{=0,0x41}}}, "
    "ptr[0x10]:{0:u8{=0x41,0x5a}, 1:u8{=0,0x41,0x5a}, 2:u8{=0,0x42}}) -> void; "
    "gfields={0x00b36ac0:u32, 0x00b36ac8:i32[-1000..1000], 0x00b36b0c*8/4:nptr[0x20]:{0:u32{=0,0x12345678}, 0xc:u8{=0,1}}, "
    "0x00b2ec24:i32{=0x41f,0x420,0x42f,0x430,0x44c}, 0x009ed5d4:ptr[0x10]:{0:u8{=0,0x43}, 1:u8{=0x5c}}, "
    "0x00b471c0:ptr[0x10]:{0:u8{=0,0x4d}}}; "
    "files={*Z.gps!:empty, *!:buf[0x2e]:{0:u16, 2:u16{=0x30}, 4:u16{=0x31}, 6:u16{=0x20}, 8*5/2:" LETTER
    ", 0x12:u16{=0x0d}, 0x14:u16{=0x0a}, 0x16:" LETTER ", 0x18:u16{=0x15}, 0x1a*2/2:" LETTER
    ", 0x1e:u16{=0x31,0x32,0x33}, 0x20:u16{=0x20}, 0x22*5/2:" LETTER ", 0x2c:u16{=0x15}}}")
