#include <gp4/gp4.h>
#include <gp4/types/Class_005f9e28.h>

typedef void (__stdcall *OutputDebugStringA_t)(const char*);
// Vtable slot 18 (+0x48): finds a keyword in the mix file and returns its offset, or -1.
typedef int (__thiscall *FindKey_t)(Class_005f9e28* self, int from, const char* key);

static __forceinline int FindKey(Class_005f9e28* self, const char* key) {
    return (*(FindKey_t*)((const uint8_t*)self->vtable + 0x48))(self, 0, key);
}

static __forceinline void Warn(const char* text) {
    GP4_IAT(OutputDebugStringA_t, 0x005f0290)(text);
}

// Reads `digits` characters at `pos` of the mix file as a decimal number.
static __forceinline int ReadNumber(Class_005f9e28* self, char* text, int pos, int digits) {
    gp4::cdecl_<0x004d4720, int>(self->stream_030, pos, 0);
    gp4::cdecl_<0x004d4790, int>(self->stream_030, text, digits);
    text[digits] = 0;
    return gp4::cdecl_<0x005ddbb4, int>(text, 0, 10);
}

// Reads the header counts of the mix file. Returns true on failure.
// FUNCTION: GP4 0x005af880
bool __fastcall FUN_005af880(Class_005f9e28* self, void* /*edx*/) {
    char text[20];

    int pos = FindKey(self, GP4_ARRAY(const char, 0x009ed30c));
    if (pos == -1) {
        Warn(GP4_ARRAY(const char, 0x009ed2e4));
        return true;
    }
    if (ReadNumber(self, text, pos + 0xb, 3) > self->columns) {
        Warn(GP4_ARRAY(const char, 0x009ed2bc));
        return true;
    }

    pos = FindKey(self, GP4_ARRAY(const char, 0x009ed2b0));
    if (pos == -1) {
        Warn(GP4_ARRAY(const char, 0x009ed288));
        return true;
    }
    if (ReadNumber(self, text, pos + 0xa, 2) > self->lines) {
        Warn(GP4_ARRAY(const char, 0x009ed260));
    }

    pos = FindKey(self, GP4_ARRAY(const char, 0x009ed250));
    if (pos == -1) {
        Warn(GP4_ARRAY(const char, 0x009ed224));
    }
    if (ReadNumber(self, text, pos + 0xd, 2) > self->row_bytes) {
        Warn(GP4_ARRAY(const char, 0x009ed1f8));
    }

    pos = FindKey(self, GP4_ARRAY(const char, 0x009ed1e8));
    if (pos == -1) {
        self->field_004 = pos;
        return false;
    }
    self->field_004 = ReadNumber(self, text, pos + 0xf, 2);
    return false;
}
GP4_IMPL(0x005af880, FUN_005af880, "thiscall(ptr[0x214]:{0:ptr[0x80]:{0x48:u32{=0x005b8140}}, 8:i32[-5..300], 0xc:i32[-5..40], 0x10:i32[-5..40], 0x30:u32{=0x9edc80}, 0x210:ptr[0x80]+0x40:{0x28:u32{=0xf612cf3f,0xf612d4ff,0xf612daff,0xf612e17f,0,0x100}}}) -> u8; globals=layout=crtw_009edc80")
