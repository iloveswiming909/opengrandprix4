#include <gp4/gp4.h>
#include <gp4/types/Class_005f0850_members.h>
#include <string.h>

#pragma pack(push, 1)
struct Unknown_00471350_File { uint8_t Unknown00[0xc]; uint8_t Flags0c; };
struct Unknown_00471350 { uint8_t Unknown00[8]; Unknown_00471350_File* File08; };
#pragma pack(pop)

// std::string::assign(const char*) of the VC6 string class, inlined by the original.
static __forceinline void Assign_00471350(CountedString* s, const char* text) {
    unsigned n = strlen(text);
    if (gp4::thiscall_<0x00471f00, uint8_t>(s, n, 1)) {
        char* d = (char*)s->data;
        memcpy(d, text, n);
        s->field_08 = n;
        ((char*)s->data)[n] = 0;
    }
}

// std::string::erase(pos, npos).
static __declspec(noinline) void Erase_00471350(CountedString* s, unsigned pos) {
    unsigned count = 0xffffffff;
    if (s->field_08 < pos) {
        gp4::cdecl_<0x005ec3ec, void>();
    }
    char* ptr = (char*)s->data;
    if (ptr != nullptr && (uint8_t)ptr[-1] != 0 && (uint8_t)ptr[-1] != 0xff) {
        gp4::thiscall_<0x00471df0, void>(s, 1);
        gp4::thiscall_<0x00471e40, int>(s, ptr, strlen(ptr));
    }
    if (s->field_08 - pos < count) {
        count = s->field_08 - pos;
    }
    if (0 < count) {
        gp4::cdecl_<0x005db480, void>((char*)s->data + pos, (char*)s->data + pos + count,
                                      s->field_08 - count - pos);
        unsigned n = s->field_08 - count;
        if (gp4::thiscall_<0x00471f00, uint8_t>(s, n, 0)) {
            s->field_08 = n;
            ((char*)s->data)[n] = 0;
        }
    }
}

// std::string::resize(n).
static __forceinline void Resize_00471350(CountedString* s, unsigned n) {
    unsigned size = s->field_08;
    if (size < n) {
        unsigned count = n - size;
        if (0xffffffff - size <= count) {
            gp4::cdecl_<0x005ec1c0, void>();
        }
        if (0 < count) {
            unsigned len = s->field_08 + count;
            if (gp4::thiscall_<0x00471f00, uint8_t>(s, len, 0)) {
                memset((char*)s->data + s->field_08, 0, count);
                s->field_08 = len;
                ((char*)s->data)[len] = 0;
            }
        }
    } else {
        Erase_00471350(s, n);
    }
}

// Rewinds the CRT FILE at +8, reads its first line into out and drops the last character; false on a
// missing file, a read error or end of file.
// FUNCTION: GP4 0x00471350
uint8_t __fastcall FUN_00471350(Unknown_00471350* self, void* /*edx*/, CountedString* out) {
    char line[200];
    if (self->File08 == nullptr) {
        return 0;
    }
    gp4::cdecl_<0x005dcb47, int>(self->File08, 0, 0);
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
    if (gp4::cdecl_<0x005dd315, int>(line, 200, self->File08) == 0 && (self->File08->Flags0c & 0x10) == 0) {
        Assign_00471350(out, GP4_ARRAY(const char, 0x00a4a214));
        return 0;
    }
    if (line[0] != 0) {
        Assign_00471350(out, line);
    }
    if (self->File08->Flags0c & 0x10) {
        return 0;
    }
    Resize_00471350(out, out->field_08 - 1);
    return 1;
}
GP4_IMPL(0x00471350, FUN_00471350, "thiscall(ptr[0x100]:{8:nptr[0x40]:{0:ptr[0x200]:u8{0x41,0x42,0x0a,0}, 4:i32[-2..0x30], 0xc:u32{=0x40,0x50,0x41}}}, ptr[0x20]:{4:ptr[0x100]+1:u8{=0,1,2,0xff,0x41}, 8:u32{=0,1,2,3,5,0x10,0x20,0x40}, 0xc:u32[0..0x40]}) -> u8; gfields={0x00a4a214:u8{=0,0x41}, 0x00a4a215:u8{=0,0x42}, 0x00a4a216:u8{=0}}; env=throw; model=0x5dcb47+0x5dd315")
