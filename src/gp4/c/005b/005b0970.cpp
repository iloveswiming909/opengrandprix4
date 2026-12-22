#include <gp4/gp4.h>

#pragma pack(push, 1)
// Mixer-file writer object (same shape family as MixFile_005b0660): counts at +8/+0xc,
// byte-pair arrays at +0x28/+0x2c, CRT FILE* at +0x30.
struct MixFile_005b0970 {
    uint8_t Unknown00[8];
    int32_t NumPairs08;     // entries written from Pairs28
    int32_t NumPairs0c;     // entries written from Pairs2c
    uint8_t Unknown10[0x18];
    uint8_t* Pairs28;       // NumPairs08 byte pairs
    uint8_t* Pairs2c;       // NumPairs0c byte pairs
    void* File30;           // CRT FILE*
};
#pragma pack(pop)

// FUNCTION: GP4 0x005b0970
int __fastcall MixFile_WriteGroupTables(MixFile_005b0970* self, void* /*edx*/) {
    uint32_t file = reinterpret_cast<uint32_t>(self->File30);
    gp4::cdecl_<0x004d47b0, uint32_t>(file, GP4_ARRAY(const char, 0x009ed534), 4);   // "GLOB"
    gp4::cdecl_<0x004d47b0, uint32_t>(file, GP4_ARRAY(const char, 0x009ed52c), 4);   // "GFAD"
    // The original pushes eax/ecx after only `mov al/cl, byte`, so the pushed u32 carries
    // the previous register contents in its upper 24 bits (count reload, then callee return);
    // the callee uses only the low byte. Reproduce the pushed values where they are known.
    for (int32_t i = 0; i < self->NumPairs08; ++i) {
        uint32_t ret = gp4::cdecl_<0x005ac5b0, uint32_t>(
            file, (static_cast<uint32_t>(self->NumPairs08) & 0xffffff00u) | self->Pairs28[i * 2]);
        gp4::cdecl_<0x005ac5b0, uint32_t>(file, (ret & 0xffffff00u) | self->Pairs28[i * 2 + 1]);
    }
    gp4::cdecl_<0x004d47b0, uint32_t>(file, GP4_ARRAY(const char, 0x009ed524), 4);   // "GGRO"
    for (int32_t i = 0; i < self->NumPairs0c; ++i) {
        gp4::cdecl_<0x005ac5b0, uint32_t>(file, self->Pairs2c[i * 2]);
        gp4::cdecl_<0x005ac5b0, uint32_t>(file, self->Pairs2c[i * 2 + 1]);
    }
    return self->NumPairs0c;   // eax = the [esi+0xc] reload of the loop test / entry test
}
GP4_IMPL(0x005b0970, MixFile_WriteGroupTables,
         "thiscall(ptr[0x40]:{*bytes, 8:i32[-1..4], 0xc:i32[-1..4], 0x28:ptr[0x20]:bytes, 0x2c:ptr[0x20]:bytes, 0x30:ptr[0x20]:{0:ptr[0x400]:bytes, 4:i32{=0x400}, 0xc:u32{=0x0a}, 0x10:u32{=0}, 0x18:i32{=0x1000}}}) -> i32")
