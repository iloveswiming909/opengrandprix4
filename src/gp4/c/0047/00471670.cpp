#include <gp4/gp4.h>

extern "C" void* __cdecl memcpy(void*, const void*, unsigned);
extern "C" void* __cdecl memset(void*, int, unsigned);
extern "C" unsigned __cdecl strlen(const char*);

#pragma pack(push, 1)
struct Unknown_00471670_File { uint8_t Unknown00[0xc]; uint8_t Flags0c; };
struct Unknown_00471670 { uint8_t Unknown00[8]; Unknown_00471670_File* File08; };
// VC6 std::string: reference count in the byte before the characters.
struct Unknown_00471670_String {
    uint8_t Unknown00[4];
    char* Ptr04;
    uint32_t Length08;
};
#pragma pack(pop)

// basic_string::size() kept out of line: the original does not fold erase()'s range check.
static __declspec(noinline) uint32_t Length(const Unknown_00471670_String* str) {
    return str->Length08;
}

// basic_string::assign(const char*, size) (VC6), inlined in the original.
static __forceinline void Assign(Unknown_00471670_String* str, const char* src, uint32_t length) {
    if (gp4::thiscall_<0x00471f00, uint8_t>(str, length, 1)) {
        memcpy(str->Ptr04, src, length);
        str->Length08 = length;
        str->Ptr04[length] = 0;
    }
}

// Reads one line from the CRT FILE at +8 into out (a std::string) and drops its last character.
// FUNCTION: GP4 0x00471670
uint8_t __fastcall FUN_00471670(Unknown_00471670* self, void* /*edx*/, Unknown_00471670_String* out) {
    char line[200];
    if (self->File08 == nullptr) {
        return 0;
    }
    const char* empty = GP4_ARRAY(const char, 0x00a4a214);
    int i = 0;
    char c;
    do {
        c = empty[i];
        line[i] = c;
        i++;
    } while (c != 0);
    int r = gp4::cdecl_<0x005dd315, int>(line, 200, self->File08);
    if (r == 0 && (self->File08->Flags0c & 0x10) == 0) {
        Assign(out, GP4_ARRAY(const char, 0x00a4a214), strlen(GP4_ARRAY(const char, 0x00a4a214)));
        return 0;
    }
    if (line[0] != 0) {
        Assign(out, line, strlen(line));
    }
    if ((self->File08->Flags0c & 0x10) != 0) {
        return 0;
    }
    uint32_t newLength = out->Length08 - 1;
    if (newLength <= out->Length08) {
        // erase(newLength)
        uint32_t count = 0xffffffff;
        if (Length(out) < newLength) {
            gp4::cdecl_<0x005ec3ec, void>();
        }
        char* old = out->Ptr04;
        if (old != nullptr && (uint8_t)old[-1] != 0 && (uint8_t)old[-1] != 0xff) {
            gp4::thiscall_<0x00471df0, void>(out, 1);
            gp4::thiscall_<0x00471e40, void>(out, old, strlen(old));
        }
        if (out->Length08 - newLength < count) {
            count = out->Length08 - newLength;
        }
        if (count > 0) {
            gp4::cdecl_<0x005db480, void>(out->Ptr04 + newLength, out->Ptr04 + newLength + count,
                                          out->Length08 - count - newLength);
            uint32_t n = out->Length08 - count;
            if (gp4::thiscall_<0x00471f00, uint8_t>(out, n, 0)) {
                out->Length08 = n;
                out->Ptr04[n] = 0;
            }
        }
    } else {
        // append(newLength - length, 0)
        uint32_t count = newLength - out->Length08;
        if (0xffffffff - out->Length08 <= count) {
            gp4::cdecl_<0x005ec1c0, void>();
        }
        if (count > 0) {
            uint32_t n = out->Length08 + count;
            if (gp4::thiscall_<0x00471f00, uint8_t>(out, n, 0)) {
                memset(out->Ptr04 + out->Length08, 0, count);
                out->Length08 = n;
                out->Ptr04[n] = 0;
            }
        }
    }
    return 1;
}
GP4_IMPL(0x00471670, FUN_00471670, "thiscall(ptr[0x100]:{8:nptr[0x20]:{0:ptr[0x200]:u8{=0,0x41,0x42,0x0a}, 4:i32[-2..0x100], 0xc:u32{=0x40,0x41,0x42,0x49,0x50,0x59}}}, ptr[0x10]:{4:ptr[0x200]+1:u8{=0,1,0x41,0x42,0xff}, 8:u32{=1,2,5,0x20}, 0xc:u32[0x20..0x40]}) -> u8;gfields={0x00a4a214*6/1:u8{=0,0x41,0x42}, 0x00a4a21a:u8{=0}}")
