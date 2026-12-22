#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00475b40 {
    uint8_t Unknown00;
    uint8_t Pad01[3];
    uint8_t* Data04;  // refcount byte lives at Data04[-1]
    uint32_t Length08;
    uint32_t Capacity0c;
};
#pragma pack(pop)

// Appends count bytes from src to a counted string, reallocating or unsharing the buffer first.
// FUNCTION: GP4 0x00475b40
Unknown_00475b40* __fastcall CountedString_Append(Unknown_00475b40* self, void* /*edx*/, const uint8_t* src, uint32_t count) {
    if (!(0xffffffffu - self->Length08 > count)) {
        gp4::cdecl_<0x005ec1c0, int>();
    }
    if (count == 0) return self;
    uint32_t newLen = self->Length08 + count;
    if (newLen > 0xfffffffdu) {
        gp4::cdecl_<0x005ec1c0, int>();
    }
    uint8_t* data = self->Data04;
    if (data == nullptr || data[-1] == 0 || data[-1] == 0xff) {
        if (newLen == 0) {
            if (data == nullptr) return self;
            gp4::thiscall_<0x00471ee0, int>(self, 0);
            return self;
        }
        if (!(self->Capacity0c >= newLen)) {
            gp4::thiscall_<0x00472030, int>(self, newLen);
        }
    } else {
        if (newLen == 0) {
            data[-1] = static_cast<uint8_t>(data[-1] - 1);
            self->Data04 = nullptr;
            self->Length08 = 0;
            self->Capacity0c = 0;
            return self;
        }
        gp4::thiscall_<0x00472030, int>(self, newLen);
    }
    uint8_t* dst = self->Data04 + self->Length08;
    for (uint32_t i = 0; i < count; i++) dst[i] = src[i];
    uint8_t* base = self->Data04;
    self->Length08 = newLen;
    base[newLen] = 0;
    return self;
}
GP4_IMPL(0x00475b40, CountedString_Append, "thiscall(ptr[0x10]:{4:ptr[0x80]+1:u8{=0,1,2,0xff,0x10}, 8:u32[0..0x20], 0xc:u32[0..0x40]}, ptr[0x40]:bytes, u32[0..0x20]) -> i32")
