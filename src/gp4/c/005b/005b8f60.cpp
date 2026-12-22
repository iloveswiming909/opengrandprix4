#include <gp4/gp4.h>

// FUNCTION: GP4 0x005b8f60
// Expands the indexed string into the u16 buffer at self+0x4054. The string is a
// sequence of 10-u16 records pointed to by *(self+0x4c+index*4); a "<VARIABLE>"
// record is replaced by parameter n of the table at 0x00b308d8 (0x005baeb0) and
// the first NUL record ends the scan. Returns the buffer (0 for a null slot).
int32_t __fastcall FUN_005b8f60(uint8_t* self, void* /*edx*/, int32_t index) {
    int32_t* slot = *(int32_t**)(self + 0x4c + index * 4);
    if (slot == nullptr) {
        return 0;
    }
    const int32_t count =
        gp4::thiscall_<0x005bae70, int32_t>(GP4_ARRAY(uint8_t, 0x00b308d8), index);
    if (count == 0) {
        return *slot;
    }
    uint16_t* src = *(uint16_t**)slot;
    if (src == nullptr) {
        return (int32_t)(uintptr_t)(self + 0x4054);
    }
    uint16_t* const base = (uint16_t*)(self + 0x4054);
    int32_t len = 0;
    bool terminated = false;
    int32_t param = 1;
    if (count >= 1) {
        for (;;) {
            const uint16_t ch = *src;
            if (ch == u'<' && src[1] == u'V' && src[2] == u'A' && src[3] == u'R' &&
                src[4] == u'I' && src[5] == u'A' && src[6] == u'B' && src[7] == u'L' &&
                src[8] == u'E' && src[9] == u'>') {
                if (terminated) {
                    terminated = false;
                    param = count + 1;
                }
            } else if (!terminated) {
                base[len] = ch;
                if (ch == 0) {
                    terminated = true;
                } else {
                    ++src;
                }
                ++len;
                continue;
            } else {
                terminated = false;
                param = count + 1;
            }
            src += 10;
            len += gp4::thiscall_<0x005baeb0, int32_t>(GP4_ARRAY(uint8_t, 0x00b308d8), index,
                                                       param, (int32_t)(uintptr_t)(base + len));
            ++param;
            if (param > count) {
                break;
            }
        }
    }
    uint16_t ch = *src;
    while (ch != 0) {
        base[len] = ch;
        ++src;
        ++len;
        ch = *src;
    }
    base[len] = 0;
    return (int32_t)(uintptr_t)base;
}
GP4_IMPL(0x005b8f60, FUN_005b8f60, "thiscall(ptr[0x4100]:{0x4c*4/4:nptr[0x100]:{0:nptr[0x100]:{0:u16{=0x3c}, 2:u16{=0x56}, 4:u16{=0x41}, 6:u16{=0x52}, 8:u16{=0x49}, 0xa:u16{=0x41}, 0xc:u16{=0x42}, 0xe:u16{=0x4c}, 0x10:u16{=0x45}, 0x12:u16{=0x3e}, 0x14:u16{=0x61}}}}, i32[0..3]) -> i32; gfields={0x00b308e0*4/4:nptr[0x20]:{0xc:i32[0..4]}}")
