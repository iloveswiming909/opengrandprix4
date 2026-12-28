#include <gp4/gp4.h>

#define STR_00642c34 GP4_ARRAY(const char, 0x00642c34)
#define STR_00642c30 GP4_ARRAY(const char, 0x00642c30)
#define STR_00642c2c GP4_ARRAY(const char, 0x00642c2c)
#define STR_00642c24 GP4_ARRAY(const char, 0x00642c24)
#define STR_00642c20 GP4_ARRAY(const char, 0x00642c20)
#define STR_00642c1c GP4_ARRAY(const char, 0x00642c1c)
#define STR_00642c14 GP4_ARRAY(const char, 0x00642c14)

// True when the runtime's string comparison finds the two equal. It can leave edx alone, so edx is passed on.
static bool IsWord(gp4::Regs* r, const char* text, const char* word) {
    const uint32_t args[2] = {reinterpret_cast<uint32_t>(text), reinterpret_cast<uint32_t>(word)};
    gp4::call_regs_cdecl(0x005dc930, *r, args);
    return r->eax == 0;
}

// Parses a config word into *out: boolean words when asBool is set, otherwise "no"-style word -> 0 or a number.
// The caller can read edx as well as eax after the call, so edx is kept as the original leaves it.
// FUNCTION: GP4 0x00478b00
void __cdecl Config_ParseValue(gp4::Regs* r, const char* text, int* out, int asBool) {
    if (IsWord(r, text, STR_00642c34)) {
        r->eax = 0;
        return;
    }
    if (asBool != 0) {
        if (IsWord(r, text, STR_00642c30) || IsWord(r, text, STR_00642c2c) || IsWord(r, text, STR_00642c24)) {
            *out = 1;
            r->eax = 1;
            return;
        }
        if (IsWord(r, text, STR_00642c20) || IsWord(r, text, STR_00642c1c) || IsWord(r, text, STR_00642c14)) {
            *out = 0;
            r->eax = 1;
            return;
        }
        r->eax = 0;
        return;
    }
    if (IsWord(r, text, STR_00642c20)) {
        *out = 0;
        r->edx = reinterpret_cast<uint32_t>(out);
        r->eax = 1;
        return;
    }
    const uint32_t args[1] = {reinterpret_cast<uint32_t>(text)};
    gp4::call_regs_cdecl(0x005dc0b2, *r, args);
    const int value = static_cast<int>(r->eax);
    if (value == 0) return;
    *out = value;
    r->eax = 1;
}
GP4_IMPL(0x00478b00, Config_ParseValue, "regs(edx:u32, arg0:u32{=0x642c34,0x642c30,0x642c2c,0x642c24,0x642c20,0x642c1c,0x642c14}, arg1:ptr[8]:bytes, arg2:i32{=0,1}) -> (eax, edx)")
