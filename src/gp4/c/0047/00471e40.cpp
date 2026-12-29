#include <gp4/gp4.h>
#include <gp4/types/Class_005f0850_members.h>


extern "C" void* __cdecl memcpy(void*, const void*, unsigned);


// std::string::assign(const char*, size_t) of VC6: a shared buffer is never written, a small one that is large
// enough is reused, anything else is replaced. field_08 is the length, field_0c the capacity. Returns the string.
// FUNCTION: GP4 0x00471e40
CountedString* __fastcall CountedString_AssignChars(CountedString* self, void* /*edx*/, const char* src, uint32_t length) {
    if (length > 0xfffffffd)
        gp4::cdecl_<0x005ec1c0, void>();
    uint8_t* chars = self->data;
    if (chars != nullptr && chars[-1] != 0 && chars[-1] != 0xff) {
        if (length == 0) {
            chars[-1]--;
            self->data = nullptr;
            self->field_08 = 0;
            self->field_0c = 0;
            return self;
        }
        gp4::thiscall_<0x00472030, void>(self, length);
    } else {
        if (length == 0) {
            gp4::thiscall_<0x00471df0, void>(self, 1);
            return self;
        }
        if (self->field_0c > 0x1f || self->field_0c < length) {
            gp4::thiscall_<0x00471df0, void>(self, 1);
            gp4::thiscall_<0x00472030, void>(self, length);
        }
    }
    memcpy(self->data, src, length);
    self->field_08 = length;
    self->data[length] = 0;
    return self;
}
GP4_IMPL(0x00471e40, CountedString_AssignChars, "thiscall(ptr[0x20]:{4:ptr[0x60]+1:u8{=0,1,2,0xff,0x41}, 8:u32{=0,1,5,0x1f}, 0xc:u32{=0x1f,0x1f,0x20,0x3f}}, ptr[0x80]:bytes, u32{=0,0,1,2,7,0x1f,0x20,0x40}) -> i32")
