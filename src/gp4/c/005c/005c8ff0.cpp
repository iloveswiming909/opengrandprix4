#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Array_005c8ff0 {
    uint8_t* Elements00;  // new[]-style block of 0x5e4-byte elements; the element count is stored at [-4]
    uint32_t Unknown04[3];
    int32_t Count10;
};
#pragma pack(pop)

// Destroys the array of 0x5e4-byte elements held at +0: runs the element destructor 0x005d27b0 on each of the
// Count10 elements, then the vector-destructor helper 0x005dbbb0 over the whole block and frees it (block start
// is 4 bytes before the pointer). Clears the pointer and the count. With a null array only the count is cleared.
// FUNCTION: GP4 0x005c8ff0
void __fastcall FUN_005c8ff0(Array_005c8ff0* self, void* /*edx*/) {
    if (self->Elements00 == nullptr) {
        self->Count10 = 0;
        return;
    }
    for (int32_t i = 0; i < self->Count10; i++) {
        gp4::thiscall_<0x005d27b0, int>(self->Elements00 + i * 0x5e4);
    }
    uint8_t* elements = self->Elements00;
    if (elements != nullptr) {
        gp4::stdcall_<0x005dbbb0, int>(reinterpret_cast<uint32_t>(elements), 0x5e4u,
                                       *reinterpret_cast<uint32_t*>(elements - 4), 0x005c8c80u);
        gp4::cdecl_<0x00446a60, int>(reinterpret_cast<uint32_t>(elements - 4));
    }
    self->Elements00 = nullptr;
    self->Count10 = 0;
}
GP4_IMPL(0x005c8ff0, FUN_005c8ff0, "thiscall(ptr[0x20]:{0:nptr[0x1800]+4:{0:u32[0..3], 4*3/0x5e4:ptr[0x40]:{0x1c:u32{=0x005cb680}}}, 0x10:i32[0..3]}) -> void")
