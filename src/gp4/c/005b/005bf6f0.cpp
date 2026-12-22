#include <gp4/gp4.h>

#pragma pack(push, 1)
struct WideText_005bf6f0 {
    const uint16_t* Chars00;
};
#pragma pack(pop)

// Recognises a markup tag at the start of a wide string: "<LINK>", "<ITALIC>" or
// "<VARIABLE>" (LINK/ITALIC also after a leading backslash, which shifts them by one
// character). Returns 1/2 (link), 3/4 (italic) or 5 (variable) for a closing '>',
// the same code + 0x400 for a newline, and 0 when no known tag starts the string.
// FUNCTION: GP4 0x005bf6f0
int __stdcall Text_RecogniseMarkupTag(const WideText_005bf6f0* text) {
    const uint16_t* s = text->Chars00;
    const unsigned int skip = (s[1] == 0x5c) ? 1 : 0;
    const uint16_t first = s[skip + 1];
    if (first == 0x4c) {
        if (s[skip + 2] == 0x49 && s[skip + 3] == 0x4e && s[skip + 4] == 0x4b) {
            const uint16_t end = s[skip + 5];
            if (end == 0x3e) return (skip != 0) + 1;
            if (end == 0x0a) return (skip != 0) + 0x401;
        }
    } else if (first == 0x49) {
        if (s[skip + 2] == 0x54 && s[skip + 3] == 0x41 && s[skip + 4] == 0x4c &&
            s[skip + 5] == 0x49 && s[skip + 6] == 0x43) {
            const uint16_t end = s[skip + 7];
            if (end == 0x3e) return (skip != 0) + 3;
            if (end == 0x0a) return (skip != 0) + 0x403;
        }
    } else if (s[1] == 0x56) {
        if (s[2] == 0x41 && s[3] == 0x52 && s[4] == 0x49 && s[5] == 0x41 &&
            s[6] == 0x42 && s[7] == 0x4c && s[8] == 0x45) {
            const uint16_t end = s[9];
            if (end == 0x3e) return 5;
            if (end == 0x0a) return 0x405;
        }
    }
    return 0;
}
GP4_IMPL(0x005bf6f0, Text_RecogniseMarkupTag, "stdcall(ptr[0x8]:{0:ptr[0x20]:{2:u32{=0x0049004c,0x004c005c,0x00540049,0x0049005c,0x00410056}, 6:u32{=0x004b004e,0x004e0049,0x004c0041,0x00410054,0x00490052}, 10:u32{=0x0000003e,0x0000000a,0x003e004b,0x000a004b,0x00430049,0x0049004c,0x00420041}, 14:u32{=0x0000003e,0x0000000a,0x003e0043,0x000a0043,0x0045004c}, 18:u32{=0x0000003e,0x0000000a}}}) -> i32")
