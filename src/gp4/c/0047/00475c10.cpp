#include <gp4/gp4.h>
#include <gp4/types/Class_005f0850_members.h>

extern "C" void* __cdecl memcpy(void*, const void*, unsigned);
extern "C" unsigned __cdecl strlen(const char*);

// std::string::_Split of VC6: gives the string its own copy of a shared buffer, so that it may be written.
// field_08 is the length, field_0c the capacity.
// FUNCTION: GP4 0x00475c10
void __fastcall CountedString_Unshare(CountedString* self) {
    uint8_t* shared = self->data;
    if (shared == nullptr || shared[-1] == 0 || shared[-1] == 0xff)
        return;
    shared[-1]--;
    self->data = nullptr;
    self->field_08 = 0;
    self->field_0c = 0;
    // assign(shared, strlen(shared)), inlined in the original
    const uint32_t length = strlen(reinterpret_cast<const char*>(shared));
    if (length > 0xfffffffd)
        gp4::cdecl_<0x005ec1c0, void>();
    uint8_t* chars = self->data;
    if (chars != nullptr && chars[-1] != 0 && chars[-1] != 0xff) {
        if (length == 0) {
            chars[-1]--;
            gp4::thiscall_<0x00471df0, void>(self, 0);
            return;
        }
        gp4::thiscall_<0x00472030, void>(self, length);
    } else {
        if (length == 0) {
            gp4::thiscall_<0x00471df0, void>(self, 1);
            return;
        }
        if (self->field_0c > 0x1f || self->field_0c < length) {
            gp4::thiscall_<0x00471df0, void>(self, 1);
            gp4::thiscall_<0x00472030, void>(self, length);
        }
    }
    memcpy(self->data, shared, length);
    self->field_08 = length;
    self->data[length] = 0;
}
GP4_IMPL(0x00475c10, CountedString_Unshare, "thiscall(ptr[0x20]:{4:nptr[0x60]+1:{0:u8{=0,1,2,0xff,0x41}, 0*1/1:u8{=1,2,0x41,0}, 1*0x50/1:u8{=0x41,0x62,0x20,0x7a,0x33,0x2e,0x5f,0x41,0x62,0x20,0x7a,0}}, 8:u32{=0,1,5,0x1f}, 0xc:u32{=0x1f,0x20,0x3f}}) -> void")
