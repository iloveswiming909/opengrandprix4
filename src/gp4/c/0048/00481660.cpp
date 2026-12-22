#include <gp4/gp4.h>

#define DAT_006438e0 GP4_ARRAY(uint16_t, 0x006438e0)

static bool sameString(const uint8_t* a, const uint8_t* b) {
    while (*a == *b) {
        if (*a == 0) return true;
        ++a;
        ++b;
    }
    return false;
}

// Scans the label stream of `stream` for the line named `label` and stores the CRT result of the following text
// line (or of "Bad Label") in *self. Returns self.
// FUNCTION: GP4 0x00481660
uint32_t* __fastcall LabelFile_FindText(uint32_t* self, void* /*edx*/, void* stream, const uint8_t* label) {
    struct {
        uint8_t name[0x100];
        uint16_t text[0x100];
    } buf;
    uint8_t* name = buf.name;
    uint16_t* text = buf.text;
    uint8_t ok = static_cast<uint8_t>(gp4::thiscall_<0x00471590, int32_t>(stream, name));
    for (;;) {
        if (ok == 0) break;
        if (sameString(name, label)) {
            if (static_cast<uint8_t>(gp4::thiscall_<0x00471890, int32_t>(stream, text)) != 0) {
                *self = gp4::cdecl_<0x005dd4e7, uint32_t>(text);
                return self;
            }
            break;
        }
        ok = static_cast<uint8_t>(gp4::thiscall_<0x004715c0, int32_t>(stream, name));
    }
    *self = gp4::cdecl_<0x005dd4e7, uint32_t>(&DAT_006438e0[0]);
    return self;
}
GP4_IMPL(0x00481660, LabelFile_FindText, "thiscall(ptr[0x10]:bytes, ptr[0x100]:{8:nptr[0x20]:{0:ptr[0x200]:{0*0x40/8:u32{=0x0a0a4241}, 4*0x40/8:u32{=0x0a444300}}, 4:i32{=0,2,3,0x100}, 0xc:u32{=0x40}}}, ptr[0x10]:{0:u32{=0x4241,0x434241,0x4341,0x42}}) -> i32; gfields={0x00a05c28:u32{=0,1}}")
