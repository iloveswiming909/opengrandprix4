#include <gp4/gp4.h>
#include <gp4/types/Class_005f0850_members.h>

#define DAT_005f07d4 GP4_GLOBAL(uint8_t, 0x005f07d4)

static __forceinline uint8_t* CountedStringData(CountedString* s) {
    uint8_t* data = s->data;
    if (data == nullptr) {
        data = &DAT_005f07d4;
    }
    return data;
}

// Copy constructor/initializer of the reference-counted string: copies the leading byte, shares the
// source buffer while its count byte is below 0xfe, otherwise allocates and copies the bytes.
// The self case first clears the string fields, so its erase path normally has no work to do.
// FUNCTION: GP4 0x00477bb0
uint32_t __fastcall AnsiStr_CopyAssign(CountedString* self, void* /*edx*/, CountedString* src) {
    const uint8_t first = src->field_00;
    self->data = nullptr;
    self->field_00 = first;
    self->field_08 = 0;
    self->field_0c = 0;
    const uint32_t len = src->field_08;

    if (self == src) {
        uint32_t cut = 0xffffffffu;
        if (len > 0) {
            gp4::cdecl_<0x005ec3ec, int>();
        }
        gp4::thiscall_<0x00475c10, int>(self);
        uint32_t tail = self->field_08 - len;
        if (tail != 0xffffffffu) {
            cut = tail;
            if (cut == 0) {
                gp4::thiscall_<0x00475c10, int>(self);
                return reinterpret_cast<uint32_t>(self);
            }
        }
        uint8_t* at = self->data + len;
        gp4::cdecl_<0x005db480, void>(at, at + cut, tail - cut);
        const uint32_t newLen = self->field_08 - cut;
        if (gp4::thiscall_<0x00471f00, uint8_t>(self, newLen, 0)) {
            gp4::thiscall_<0x00471ee0, int>(self, newLen);
        }
        gp4::thiscall_<0x00475c10, int>(self);
        return reinterpret_cast<uint32_t>(self);
    }

    if (len > 0) {
        uint8_t* shared = CountedStringData(src);
        if (shared[-1] < 0xfe) {
            self->data = nullptr;
            self->field_08 = 0;
            self->field_0c = 0;
            shared = CountedStringData(src);
            self->data = shared;
            self->field_08 = src->field_08;
            self->field_0c = src->field_0c;
            shared[-1] = static_cast<uint8_t>(shared[-1] + 1);
            return reinterpret_cast<uint32_t>(self);
        }
    }

    if (gp4::thiscall_<0x00471f00, uint8_t>(self, len, 1)) {
        const uint8_t* srcBytes = CountedStringData(src);
        uint8_t* dstBytes = self->data;
        uint32_t n = len >> 2;
        uint32_t* d = reinterpret_cast<uint32_t*>(dstBytes);
        const uint32_t* s = reinterpret_cast<const uint32_t*>(srcBytes);
        for (; n != 0; --n) {
            *d++ = *s++;
        }
        uint8_t* db = reinterpret_cast<uint8_t*>(d);
        const uint8_t* sb = reinterpret_cast<const uint8_t*>(s);
        for (n = len & 3; n != 0; --n) {
            *db++ = *sb++;
        }
        gp4::thiscall_<0x00471ee0, int>(self, len);
    }
    return reinterpret_cast<uint32_t>(self);
}

GP4_IMPL(0x00477bb0, AnsiStr_CopyAssign, "thiscall(u32{=0x00a52000}, u32{=0x00a52000,0x00a52020}) -> i32; gfields={0x00a52000:u8[0..255], 0x00a52004:u32{=0}, 0x00a52008:u32{=0}, 0x00a5200c:u32{=0}, 0x00a52020:u8[0..255], 0x00a52024:u32{=0,0x00a52101}, 0x00a52028:u32{=0,0,1,1,2,3,5,0x10,0x1f,0x20,0x30}, 0x00a5202c:u32[0..0x30], 0x00a52100:u8{=0,1,2,0xfe,0xff,0x10}, 0x00a52101*0x40/1:u8[0..255]}")
