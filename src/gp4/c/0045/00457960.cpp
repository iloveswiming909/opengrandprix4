#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00457960 {
    uint8_t Unknown00[0x1b0];
    int32_t Count1b0;
    uint8_t* Entries1b4;  // 0x34-byte entries
    uint8_t Unknown1b8[0xc];
    uint8_t* Keys1c4;  // 0xc-byte records, first dword is a key
    uint8_t Unknown1c8[0x30];
    uint8_t Single1f8;
    uint8_t Unknown1f9[0x9b];
    uint8_t Dirty294;
};
#pragma pack(pop)

// With index -1 applies the transform to every entry whose key is -1, otherwise to the indexed entry
// (unless the single flag is set), then marks the mesh dirty.
// FUNCTION: GP4 0x00457960
void __fastcall FUN_00457960(Unknown_00457960* self, void* /*edx*/, float a, float b, float c, int32_t index) {
    if (index == -1) {
        uint32_t i = 0;
        if (static_cast<uint32_t>(self->Count1b0) != 0) {
            do {
                if (*reinterpret_cast<int32_t*>(self->Keys1c4 + i * 0xc) == -1) {
                    gp4::thiscall_<0x0045b0d0, void>(self->Entries1b4 + i * 0x34, a, b, c);
                }
                i++;
            } while (i < static_cast<uint32_t>(self->Count1b0));
        }
        self->Dirty294 = 1;
        return;
    }
    if (self->Entries1b4 == 0 || index < 0 || index >= self->Count1b0 || self->Single1f8 != 0) {
        return;
    }
    gp4::thiscall_<0x0045b0d0, void>(self->Entries1b4 + index * 0x34, a, b, c);
    self->Dirty294 = 1;
}
GP4_IMPL(0x00457960, FUN_00457960, "thiscall(ptr[0x298]:{*bytes, 0x1b0:u32{=0,1,2,3,4}, 0x1b4:nptr[0xd8]:{8*4/0x34:ptr[0x10]:{0:ptr[0x100]:bytes, 4:ptr[0x100]:bytes, 8:ptr[0x300]:bytes}, 0xc*4/0x34:i32[0..3]}, 0x1c4:ptr[0x38]:{0*4/0xc:i32{=0xffffffff,0,0,0,0,0,0,0}}, 0x1f8:u8{=0,0,1}}, f32{=1.0,0.5}, f32{=1.0,2.0}, f32{=1.0,-1.0}, i32{=0xffffffff,0xfffffffe,0,1,2,3,4,5,0,1,2,3}) -> void; seed=3")
