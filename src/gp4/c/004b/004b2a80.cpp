#include <gp4/gp4.h>

typedef void (__stdcall* OutputDebugStringA_t)(const char*);

#define DAT_0064c2b0 GP4_GLOBAL(const char*, 0x0064c2b0)
#define DAT_00a662e0 GP4_GLOBAL(int32_t, 0x00a662e0)
#define DAT_00a662e4 GP4_GLOBAL(int32_t, 0x00a662e4)
#define g_anGfxCfg_Settings_0x11f GP4_ARRAY(int32_t, 0x00a662b8)
#define g_anGfxAuto_TestedFpsByPerfLevel_8 GP4_ARRAY(int32_t, 0x00a4a2e0)
#define DAT_00a4a2f0 GP4_ARRAY(int32_t, 0x00a4a2f0)

// FUNCTION: GP4 0x004b2a80
// Loads f1graphics.cfg ("name; value" lines) into the graphics settings table, then unpacks
// two packed dwords into byte arrays. A missing or incomplete entry rewrites the file.
int __cdecl LoadGraphicsCfg(int32_t* settings, const char* fileName)
{
    char line[0x100];
    char loaded[0x11f];
    bool ok = false;

    if (fileName == nullptr) {
        fileName = DAT_0064c2b0;
    }
    if (settings == nullptr) {
        settings = g_anGfxCfg_Settings_0x11f;
    }

    int file = gp4::cdecl_<0x005dc713, int>(fileName, GP4_ARRAY(const char, 0x00642dd0));
    if (file != 0) {
        gp4::cdecl_<0x004b22c0, int>(settings);
        for (int k = 0; k < 0x11f; k++) {
            loaded[k] = 0;
        }
        bool rewrite = false;
        const OutputDebugStringA_t debugString = GP4_IAT(OutputDebugStringA_t, 0x005f0290);

        while (gp4::cdecl_<0x005dd315, int>(line, 0x100, file) != 0) {
            char* value = gp4::cdecl_<0x005db7d0, char*>(line, 0x3b);
            if (value == nullptr) {
                debugString(GP4_ARRAY(const char, 0x0065e224));
                debugString(line);
                debugString(GP4_ARRAY(const char, 0x0063e31c));
                rewrite = true;
            } else {
                value += 2;
                uint32_t i = 0;
                const char* name = GP4_ARRAY(const char, 0x0064c2b8);
                do {
                    char* newline = gp4::cdecl_<0x005db3d0, char*>(value, 10);
                    if (newline != nullptr) {
                        *newline = '\0';
                    }
                    if (gp4::cdecl_<0x005dc930, int>(value, name) == 0) {
                        int number = gp4::cdecl_<0x005dc0b2, int>(line);
                        loaded[i] = 1;
                        settings[i] = number;
                        break;
                    }
                    i++;
                    name += 0x100;
                } while (i < 0x11f);
                if (i == 0x11f) {
                    debugString(GP4_ARRAY(const char, 0x0065e2b8));
                    debugString(line);
                    debugString(GP4_ARRAY(const char, 0x0063e31c));
                }
            }
        }
        gp4::stdcall_<0x0046b280, int>(file);
        ok = true;

        uint32_t i = 0;
        const char* name = GP4_ARRAY(const char, 0x0064c2b8);
        do {
            if (!loaded[i]) {
                debugString(GP4_ARRAY(const char, 0x0065e288));
                debugString(name);
                debugString(GP4_ARRAY(const char, 0x0065e274));
                rewrite = true;
            }
            i++;
            name += 0x100;
        } while (i < 0x11f);
        if (rewrite) {
            debugString(GP4_ARRAY(const char, 0x0065e250));
            gp4::cdecl_<0x004b2cc0, int>(settings, fileName, 1);
        }
    } else {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x0065e204));
    }

    int32_t packed = DAT_00a662e0;
    for (int i = 3; i >= 0; i--) {
        g_anGfxAuto_TestedFpsByPerfLevel_8[i] = packed & 0xff;
        packed >>= 8;
    }
    packed = DAT_00a662e4;
    for (int j = 3; j >= 0; j--) {
        DAT_00a4a2f0[j] = packed & 0xff;
        packed >>= 8;
    }
    return (0x00a4a2ec & ~0xff) | (ok ? 1 : 0);
}
GP4_IMPL(0x004b2a80, LoadGraphicsCfg, "cdecl(nptr[0x480]:bytes, nptr[0x40]:u8{0x66,0x2e,0}) -> i32; globals=fuzz:i32+layout=crt_stream_table_00b476f8; gfields={0x00a662e0:i32, 0x00a662e4:i32, 0x0064c2b8:u8{=0,0x66}, 0x0064c3b8:u8{=0,0x67}, 0x0065e0b8:u8{=0,0x68}}")
