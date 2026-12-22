#include <gp4/gp4.h>

#define STR_00642c34 GP4_ARRAY(const char, 0x00642c34)
#define STR_00642c30 GP4_ARRAY(const char, 0x00642c30)
#define STR_00642c2c GP4_ARRAY(const char, 0x00642c2c)
#define STR_00642c24 GP4_ARRAY(const char, 0x00642c24)
#define STR_00642c20 GP4_ARRAY(const char, 0x00642c20)
#define STR_00642c1c GP4_ARRAY(const char, 0x00642c1c)
#define STR_00642c14 GP4_ARRAY(const char, 0x00642c14)

static int Cmp(const char* a, const char* b) { return gp4::cdecl_<0x005dc930, int>(a, b); }

// Parses a config word into *out: boolean words when asBool is set, otherwise "no"-style word -> 0 or a number.
// FUNCTION: GP4 0x00478b00
int __cdecl Config_ParseValue(const char* text, int* out, int asBool) {
    if (Cmp(text, STR_00642c34) == 0) return 0;
    if (asBool != 0) {
        if (Cmp(text, STR_00642c30) == 0 || Cmp(text, STR_00642c2c) == 0 || Cmp(text, STR_00642c24) == 0) {
            *out = 1;
            return 1;
        }
        if (Cmp(text, STR_00642c20) == 0 || Cmp(text, STR_00642c1c) == 0 || Cmp(text, STR_00642c14) == 0) {
            *out = 0;
            return 1;
        }
        return 0;
    }
    if (Cmp(text, STR_00642c20) == 0) {
        *out = 0;
        return 1;
    }
    int v = gp4::cdecl_<0x005dc0b2, int>(text);
    if (v == 0) return 0;
    *out = v;
    return 1;
}
GP4_IMPL(0x00478b00, Config_ParseValue, "cdecl(u32{=0x642c34,0x642c30,0x642c2c,0x642c24,0x642c20,0x642c1c,0x642c14}, ptr[8]:bytes, i32{=0,1}) -> i32")
