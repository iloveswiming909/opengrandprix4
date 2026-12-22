#include <gp4/gp4.h>

typedef void(__stdcall* OutputDebugStringA_t)(const char* text);

#pragma pack(push, 1)
struct Parser_00454800 {
    uint8_t Unknown00[0x11];
    uint8_t Flag11;
    char Token12[1];
};
struct Mesh_00454800 {
    uint8_t Unknown00[0x14];
    uint32_t Type14;
    uint8_t Unknown18[8];
    char Name20[0x1fc];
    Parser_00454800* Parser21c;
};
#pragma pack(pop)

static uint32_t readKeyword(Parser_00454800* parser) {
    gp4::Regs c = {};
    c.ecx = (uint32_t)(uintptr_t)parser;
    gp4::call_regs(0x0045a330, c);
    return c.eax;
}

static void appendText(char* dst, const char* src) {
    while (*dst != 0) ++dst;
    do {
        *dst++ = *src;
    } while (*src++ != 0);
}

// Reads a mesh header: the type keyword, the name token, optionally the export error flags
// (types 6 and 7), then a value and a flag keyword, and skips to the next line.
// FUNCTION: GP4 0x00454800
int __fastcall FUN_00454800(Mesh_00454800* self, void* /*edx*/, uint32_t* value, uint8_t* flag) {
    const uint32_t keyword = readKeyword(self->Parser21c);
    if (keyword == 0) {
        self->Type14 = 1;
    } else if (keyword == 0x2d) {
        self->Type14 = 2;
    } else if (keyword == 0x2f) {
        self->Type14 = 3;
    } else if (keyword == 0x32) {
        self->Type14 = 4;
        self->Parser21c->Flag11 = 1;
    } else if (keyword == 0x37) {
        self->Type14 = 5;
        self->Parser21c->Flag11 = 1;
    } else if (keyword == 0x39) {
        self->Type14 = 6;
        self->Parser21c->Flag11 = 1;
    } else if (keyword == 0x3a) {
        self->Type14 = 7;
        self->Parser21c->Flag11 = 1;
    } else {
        return (int)(keyword & 0xffffff00u);
    }

    gp4::thiscall_<0x0045a1d0, void>(self->Parser21c);
    {
        gp4::Regs c = {};
        c.ecx = (uint32_t)(uintptr_t)self->Parser21c;
        gp4::call_regs(0x0045a490, c);
    }
    {
        const char* src = self->Parser21c->Token12;
        char* dst = self->Name20;
        char ch;
        do {
            ch = *src++;
            *dst++ = ch;
        } while (ch != 0);
    }

    if (self->Type14 >= 6) {
        const uint32_t errors = gp4::thiscall_<0x0045a230, uint32_t>(self->Parser21c);
        if (errors != 0) {
            char message[0x200];
            message[0] = GP4_GLOBAL(char, 0x009fb2d4);
            for (int i = 1; i < 0x200; ++i) message[i] = 0;
            if (errors & 1) {
                appendText(message, GP4_ARRAY(const char, 0x0063ee4c));
            }
            if (errors & 2) {
                appendText(message, GP4_ARRAY(const char, 0x0063ee10));
            }
            const OutputDebugStringA_t output = GP4_IAT(OutputDebugStringA_t, 0x005f0290);
            output(GP4_ARRAY(const char, 0x0063e31c));
            output(message);
        }
    }

    *value = gp4::thiscall_<0x0045a230, uint32_t>(self->Parser21c);
    *flag = readKeyword(self->Parser21c) == 0x13;
    gp4::Regs c = {};
    c.ecx = (uint32_t)(uintptr_t)self->Parser21c;
    c.eax = (uint32_t)(uintptr_t)flag;
    gp4::call_regs(0x0045a2c0, c);
    return (int)((c.eax & 0xffffff00u) | 1u);
}
GP4_IMPL(0x00454800, FUN_00454800, "thiscall(ptr[0x224]:{*bytes, 0x21c:ptr[0x100]:{8:ptr[0x40]:{0:u32{=0,1,0x2d,0x2f,0x32,0x37,0x39,0x3a}, 4:u32{=0,1,2,3,0x00414141,0x41414141}, 8:u32{=0,1,2,3,0x13,0x2c,0x3b}, 12:u32{=0,0x13,5}}, 0x10:u8{=1}, 0x11:u8{=1}, 0x12:u8[0..255]}}, ptr[8]:bytes, ptr[8]:bytes) -> i32")
