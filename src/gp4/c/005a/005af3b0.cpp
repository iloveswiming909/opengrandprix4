#include <gp4/gp4.h>
#include <gp4/types/Class_005f9e28.h>
#include <string.h>

// Virtual slot 18 (+0x48): finds a key in the open mix file and returns its offset, or -1.
typedef int(__fastcall* FindKey_t)(Class_005f9e28*, void*, int, const char*);

// Virtual slot 17: reads `digits` characters following `name` in the open mix file, converts them with the
// base 10 conversion at 0x005ddbb4 and stores the low 16 bits in *out.
// FUNCTION: GP4 0x005af3b0
bool __fastcall FUN_005af3b0(Class_005f9e28* self, void* /*edx*/, int32_t rewind, const char* name, char digits,
                             uint16_t* out) {
    int count = digits;
    char* text = reinterpret_cast<char*>(gp4::cdecl_<0x00446a40, int>(count + 1));
    if (!text) return false;
    int offset = (*reinterpret_cast<FindKey_t* const*>(self))[0x48 / 4](self, 0, rewind, name);
    if (offset == -1) return false;
    gp4::cdecl_<0x004d4720, int>(self->stream_030, static_cast<int>(strlen(name)) + offset, 0);
    gp4::cdecl_<0x004d4790, uint32_t>(self->stream_030, text, count);
    text[count] = 0;
    *out = static_cast<uint16_t>(gp4::cdecl_<0x005ddbb4, int>(text, 0, 10));
    gp4::cdecl_<0x00446a60, int>(text);
    return true;
}
GP4_IMPL(0x005af3b0, FUN_005af3b0, "thiscall(ptr[0x40]:{0:u32{=0x005f9e28}, 0x30:u32{=0x9edc80}}, i32[0..1], ptr[0x10]:{0:u32{=0x756c6f56}, 4:u8{=0x6d}, 5:u8{=0x65}, 6:u8{=0x2c}}, i32[0..6], ptr[0x10]:bytes) -> u8; gfields={0x009edc80:ptr[0x210]:{0*0x84/4:u32{=0x31313131,0x32323235,0x39393939,0x20352d31}, 0x10:u32{=0x756c6f56,0x756c6f56,0x756c6f56,0x756c6f57}, 0x14:u8{=0x6d}, 0x15:u8{=0x65}, 0x16:u8{=0x2c}, 0x90:u32{=0x756c6f56,0x756c6f57}, 0x94:u8{=0x6d}, 0x95:u8{=0x65}, 0x96:u8{=0x2c}, 0x80:u8{=0x30,0x31,0x35,0x39,0x2d,0x20}, 0x81:u8{=0x30,0x31,0x35,0x39,0x2d,0x20}, 0x82:u8{=0x30,0x31,0x35,0x39,0x2d,0x20}, 0x103:u8{=0x30,0x31,0x32,0x39,0x2d}, 0x104:u8{=0x30,0x31,0x32,0x39,0x2d}}, 0x009edc84:u32{=0x209}, 0x009edc8c:u32{=0x108}, 0x009edc98:u32{=0x1000}}; allocfail=1")
