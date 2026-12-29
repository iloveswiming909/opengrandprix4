#include <gp4/gp4.h>
#include <gp4/x87.h>

// Length of a NUL-terminated string, mirroring the original's repne-scasb count.
static uint32_t scan_len_004c78d0(const char* s) {
    uint32_t ecx = 0xffffffffu;
    const char* p = s;
    for (;;) {
        const bool hit = (*p == '\0');
        ecx -= 1;
        p += 1;
        if (hit || ecx == 0) break;
    }
    return ~ecx - 1;
}

// FUNCTION: GP4 0x004c78d0
void __cdecl Weather_LoadLightingConfigWdt(const char* path) {
    char line[0x100];

    gp4::cdecl_<0x004c77a0, int>();
    bool wrongVersion = false;
    int valuesRead = 0;

    int file = gp4::stdcall_<0x0046b1a0, int>(path, GP4_ARRAY(const char, 0x00642dd0));
    if (file != 0) {
        if (gp4::cdecl_<0x005dd315, int>(line, 0x100, file) != 0 &&
            gp4::cdecl_<0x005eb150, int>(line, GP4_ARRAY(const char, 0x006600b8), 7) == 0) {
            wrongVersion = gp4::cdecl_<0x005dc0b2, int>(line + 8) != 2;
            while (gp4::stdcall_<0x0046b310, uint32_t>(file) == 0) {
                if (gp4::cdecl_<0x005dd315, int>(line, 0x100, file) != 0) {
                    if (scan_len_004c78d0(line) > 3 && line[0] != ';') {
                        const uint32_t keyAddr =
                            static_cast<uint32_t>(gp4::cdecl_<0x005db7d0, int>(line, 0x3b)) + 1;
                        const char* key = reinterpret_cast<const char*>(keyAddr);
                        int index = 0;
                        const char* name = GP4_ARRAY(const char, 0x0065f0e0);
                        while (index < 0x18) {
                            const uint32_t nameLen = scan_len_004c78d0(name);
                            if (gp4::cdecl_<0x005eb150, int>(key, name, nameLen) == 0) {
                                if (index != -1) {
                                    const double value = gp4::cdecl_<0x005dc0bd, double>(line);
                                    valuesRead += 1;
                                    GP4_ARRAY(float, 0x00a71800)[index] = static_cast<float>(value);
                                }
                                break;
                            }
                            index += 1;
                            name += 0x80;
                        }
                    }
                }
            }
        }
        gp4::stdcall_<0x0046b280, int>(file);
        if (valuesRead == 0x18 && !wrongVersion) {
            return;
        }
    }

    file = gp4::stdcall_<0x0046b1a0, int>(path, GP4_ARRAY(const char, 0x00642dcc));
    if (file != 0) {
        gp4::cdecl_<0x005dca51, int>(file, GP4_ARRAY(const char, 0x006600ac), 2);
        const float* value = GP4_ARRAY(float, 0x00a71800);
        const char* name = GP4_ARRAY(const char, 0x0065f0e0);
        int left = 0x18;
        do {
            gp4::cdecl_<0x005dca51, int>(file, GP4_ARRAY(const char, 0x0066009c),
                static_cast<double>(*value), name);
            name += 0x80;
            value += 1;
            left -= 1;
        } while (left != 0);
        gp4::stdcall_<0x0046b280, int>(file);
    }
}
GP4_IMPL(0x004c78d0, Weather_LoadLightingConfigWdt, "cdecl(ptr[0x20]:{0:u32{=0x00747761}}) -> void; gfields={0x00a05c28:u32{=0},0x00a05c38:u32{=0}}; maxinsn=20000000; wall=1500; files={*!:wdt_lighting}")
