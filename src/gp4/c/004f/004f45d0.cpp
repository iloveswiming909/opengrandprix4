#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004f45d0 {
    uint8_t Pad00[0x18];
    int32_t* Index18;            // 0x18: dword array, Count34+Count38+Count3c entries
    uint8_t Pad1c[0x34 - 0x1c];
    int32_t Count34;             // 0x34: rows of the first table group
    int32_t Count38;             // 0x38: rows of the second table group
    int32_t Count3c;             // 0x3c: rows of the third table group
    uint8_t Pad40[0x44 - 0x40];
    int32_t Width44;             // 0x44: columns of the first group
    int32_t Width48;             // 0x48: columns of the second group
    int32_t Width4c;             // 0x4c: columns of the third group
    uint8_t Pad50[0x65c - 0x50];
    int32_t* Table65c;           // 0x65c: output dword table
};
#pragma pack(pop)

// Fills the renderer object's dword table in three groups, then resets the object via
// 0x004f4860. Group 1 (Count34 rows x Width44 columns) writes table[Width44*i + j] = j.
// Group 2 (Count38 rows x Width48 columns, rows starting at Count34) writes
// table[Width44*Count34 + (i-Count34)*Width48 + j] = j. Group 3 (Count3c rows x Width4c
// columns, rows starting at Count34+Count38) writes table[Index18[i] + j] = j through the
// index array at +0x18. Finally table[Width4c*Count3c + Width48*Count38 + Width44*Count34]
// = 0 (one past the last group's end) and 0x004f4860(self, 1) runs; its return value (the
// count at +0x54) is what this function returns in eax.
// Test-spec note: the object at +0x194 has its count field (+0x30) pinned to 0 (callee
// 0x004f4860's spec), so the todo callees 0x004e3620/0x004e37c0 take their no-op path here.
// FUNCTION: GP4 0x004f45d0
int32_t __fastcall FUN_004f45d0(Unknown_004f45d0* self, void* /*edx*/)
{
    for (int32_t i = 0; i < self->Count34; ++i) {
        for (int32_t j = 0; j < self->Width44; ++j) {
            self->Table65c[self->Width44 * i + j] = j;
        }
    }
    for (int32_t i = self->Count34; i < self->Count34 + self->Count38; ++i) {
        for (int32_t j = 0; j < self->Width48; ++j) {
            self->Table65c[self->Width44 * self->Count34 + (i - self->Count34) * self->Width48 + j] = j;
        }
    }
    for (int32_t i = self->Count34 + self->Count38; i < self->Count34 + self->Count38 + self->Count3c; ++i) {
        for (int32_t j = 0; j < self->Width4c; ++j) {
            self->Table65c[self->Index18[i] + j] = j;
        }
    }
    self->Table65c[self->Width4c * self->Count3c + self->Width48 * self->Count38 + self->Width44 * self->Count34] = 0;
    return gp4::thiscall_<0x004f4860, int32_t>(self, 1);
}
GP4_IMPL(0x004f45d0, FUN_004f45d0, "thiscall(ptr[0x670]:{0x18:ptr[0x24]:{0:i32[0..31], 4:i32[0..31], 8:i32[0..31], 12:i32[0..31], 16:i32[0..31], 20:i32[0..31], 24:i32[0..31], 28:i32[0..31], 32:i32[0..31]}, 0x30:i32[-1..3], 0x34:i32[0..3], 0x38:i32[0..3], 0x3c:i32[0..3], 0x44:i32[0..3], 0x48:i32[0..3], 0x4c:i32[0..3], 0x54:i32[-1..3], 0x188:ptr[8]:{4:i32[0..3]}, 0x194:ptr[0x40]:{0x30:i32{=0}}, 0x1fc:ptr[0x10]:bytes, 0x200:ptr[0x10]:bytes, 0x20c:ptr[0x10]:bytes, 0x210:ptr[0xc0]:bytes, 0x214:ptr[0x10]:bytes, 0x218:ptr[0x1e0]:{0x90:u32{=0,1}, 0x130:u32{=0,1}, 0x1d0:u32{=0,1}}, 0x650:ptr[0x60]:{0x18:i32{=0xffffffff,0,1}, 0x38:i32{=0xffffffff,0,1}, 0x58:i32{=0xffffffff,0,1}}, 0x654:ptr[0x48]:{0x10:i32{=0xffffffff,0,1}, 0x28:i32{=0xffffffff,0,1}, 0x40:i32{=0xffffffff,0,1}}, 0x658:ptr[0x20]:bytes, 0x65c:ptr[0x100]:bytes, 0x664:ptr[0x10]:bytes}) -> i32; gfields={0x00a9f520:u32{=0,1}, 0x00a9f524:u32{=0,1}, 0x00a9f528:u8{=0,1}}")
