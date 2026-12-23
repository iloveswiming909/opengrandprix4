#include <gp4/gp4.h>

// Length of the NUL-terminated string at s, mirroring the original's
// ecx=-1; repne scasb al,[edi]; not ecx; dec ecx sequence
// (result = strlen(s), or 0xfffffffe when no NUL is found).
static uint32_t scan_len(const char* s) {
    uint32_t ecx = 0xffffffffu;
    const char* p = s;
    for (;;) {
        const bool hit = (*p == '\0');
        ecx -= 1;
        p += 1;
        if (hit || ecx == 0) break;
    }
    return ~ecx - 1;  // not ecx; dec ecx
}

// FUNCTION: GP4 0x0046b5c0
// Wad entry open helper: picks _O_BINARY (0x8000) / _O_TEXT (0x4000) from the
// mode string (callee 0x005dcfe7 = tolower, compared with 't'), sets the archive
// stream's mode on its handle (callee 0x005dca8d = _setmode, handle at FILE+0x10),
// compares the name prefix (callee 0x005eb150 = case-insensitive strncmp) and then
// scans the wad index at [0x00a03a20] (0x88-byte records: name at +0, data offset
// at +0x80) for a case-insensitive name match (callee 0x005dc930 = strcasecmp).
// On a match it seeks the archive FILE* (0x00a03a18, callee 0x005dcb47 = fseek) to
// the entry offset and records the opened entry. Returns the archive FILE*, 0 on
// failure. Name: provisional, from the disassembly and callee behaviour.
int __stdcall FUN_0046b5c0(const char* param_1, const char* param_2) {
    const uint32_t opened = GP4_GLOBAL(uint32_t, 0x00a05c2c);
    if (static_cast<int32_t>(opened) > 0) {
        const uint32_t pos = gp4::cdecl_<0x005dcc00, uint32_t>(GP4_GLOBAL(uint32_t, 0x00a03a18));
        const uint32_t n = GP4_GLOBAL(uint32_t, 0x00a05c2c);
        GP4_ARRAY(uint32_t, 0x00a03710)[n * 3] = pos;
    }

    uint32_t flags = 0x8000;  // _O_BINARY
    if (scan_len(param_2) != 0) {
        for (uint32_t i = 0;;) {
            if (gp4::cdecl_<0x005dcfe7, int>(static_cast<int>(static_cast<signed char>(param_2[i]))) == 0x74) {
                flags = 0x4000;  // _O_TEXT
                break;
            }
            i += 1;
            if (i >= scan_len(param_2)) break;
        }
    }

    uint8_t* archive = reinterpret_cast<uint8_t*>(GP4_GLOBAL(uint32_t, 0x00a03a18));
    gp4::cdecl_<0x005dca8d, int>(*reinterpret_cast<uint32_t*>(archive + 0x10), flags);
    const int32_t g08 = GP4_GLOBAL(int32_t, 0x00a03608);
    uint32_t name = reinterpret_cast<uint32_t>(param_1);
    if (gp4::cdecl_<0x005eb150, int>(param_1, &GP4_GLOBAL(uint32_t, 0x00a03612), g08 - 2) == 0)
        name = static_cast<uint32_t>(g08 - 1) + name;

    uint32_t count = GP4_GLOBAL(uint32_t, 0x00a03a1c);
    uint32_t idx = GP4_GLOBAL(uint32_t, 0x00a05c3c);
    uint32_t tried = 0;
    if (count != 0) {
        for (;;) {
            if (idx >= count) idx = 0;
            uint8_t* rec = reinterpret_cast<uint8_t*>(GP4_GLOBAL(uint32_t, 0x00a03a20)) + idx * 0x88;
            if (gp4::cdecl_<0x005dc930, int>(reinterpret_cast<const char*>(name), rec) == 0) break;
            count = GP4_GLOBAL(uint32_t, 0x00a03a1c);
            idx += 1;
            tried += 1;
            if (tried >= count) return 0;
        }
        uint8_t* rec = reinterpret_cast<uint8_t*>(GP4_GLOBAL(uint32_t, 0x00a03a20)) + idx * 0x88;
        GP4_GLOBAL(uint32_t, 0x00a05c3c) = idx;
        if (rec != 0) {
            archive = reinterpret_cast<uint8_t*>(GP4_GLOBAL(uint32_t, 0x00a03a18));
            const uint32_t cur = gp4::cdecl_<0x005dcc00, uint32_t>(archive);
            const uint32_t offset = *reinterpret_cast<uint32_t*>(rec + 0x80);
            if (cur != offset) {
                archive = reinterpret_cast<uint8_t*>(GP4_GLOBAL(uint32_t, 0x00a03a18));
                gp4::cdecl_<0x005dcb47, int>(archive, offset, 0);
            }
            const uint32_t n = GP4_GLOBAL(uint32_t, 0x00a05c2c);
            const uint32_t off2 = *reinterpret_cast<uint32_t*>(rec + 0x80);
            GP4_ARRAY(uint32_t, 0x0a0371c)[n * 3] = off2;
            GP4_ARRAY(uint32_t, 0x0a03720)[n * 3] = flags;
            GP4_ARRAY(uint32_t, 0x0a03718)[n * 3] = reinterpret_cast<uint32_t>(rec);
            const uint32_t ret = GP4_GLOBAL(uint32_t, 0x00a03a18);
            GP4_GLOBAL(uint32_t, 0x00a05c2c) = n + 1;
            return static_cast<int>(ret);
        }
    }
    return 0;
}
GP4_IMPL(0x0046b5c0, FUN_0046b5c0, "stdcall(ptr[0x100]:{*bytes, 0:u8{0x00,0x41}, 0x10:u8{=0}}, ptr[0x20]:{*bytes, 0:u8{0x00,0x74,0x61}, 0x10:u8{=0}}) -> i32; gfields={0x00a05c2c:i32[0..15], 0x00a03a18:u32{=0x9edc80}, 0x00a03608:i32[1..64], 0x00a03a1c:u32[0..8], 0x00a03a20:ptr[0x1000]:{0x80*28/0x88:u32{=0x00000000,0xffffffff}}, 0x00a05c3c:u32{=0x0,0x1,0x2,0x3}}")
