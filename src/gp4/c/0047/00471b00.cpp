#include <gp4/gp4.h>
#include <string.h>

#pragma pack(push, 1)
struct Unknown_00471b00 { uint8_t Failed00; uint8_t Unknown01[7]; uint8_t* File08; };
// Visual C++ 6 std::string layout: the byte before Ptr04 is the reference count.
struct Unknown_00471b00_str { uint8_t Unknown00[4]; char* Ptr04; uint32_t Len08; uint32_t Res0c; };
#pragma pack(pop)

// The inlined basic_string::_Grow(n, true): 0x00471df0 is _Tidy, 0x00472030 is _Copy.
static __forceinline bool Grow(Unknown_00471b00_str* s, uint32_t n) {
    if (n > 0xfffffffdu)
        gp4::cdecl_<0x005ec1c0, void>();
    char* p = s->Ptr04;
    if (p != 0 && ((uint8_t*)p)[-1] != 0 && ((uint8_t*)p)[-1] != 0xff) {
        if (n == 0) {
            --((uint8_t*)p)[-1];
            gp4::thiscall_<0x00471df0, void>(s, 0);
            return false;
        }
    } else {
        if (n == 0) {
            gp4::thiscall_<0x00471df0, void>(s, 1);
            return false;
        }
        if (s->Res0c <= 0x1f && s->Res0c >= n)
            return true;
        gp4::thiscall_<0x00471df0, void>(s, 1);
    }
    gp4::thiscall_<0x00472030, void>(s, n);
    return true;
}

static __forceinline void Assign(Unknown_00471b00_str* s, const char* text) {
    uint32_t n = strlen(text);
    if (Grow(s, n)) {
        memcpy(s->Ptr04, text, n);
        s->Len08 = n;
        s->Ptr04[n] = 0;
    }
}

// Reads one line from the stream held at +8 into the string; Failed00 is set at end of
// file or when the read failed (the string is then emptied).
// FUNCTION: GP4 0x00471b00
Unknown_00471b00* __fastcall FUN_00471b00(Unknown_00471b00* self, void* /*edx*/, Unknown_00471b00_str* out) {
    char line[200];
    self->Failed00 = 0;
    if (self->File08 == 0)
        return self;
    if (gp4::cdecl_<0x005dd315, char*>(line, 200, self->File08) == 0 && !(self->File08[0xc] & 0x10)) {
        Assign(out, (const char*)0x00a4a214);
        self->Failed00 = 1;
        return self;
    }
    if (line[0] != 0)
        Assign(out, line);
    if (self->File08[0xc] & 0x10)
        self->Failed00 = 1;
    return self;
}
GP4_IMPL(0x00471b00, FUN_00471b00, "thiscall(ptr[0x10]:{0:u8, 8:nptr[0x40]:{0:ptr[0x80]:u8{=0x41,0x42,0x0a,0x41,0x41,0}, 4:i32{=0,1,2,3,8,20,45,60}, 0xc:u32{=0x41,0x01,0x51,0x11}}}, ptr[0x10]:{4:nptr[0x80]+1:{0:u8{=0,1,2,0xff}}, 8:u32[0..0x40], 0xc:u32{=0,1,2,5,0x1f,0x20,0x40}}) -> i32; gfields={0x00a4a214:u8{=0,0,0x41}, 0x00a4a215:u8{=0,0x41}, 0x00a4a216:u8{=0}}; corr={ecx+8*+0xc:const_if_zero[ecx+8*+4,0x41], arg1+0xc:const_if_zero[arg1+4,0]}")
