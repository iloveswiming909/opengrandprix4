#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005b0de0 {
    uint8_t Unknown00[8];
    int32_t CountA08;
    int32_t CountB0c;
    uint8_t Unknown10[0x18];
    uint8_t* PairsA28;
    uint8_t* PairsB2c;
    uint32_t File30;
};
#pragma pack(pop)

// Reads a "GLOB" tagged block from the CRT FILE at +0x30: after the tag and a skipped dword, two lists of
// flag pairs (CountA08 pairs into +0x28, CountB0c pairs into +0x2c), each flag one byte equal to 1.
// A wrong tag seeks back four bytes.
// FUNCTION: GP4 0x005b0de0
void __fastcall MixFile_ReadGlob(Unknown_005b0de0* self, void* /*edx*/) {
    int32_t tag = static_cast<int32_t>(reinterpret_cast<uint32_t>(self));
    gp4::cdecl_<0x004d4790, uint32_t>(self->File30, reinterpret_cast<uint32_t>(&tag), 4u);
    if (tag == GP4_GLOBAL(int32_t, 0x009ed534)) {
        gp4::cdecl_<0x004d4790, uint32_t>(self->File30, reinterpret_cast<uint32_t>(&tag), 4u);
        int32_t i = 0;
        if (self->CountA08 > 0) {
            do {
                uint8_t v = gp4::cdecl_<0x005ac690, uint8_t>(self->File30);
                self->PairsA28[i * 2] = v == 1;
                v = gp4::cdecl_<0x005ac690, uint8_t>(self->File30);
                self->PairsA28[i * 2 + 1] = v == 1;
                i++;
            } while (i < self->CountA08);
        }
        gp4::cdecl_<0x004d4790, uint32_t>(self->File30, reinterpret_cast<uint32_t>(&tag), 4u);
        i = 0;
        if (self->CountB0c > 0) {
            do {
                uint8_t v = gp4::cdecl_<0x005ac690, uint8_t>(self->File30);
                self->PairsB2c[i * 2] = v == 1;
                v = gp4::cdecl_<0x005ac690, uint8_t>(self->File30);
                self->PairsB2c[i * 2 + 1] = v == 1;
                i++;
            } while (i < self->CountB0c);
        }
    } else {
        uint32_t file = self->File30;
        gp4::cdecl_<0x004d4720, int32_t>(file, -4, 1);
    }
}
GP4_IMPL(0x005b0de0, MixFile_ReadGlob, "thiscall(ptr[0x40]:{8:i32[-1..4], 0xc:i32[-1..4], 0x28:ptr[0x40]:bytes, 0x2c:ptr[0x40]:bytes, 0x30:ptr[0x20]:{0:ptr[0x400]:{0:u32{=0x424f4c47,0}, 8*0x3f8/1:u8{=0,1}}, 4:i32{=0x400}, 0xc:u32{=9}, 0x10:u32{=0}, 0x18:i32{=0x1000}}}) -> void")
