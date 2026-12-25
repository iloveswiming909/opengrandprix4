#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00457b80 {
    uint8_t Unknown00[0x1b0];
    int32_t Count1b0;
    uint8_t* Entries1b4;  // 0x34-byte entries
};
#pragma pack(pop)

// Refreshes the mesh transforms, then forwards to the entry at index (if there is a table and index is in range).
// FUNCTION: GP4 0x00457b80
int __fastcall FUN_00457b80(Unknown_00457b80* self, void* /*edx*/, int a, int b, int index) {
    if (self->Entries1b4 == nullptr || index < 0 || index >= self->Count1b0) {
        return (int)((uint32_t)self->Entries1b4 & 0xffffff00u);
    }
    gp4::thiscall_<0x00457e70, void>(self, -1, 0);
    return gp4::thiscall_<0x0045b260, int>(self->Entries1b4 + index * 0x34, a, b);
}
GP4_IMPL(0x00457b80, FUN_00457b80, "thiscall(ptr[0x2a0]:{0x1b0:u32[0..3], 0x1b4:nptr[0xd8]:{4*3/0x34:nptr[0x208]:{0x1b4:ptr[0xd8]:{0x8*4/0x34:ptr[0x10]:{8:ptr[0x260]:f32}, 0xc*4/0x34:i32[0..3]}, 0x1f8:u8{=0,1}, 0x1fc:i32[0..3]}, 8*3/0x34:ptr[0x10]:{4:ptr[0x100]:{*bytes, 0x4*4/0x3c:f32{=0.0,1e-20,1e-6,0.5,-3.0}, 0x8*4/0x3c:f32, 0xc*4/0x3c:f32, 0x10*4/0x3c:f32, 0x38*4/0x3c:u8{=0,1}}, 8:ptr[0x260]:{*bytes, 0x8c*4/0x94:ptr[0x48]:f32, 0x90*4/0x94:u8{=0,1}}}, 0xc*3/0x34:i32[0..3]}, 0x294:u8{=0}}, ptr[0x10]:bytes, ptr[8]:bytes, i32{=-1,0,1,2,3,5}) -> i32")
