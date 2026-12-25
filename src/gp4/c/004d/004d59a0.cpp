#include <gp4/gp4.h>

typedef long (__stdcall* RegOpenKeyExA_t)(void* key, const char* subKey, unsigned long options,
                                          unsigned long sam, void** result);
typedef long (__stdcall* RegCreateKeyExA_t)(void* key, const char* subKey, unsigned long reserved,
                                            char* className, unsigned long options, unsigned long sam,
                                            void* security, void** result, unsigned long* disposition);
typedef long (__stdcall* RegCloseKey_t)(void* key);

// Makes sure HKLM\Software\Infogrames\Grand Prix 4\Audio exists, creating the missing levels.
// Returns 8 if a level cannot be created, else 0 (also when "Software" cannot be opened).
// The seven stack arguments are not read.
// FUNCTION: GP4 0x004d59a0
int __stdcall FUN_004d59a0(int, int, int, int, int, int, int) {
    void* infogrames;
    void* grandPrix;
    void* software;
    unsigned long disposition;
    void* audio;

    gp4::cdecl_<0x005ae990, void>();

    const RegOpenKeyExA_t regOpen = GP4_IAT(RegOpenKeyExA_t, 0x005f0008);
    if (regOpen(reinterpret_cast<void*>(0x80000002), GP4_ARRAY(const char, 0x006604f4), 0, 1, &software) == 0) {
        const RegCreateKeyExA_t regCreate = GP4_IAT(RegCreateKeyExA_t, 0x005f0010);
        if (regOpen(software, GP4_ARRAY(const char, 0x006604e8), 0, 1, &infogrames) != 0) {
            if (regCreate(software, GP4_ARRAY(const char, 0x006604e8), 0, GP4_ARRAY(char, 0x009fb2d4), 0,
                          0xf003f, 0, &infogrames, &disposition) != 0) {
                return 8;
            }
        }
        if (regOpen(infogrames, GP4_ARRAY(const char, 0x006604d8), 0, 1, &grandPrix) != 0) {
            if (regCreate(infogrames, GP4_ARRAY(const char, 0x006604d8), 0, GP4_ARRAY(char, 0x009fb2d4), 0,
                          0xf003f, 0, &grandPrix, &disposition) != 0) {
                return 8;
            }
        }
        if (regOpen(grandPrix, GP4_ARRAY(const char, 0x006604d0), 0, 1, &audio) != 0) {
            if (regCreate(grandPrix, GP4_ARRAY(const char, 0x006604d0), 0, GP4_ARRAY(char, 0x009fb2d4), 0,
                          0xf003f, 0, &audio, &disposition) != 0) {
                return 8;
            }
        }
        const RegCloseKey_t regClose = GP4_IAT(RegCloseKey_t, 0x005f0004);
        regClose(software);
        regClose(infogrames);
        regClose(grandPrix);
        regClose(audio);
    }
    return 0;
}
GP4_IMPL(0x004d59a0, FUN_004d59a0, "stdcall(i32, i32, i32, i32, i32, i32, i32) -> i32; emu=skip:win32 RegOpenKeyExA")
