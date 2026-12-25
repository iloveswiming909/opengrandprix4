#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00457a20 {
    uint8_t Unknown00[0x1b0];
    int32_t Count1b0;
    uint8_t* Entries1b4;  // 0x34-byte entries
    uint8_t Unknown1b8[0x44];
    int32_t Current1fc;
};
#pragma pack(pop)

// Passes the three arguments to one 0x34-byte entry: index -1 selects the entry at +0x1fc, otherwise the
// entry at index (ignored when out of range or there are no entries).
// FUNCTION: GP4 0x00457a20
void __fastcall FUN_00457a20(Unknown_00457a20* self, void* /*edx*/, uint32_t a, uint32_t b, uint32_t c, int32_t index) {
    if (index == -1) {
        gp4::thiscall_<0x0045b190, void>(self->Entries1b4 + self->Current1fc * 0x34, a, b, c);
        return;
    }
    if (self->Entries1b4 == nullptr) return;
    if (index < 0) return;
    if (index >= self->Count1b0) return;
    gp4::thiscall_<0x0045b190, void>(self->Entries1b4 + index * 0x34, a, b, c);
}
GP4_IMPL(0x00457a20, FUN_00457a20, "thiscall(ptr[0x208]:{0x1b0:u32[0..3], 0x1b4:ptr[0x120]:{0x8*4/0x34:ptr[0x10]:{8:ptr[0x400]:bytes}, 0xc*4/0x34:i32[0..3]}, 0x1fc:u32[0..3]}, ptr[4]:bytes, ptr[4]:bytes, ptr[4]:bytes, i32{=-1,0,1,2,5,-3}) -> void")
