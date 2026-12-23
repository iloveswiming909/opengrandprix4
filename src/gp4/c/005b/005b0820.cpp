#include <gp4/gp4.h>

#pragma pack(push, 1)
// One preset: a 5-byte record per slider and a 4-byte record per group.
struct MixPreset_005b0820 {
    uint8_t* Sliders;       // +0x00
    uint8_t* Groups;        // +0x04
    uint8_t Unknown08[8];
};
// Mixer-file writer object (same family as MixFile_005b0660).
struct MixFile_005b0820 {
    uint8_t Unknown00[8];
    int32_t NumSliders08;
    int32_t NumGroups0c;
    uint8_t Unknown10[4];
    int32_t NumPresets14;
    uint8_t Unknown18[8];
    MixPreset_005b0820* Presets20;
    uint8_t Unknown24[0xc];
    uint32_t File30;        // CRT FILE*
};
#pragma pack(pop)

// Writes the binary mixer preset chunk: "PRES", then per preset "SDAT" + the slider records and
// "GDAT" + the group records (16-bit fields are byte-swapped by the callees).
// FUNCTION: GP4 0x005b0820
void __fastcall FUN_005b0820(MixFile_005b0820* self, void* /*edx*/) {
    gp4::cdecl_<0x004d47b0, uint32_t>(self->File30, GP4_ARRAY(const char, 0x009ed51c), 4);   // "PRES"
    for (int32_t p = 0; p < self->NumPresets14; ++p) {
        MixPreset_005b0820* preset = &self->Presets20[p];
        gp4::cdecl_<0x004d47b0, uint32_t>(self->File30, GP4_ARRAY(const char, 0x009ed514), 4);   // "SDAT"
        for (int32_t i = 0; i < self->NumSliders08; ++i) {
            gp4::cdecl_<0x005ac540, uint32_t>(self->File30, static_cast<uint32_t>(preset->Sliders[i * 5]));
            gp4::cdecl_<0x005ac540, uint32_t>(self->File30, static_cast<uint32_t>(preset->Sliders[i * 5 + 1]));
            gp4::cdecl_<0x005ac570, uint32_t>(self->File30,
                static_cast<uint16_t>(static_cast<int8_t>(preset->Sliders[i * 5 + 2])));
            gp4::cdecl_<0x005ac5b0, uint32_t>(self->File30, static_cast<uint32_t>(preset->Sliders[i * 5 + 3]));
            gp4::cdecl_<0x005ac5b0, uint32_t>(self->File30, static_cast<uint32_t>(preset->Sliders[i * 5 + 4]));
        }
        gp4::cdecl_<0x004d47b0, uint32_t>(self->File30, GP4_ARRAY(const char, 0x009ed50c), 4);   // "GDAT"
        for (int32_t i = 0; i < self->NumGroups0c; ++i) {
            gp4::cdecl_<0x005ac540, uint32_t>(self->File30, static_cast<uint32_t>(preset->Groups[i * 4]));
            gp4::cdecl_<0x005ac570, uint32_t>(self->File30,
                static_cast<uint16_t>(static_cast<int8_t>(preset->Groups[i * 4 + 1])));
            gp4::cdecl_<0x005ac5b0, uint32_t>(self->File30, static_cast<uint32_t>(preset->Groups[i * 4 + 2]));
            gp4::cdecl_<0x005ac5b0, uint32_t>(self->File30, static_cast<uint32_t>(preset->Groups[i * 4 + 3]));
        }
    }
}
GP4_IMPL(0x005b0820, FUN_005b0820,
         "thiscall(ptr[0x40]:{*bytes, 8:i32[-1..3], 0xc:i32[-1..3], 0x14:i32[-1..3], 0x20:ptr[0x40]:{0*4/16:ptr[0x20]:bytes, 4*4/16:ptr[0x20]:bytes}, 0x30:u32{=0x9edc80}}) -> void; globals=layout=crtw_009edc80")
