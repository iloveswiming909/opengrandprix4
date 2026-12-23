#include <gp4/gp4.h>

typedef void(__stdcall* OutputDebugStringA_t)(const char*);

#define DAT_00a662b8 GP4_ARRAY(uint32_t, 0x00a662b8)

// writes one "value ; comment" line for each of the 0x11f settings
static __declspec(noinline) void WriteSettingLines(uint32_t* const& table, void* file,
                                                   char* line)
{
    const uint32_t* settings = table;
    const char* comment = GP4_ARRAY(const char, 0x0064c2b8);
    int n = 0x11f;
    do {
        gp4::cdecl_<0x005db088, int>(line, GP4_ARRAY(const char, 0x0065e2e4),
                                     *settings++, comment);
        gp4::cdecl_<0x005dd9fe, int>(line, file);
        comment += 0x100;
    } while (--n != 0);
}

// FUNCTION: GP4 0x004b2cc0
int32_t __cdecl GfxCfg_SaveF1graphicsCfg(uint32_t* settings, char* path, uint8_t force)
{
    char backup[512];

    // only al is the flag; callers see the upper bytes of whatever eax last held
    if (force == 0) {
        uint32_t loaded = GP4_GLOBAL(uint32_t, 0x00a662b8);
        if (loaded != 0)
            return (loaded & 0xffffff00) | 1;
    }
    if (path == 0)
        path = GP4_GLOBAL(char*, 0x0064c2b0);
    if (settings == 0)
        settings = DAT_00a662b8;

    // keep the previous file as <name>.BAK
    if (gp4::cdecl_<0x005dc8e2, int>(path, 0) == 0) {
        const char* src = path;
        char* dst = backup;
        char c;
        do {
            c = *src++;
            *dst++ = c;
        } while (c != '\0');

        char* dot = gp4::cdecl_<0x005db3d0, char*>(backup, 0x2e);
        if (dot != 0)
            *dot = '\0';

        char* end = backup;
        while (*end != '\0')
            ++end;
        *(uint32_t*)end = GP4_GLOBAL(uint32_t, 0x0065e330);
        end[4] = GP4_GLOBAL(char, 0x0065e334);

        if (gp4::cdecl_<0x005dc8e2, int>(backup, 0) == 0) {
            if (gp4::cdecl_<0x005dda7a, int>(backup) == -1)
                GP4_IAT(OutputDebugStringA_t, 0x005f0290)(
                    GP4_ARRAY(const char, 0x0065e2f0));
        }
        gp4::cdecl_<0x005dda4c, int>(path, backup);
    }

    // pack the low bytes of the two groups of tested frame rates
    uint32_t packed = 0;
    for (int i = 0; i < 4; ++i)
        packed = (packed << 8) + (GP4_ARRAY(uint32_t, 0x00a4a2e0)[i] & 0xff);
    GP4_GLOBAL(uint32_t, 0x00a662e0) = packed;

    packed = 0;
    for (int j = 0; j < 4; ++j)
        packed = (packed << 8) + (GP4_ARRAY(uint32_t, 0x00a4a2f0)[j] & 0xff);
    GP4_GLOBAL(uint32_t, 0x00a662e4) = packed;

    void* file = gp4::cdecl_<0x005dc713, void*>(path, GP4_ARRAY(const char, 0x00642dcc));
    if (file != 0) {
        WriteSettingLines(settings, file, backup);
        uint32_t closed = gp4::stdcall_<0x0046b280, int>(file);
        return (closed & 0xffffff00) | 1;
    }
    return 0;
}
GP4_IMPL(0x004b2cc0, GfxCfg_SaveF1graphicsCfg, "cdecl(nptr[0x480]:i32[-100..100], nptr[0x40]:u8{0x61,0x2e,0x62,0x00}, u8{=0,1}) -> i32; gfields={0x00a662b8:u32{=0,1}, 0x00a4a2e0*8:u32}; maxinsn=100000000; wall=3600")
