#include <gp4/gp4.h>

#pragma pack(push, 1)
// Mixer file object (same layout recovered at 0x005b0660): the serialiser
// writes the "MIXR" tag, then five big-endian u16 fields and a 0xffff
// terminator to the CRT FILE* at +0x30.
struct MixFile_005b05f0 {
    uint8_t  Unknown00[4];
    uint16_t Unknown04;
    uint8_t  Unknown06[2];
    uint16_t NumFaders08;
    uint8_t  Unknown0a[2];
    uint16_t NumGroups0c;
    uint8_t  Unknown0e[2];
    uint16_t Unknown10;
    uint8_t  Unknown12[2];
    uint16_t NumPresets14;
    uint8_t  Unknown16[0x1a];
    void*    File30;    // CRT FILE*
};
#pragma pack(pop)

// FUNCTION: GP4 0x005b05f0
void __fastcall MixFile_WriteMixr(MixFile_005b05f0* self, void* /*edx*/) {
    gp4::cdecl_<0x004d47b0, uint32_t>(self->File30, GP4_ARRAY(const char, 0x009ecfb4), 4u);
    gp4::cdecl_<0x005ac540, uint32_t>(self->File30, self->NumFaders08);
    gp4::cdecl_<0x005ac540, uint32_t>(self->File30, self->NumGroups0c);
    gp4::cdecl_<0x005ac540, uint32_t>(self->File30, self->Unknown10);
    gp4::cdecl_<0x005ac540, uint32_t>(self->File30, self->NumPresets14);
    gp4::cdecl_<0x005ac540, uint32_t>(self->File30, self->Unknown04);
    gp4::cdecl_<0x005ac540, uint32_t>(self->File30, 0xffffu);
}
GP4_IMPL(0x005b05f0, MixFile_WriteMixr,
         "thiscall(ptr[0x100]:{*bytes, 0x30:ptr[0x20]:{0:ptr[0x400]:bytes, 4:i32{=0x400}, 0xc:u32{=0x0a}, 0x10:u32{=0}, 0x18:i32{=0x1000}}}) -> void")
