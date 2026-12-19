#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00457a90 {
    uint8_t Unknown00[0x1b0];
    int32_t Count1b0;
    uint8_t* Entries1b4;  // 0x34-byte entries
    uint8_t Unknown1b8[0xc];
    int32_t* Keys1c4;  // 0xc-byte records, first dword is a key
    uint8_t Unknown1c8[0xcc];
    uint8_t Dirty294;
};
#pragma pack(pop)

// With index -1: applies the call to every entry whose key is -1; otherwise to the one entry at index (if in
// range). Marks the mesh dirty.
// FUNCTION: GP4 0x00457a90
void __fastcall FUN_00457a90(Unknown_00457a90* self, void* /*edx*/, uint32_t a, uint32_t b, uint32_t c, int32_t index) {
    if (index == -1) {
        for (uint32_t i = 0; i < (uint32_t)self->Count1b0; i++) {
            if (*(int32_t*)((uint8_t*)self->Keys1c4 + i * 0xc) == -1) {
                gp4::thiscall_<0x0045b1e0, void>(self->Entries1b4 + i * 0x34, a, b, c);
            }
        }
        self->Dirty294 = 1;
        return;
    }
    if (self->Entries1b4 == nullptr) return;
    if (index < 0) return;
    if (index >= self->Count1b0) return;
    gp4::thiscall_<0x0045b1e0, void>(self->Entries1b4 + index * 0x34, a, b, c);
    self->Dirty294 = 1;
}
GP4_IMPL(0x00457a90, FUN_00457a90, "thiscall(ptr[0x2a0]:{0x1b0:u32[0..3], 0x1b4:ptr[0x120]:{0x8*3/0x34:ptr[0x10]:{4:ptr[0x100]:bytes, 8:ptr[0x300]:bytes}, 0xc*3/0x34:i32[0..3]}, 0x1c4:ptr[0x40]:{0*3/0xc:i32{=-1,0}}}, i32, i32, i32, i32{=-1,0,1,2,5,-3}) -> void")
