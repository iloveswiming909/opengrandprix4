#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004e35b0 {
    uint8_t Unknown00[0x24];
    int32_t Count24;
    uint8_t* Items28;
    uint8_t Unknown2c[0x38 - 0x2c];
    uint32_t Value38;
    uint8_t Unknown3c[4];
    int32_t Reset40;
    int32_t Skipped44;
};
#pragma pack(pop)

// Walks the Count24 items (0x38 bytes each, byte flag at +0x34): items whose flag is clear are reset and
// initialised (counted in +0x40), the others are only counted in +0x44. Always returns 0.
// FUNCTION: GP4 0x004e35b0
int __fastcall FUN_004e35b0(Unknown_004e35b0* self, void* /*edx*/) {
    self->Skipped44 = 0;
    self->Reset40 = 0;
    for (int32_t i = 0; i < self->Count24; i++) {
        uint8_t* item = self->Items28 + i * 0x38;
        if (item[0x34] == 0) {
            gp4::stdcall_<0x004e0ef0, void>(item, self->Value38, i);
            gp4::thiscall_<0x004e0fc0, int>(self, 0, 0, self->Items28 + i * 0x38, self->Value38, i, -1);
            self->Reset40++;
        } else {
            self->Skipped44++;
        }
    }
    return 0;
}
GP4_IMPL(0x004e35b0, FUN_004e35b0, "thiscall(ptr[0x100]:{0x24:i32[0..3], 0x28:ptr[0x200]:{8*3/0x38:i32{=0}, 0x34*3/0x38:u8{=0,1}}, 0x38:ptr[0x40]:{0:i32[0..3], 4:nptr[0x140]:{0x1c:u32{=0}}, 8:i32[0..3], 12:nptr[0x140]:{0x1c:u32{=0}}, 16:i32[0..3], 20:nptr[0x140]:{0x1c:u32{=0}}, 24:i32[0..3], 28:nptr[0x140]:{0x1c:u32{=0}}}}) -> i32")
