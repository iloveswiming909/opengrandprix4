#include <gp4/gp4.h>
#include <gp4/types/FontManager.h>

// Frees both lists of the font manager: the entry list at +8 (next at +0x88), then the font list at +0
// (next at +0x21514).
// FUNCTION: GP4 0x005b9650
void __fastcall FontManager_Destructor(FontManager* self, void* /*edx*/) {
    uint8_t** entries = reinterpret_cast<uint8_t**>(const_cast<void*>(static_cast<const void*>(&self->entries)));
    uint8_t** fonts = reinterpret_cast<uint8_t**>(const_cast<void*>(static_cast<const void*>(&self->fonts)));
    uint32_t* entryCursor = reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->entryCursor)));
    uint32_t* fontCursor = reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->fontCursor)));
    (void)entryCursor;
    while (*entries != nullptr) {
        uint8_t* e = *entries;
        *entries = *reinterpret_cast<uint8_t**>(e + 0x88);
        if (e != nullptr) {
            gp4::thiscall_<0x005b9cc0, void>(e);
            gp4::cdecl_<0x00446a60, int>(e);
        }
    }
    *entries = nullptr;
    while (*fonts != nullptr) {
        uint8_t* f = *fonts;
        *fonts = *reinterpret_cast<uint8_t**>(f + 0x21514);
        if (f != nullptr) {
            gp4::thiscall_<0x005cc2e0, void>(f);
            gp4::cdecl_<0x00446a60, int>(f);
        }
    }
    *fonts = nullptr;
    *fontCursor = 0;
}
GP4_IMPL(0x005b9650, FontManager_Destructor, "thiscall(ptr[0x10]:{0:nptr[0x21520]:{0x2148c:nptr[16]:com=IDirect3DTexture8, 0x21514:nptr[0x21520]:{0x2148c:nptr[16]:com=IDirect3DTexture8, 0x21514:u32{=0}}}, 8:nptr[0x90]:{0x84:nptr[0x10]:{4:u32{=0}}, 0x88:nptr[0x90]:{0x84:nptr[0x10]:{4:u32{=0}}, 0x88:u32{=0}}}}) -> void; globals=layout=d3ddev_00b2e808")
