#include <gp4/gp4.h>

#pragma pack(push, 1)
// Loader/relinker object: counts at +8/+0xc/+0x14 (one per table), a pointer at +0x24 to three
// table pointers, and the CRT stream at +0x30.
struct Unknown_5b0af0 {
    uint8_t Unknown00[8];
    int32_t Count08;
    int32_t Count0c;
    int32_t Unknown10;
    int32_t Count14;
    uint8_t Unknown18[0xc];
    uint32_t** Tables24;
    uint8_t Unknown28[8];
    uint32_t Stream30;
};
#pragma pack(pop)

// Kept out of line: MSVC otherwise folds the seek address into `lea eax, [edi - 0x70]` off the read
// routine's address already in a register, which hides the callee from the shape audit.
static __declspec(noinline) void SeekBack(uint32_t stream) {
    gp4::cdecl_<0x004d4720, int32_t>(stream, -4, 1);
}

// Reads a "NAME" tag; on mismatch seeks back 4 bytes and returns. Otherwise, for each of the three
// tables: reads a dword, then for every entry allocates 0x20 bytes, reads 0x20 bytes into it, frees
// the old entry and stores the new block.
// FUNCTION: GP4 0x005b0af0
void __fastcall MixFile_ReadNameTables(Unknown_5b0af0* self, void* /*edx*/) {
    uint32_t value;
    gp4::cdecl_<0x004d4790, uint32_t>(self->Stream30, (uint32_t)&value, 4);
    if (value != GP4_GLOBAL(uint32_t, 0x0063f1c8)) {
        SeekBack(self->Stream30);
        return;
    }
    for (int k = 0; k < 3; k++) {
        gp4::cdecl_<0x004d4790, uint32_t>(self->Stream30, (uint32_t)&value, 4);
        int32_t count = (k == 0) ? self->Count08 : (k == 1) ? self->Count0c : self->Count14;
        for (int32_t i = 0; i < count; i++) {
            uint32_t block = gp4::cdecl_<0x00446a40, uint32_t>(0x20);
            gp4::cdecl_<0x004d4790, uint32_t>(self->Stream30, block, 0x20);
            uint32_t* table = self->Tables24[k];
            uint32_t old = table[i];
            if (old != 0) {
                gp4::cdecl_<0x00446a60, int32_t>(old);
            }
            table[i] = block;
        }
    }
}
GP4_IMPL(0x005b0af0, MixFile_ReadNameTables,
         "thiscall(ptr[0x40]:{8:i32[0..2], 0xc:i32[0..2], 0x14:i32[0..2], 0x24:ptr[0x10]:{0*3/4:ptr[0x10]:u32{=0,0x1000}}, 0x30:u32{=0x9edc80}}) -> void; globals=layout=crtw_009edc80; gfields={0x009edc80:ptr[0x1000]:{0:u32{=0x454d414e,0}}, 0x009edc84:u32{=0x1000}}")
