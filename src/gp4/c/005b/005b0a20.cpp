#include <gp4/gp4.h>

#pragma pack(push, 1)
// Mixer-file reader object (same shape family as MixFile_005b0970): four expected 16-bit values at +8..+0x14, CRT FILE* at +0x30.
struct MixFile_005b0a20 {
    uint8_t Unknown00[4];
    int32_t Result04;
    int32_t Expect08;
    int32_t Expect0c;
    int32_t Expect10;
    int32_t Expect14;
    uint8_t Unknown18[0x18];
    uint32_t File30;
};
#pragma pack(pop)

// Reads four 16-bit values from the file and compares each with the expected one (error code 10, 8, 6, 4 on the first mismatch);
// when all match, reads a fifth and stores whether it equals 1 at +4, then reads one more value and drops it.
// FUNCTION: GP4 0x005b0a20
void __fastcall MixFile_ReadExpected(MixFile_005b0a20* self, void* /*edx*/) {
    uint32_t file = self->File30;
    if (self->Expect08 != (gp4::cdecl_<0x005ac620, uint32_t>(file) & 0xffff)) {
        gp4::cdecl_<0x004d4720, int32_t>(self->File30, 10, 1);
        return;
    }
    if (self->Expect0c != (gp4::cdecl_<0x005ac620, uint32_t>(self->File30) & 0xffff)) {
        gp4::cdecl_<0x004d4720, int32_t>(self->File30, 8, 1);
        return;
    }
    if (self->Expect10 != (gp4::cdecl_<0x005ac620, uint32_t>(self->File30) & 0xffff)) {
        gp4::cdecl_<0x004d4720, int32_t>(self->File30, 6, 1);
        return;
    }
    if (self->Expect14 != (gp4::cdecl_<0x005ac620, uint32_t>(self->File30) & 0xffff)) {
        gp4::cdecl_<0x004d4720, int32_t>(self->File30, 4, 1);
        return;
    }
    int16_t v = (int16_t)gp4::cdecl_<0x005ac620, uint32_t>(self->File30);
    self->Result04 = (v == 1) ? 1 : 0;
    gp4::cdecl_<0x005ac620, uint32_t>(self->File30);
}
GP4_IMPL(0x005b0a20, MixFile_ReadExpected,
         "thiscall(ptr[0x40]:{*bytes, 8:u32{=0,1,0x100,0x101}, 0xc:u32{=0,1,0x100,0x101}, 0x10:u32{=0,1,0x100,0x101}, 0x14:u32{=0,1,0x100,0x101}, 0x30:ptr[0x20]:{0:ptr[0x400]:u8{=0,1}, 4:i32{=0x400}, 0xc:u32{=9}, 0x10:u32{=0}, 0x18:i32{=0x1000}}}) -> void")
