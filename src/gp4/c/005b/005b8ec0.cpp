#include <gp4/gp4.h>

#define DAT_009ed62c GP4_ARRAY(const char, 0x009ed62c)   // "%6f"

// FUNCTION: GP4 0x005b8ec0
// Formats *value with "%6f", drops the fraction at '.', appends the optional
// suffix over it, then widens each character through the mapper at 0x005b8eb0
// into the u16 string at self+0xc. Returns self+0xc.
uint16_t* __fastcall MenuValue_FormatFloat(uint8_t* self, void* /*edx*/,
                                  const float* value, int /*unused*/, const char* suffix) {
    char buf[32];
    gp4::cdecl_<0x005db088, int>(buf, DAT_009ed62c, (double)*value);

    char* p = buf;
    while (*p != '.') ++p;
    if (suffix) {
        const char* q = suffix;
        while (*q) *p++ = *q++;
    }
    *p = '\0';

    uint16_t* dst = (uint16_t*)(self + 0xc);
    uint16_t* start = dst;
    // eax after the suffix copy is the suffix pointer with al = 0 (0 when the
    // suffix is NULL); its upper bits ride into every mapper call's eax/arg0.
    uint32_t ea = suffix ? ((uint32_t)(uintptr_t)suffix & 0xffffff00u) : 0u;
    gp4::Regs r = {};
    for (const char* s = buf; *s; ++s) {
        ea = (ea & 0xffffff00u) | (uint8_t)*s;
        r.eax = ea;
        r.ecx = (uint32_t)(uintptr_t)self;
        uint32_t a[1] = { ea };
        gp4::call_regs_stdcall(0x005b8eb0, r, a);
        *dst++ = (uint16_t)r.eax;
        ea = r.eax;
    }
    *dst = 0;
    return start;
}
GP4_IMPL(0x005b8ec0, MenuValue_FormatFloat, "thiscall(ptr[0x100]:bytes, ptr[8]:f32[-1000..1000], i32, nptr[0x14]:{*bytes, 0:u8{=0,0x61}, 0x10:u32{=0}}) -> i32")
