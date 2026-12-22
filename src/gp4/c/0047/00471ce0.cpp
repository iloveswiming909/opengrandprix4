#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00471ce0 {
    uint8_t Unknown00;
    uint8_t Pad01[3];
    uint8_t* Data04;  // refcount byte lives at Data04[-1]
    uint32_t Length08;
    uint32_t Capacity0c;
};
#pragma pack(pop)

// Constructs a counted string object from a C string: copies the first byte of the second
// argument's object, then assigns the string body, sharing/reallocating the buffer as needed.
// FUNCTION: GP4 0x00471ce0
Unknown_00471ce0* __fastcall CountedString_Assign(Unknown_00471ce0* self, void* /*edx*/, const char* str, const uint8_t* src) {
    self->Unknown00 = *src;
    self->Data04 = nullptr;
    self->Length08 = 0;
    self->Capacity0c = 0;
    uint32_t len = 0;
    while (str[len] != 0) ++len;
    if (len > 0xfffffffdu) {
        gp4::cdecl_<0x005ec1c0, int>();
    }
    uint8_t* data = self->Data04;
    if (data == nullptr || data[-1] == 0 || data[-1] == 0xff) {
        if (len == 0) {
            gp4::thiscall_<0x00471df0, int>(self, 1);
            return self;
        }
        if (self->Capacity0c <= 0x1f && len <= self->Capacity0c) goto copy;
        gp4::thiscall_<0x00471df0, int>(self, 1);
    } else {
        if (len == 0) {
            data[-1] = static_cast<uint8_t>(data[-1] - 1);
            gp4::thiscall_<0x00471df0, int>(self, 0);
            return self;
        }
    }
    gp4::thiscall_<0x00472030, int>(self, len);
copy:
    {
        uint8_t* dst = self->Data04;
        for (uint32_t i = 0; i < len; ++i) dst[i] = static_cast<uint8_t>(str[i]);
        self->Length08 = len;
        self->Data04[len] = 0;
    }
    return self;
}
GP4_IMPL(0x00471ce0, CountedString_Assign, "thiscall(ptr[0x20]:bytes, ptr[0x40]:u8{=0x41,0x42,0x43,0}, ptr[0x10]:bytes) -> i32")
