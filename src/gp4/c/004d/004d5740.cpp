#include <gp4/gp4.h>

// Writes the selected audio device's settings to HKLM\Software\Infogrames\Grand Prix 4\Audio:
// "GUID" (binary, byte-swapped GUID via 0x004d5b70), "Desc" and "Module" (strings) and "EAX"
// (one byte, 1 when the EAX flag at +0x148 equals 1). Returns 8 on any registry failure, else 0.
// `ret 0xc`: three stack arguments are taken and ignored.

typedef long(__stdcall* RegOpenKeyExA_t)(uint32_t, const char*, uint32_t, uint32_t, uint32_t*);
typedef long(__stdcall* RegCreateKeyExA_t)(uint32_t, const char*, uint32_t, char*, uint32_t, uint32_t,
                                           void*, uint32_t*, uint32_t*);
typedef long(__stdcall* RegSetValueExA_t)(uint32_t, const char*, uint32_t, uint32_t, const uint8_t*, uint32_t);
typedef long(__stdcall* RegCloseKey_t)(uint32_t);

#define RegOpenKeyExA GP4_IAT(RegOpenKeyExA_t, 0x005f0008)
#define RegCreateKeyExA GP4_IAT(RegCreateKeyExA_t, 0x005f0010)
#define RegSetValueExA GP4_IAT(RegSetValueExA_t, 0x005f000c)
#define RegCloseKey GP4_IAT(RegCloseKey_t, 0x005f0004)
#define g_RegClassEmpty GP4_ARRAY(char, 0x009fb2d4)

static uint32_t StrLen(const char* s) {
    uint32_t n = 0;
    while (s[n] != '\0') ++n;
    return n;
}

// FUNCTION: GP4 0x004d5740
int __fastcall FUN_004d5740(uint8_t* self, void* /*edx*/, int /*a*/, int /*b*/, int /*c*/) {
    uint32_t software;
    uint32_t infogrames;
    uint32_t gp4;
    uint32_t audio;
    uint32_t disposition;
    uint8_t guid[16];
    uint8_t eax;

    gp4::cdecl_<0x005ae990, void>();
    if (RegOpenKeyExA(0x80000002, "Software", 0, 1, &software) != 0) return 0;
    if (RegOpenKeyExA(software, "Infogrames", 0, 1, &infogrames) != 0) {
        if (RegCreateKeyExA(software, "Infogrames", 0, g_RegClassEmpty, 0, 0xf003f, nullptr, &infogrames,
                            &disposition) != 0)
            return 8;
    }
    RegCloseKey(software);
    if (RegOpenKeyExA(infogrames, "Grand Prix 4", 0, 1, &gp4) != 0) {
        if (RegCreateKeyExA(infogrames, "Grand Prix 4", 0, g_RegClassEmpty, 0, 0xf003f, nullptr, &gp4,
                            &disposition) != 0)
            return 8;
    }
    RegCloseKey(infogrames);
    if (RegOpenKeyExA(gp4, "Audio", 0, 3, &audio) != 0) {
        if (RegCreateKeyExA(gp4, "Audio", 0, g_RegClassEmpty, 0, 0xf003f, nullptr, &audio, &disposition) != 0)
            return 8;
    }
    RegCloseKey(gp4);
    gp4::stdcall_<0x004d5b70, void>(GP4_FIELD(uint32_t, self, 0x144), guid);
    if (RegSetValueExA(audio, "GUID", 0, 3, guid, 0x10) != 0) {
        RegCloseKey(audio);
        return 8;
    }
    const char* desc = GP4_FIELD(const char*, self, 0x140);
    if (RegSetValueExA(audio, "Desc", 0, 1, (const uint8_t*)desc, StrLen(desc)) != 0) {
        RegCloseKey(audio);
        return 8;
    }
    const char* module = GP4_FIELD(const char*, self, 0x13c);
    if (RegSetValueExA(audio, "Module", 0, 1, (const uint8_t*)module, StrLen(module)) != 0) {
        RegCloseKey(audio);
        return 8;
    }
    eax = GP4_FIELD(uint8_t, self, 0x148) == 1;
    if (RegSetValueExA(audio, "EAX", 0, 3, &eax, 1) != 0) {
        RegCloseKey(audio);
        return 8;
    }
    RegCloseKey(audio);
    return 0;
}
GP4_IMPL(0x004d5740, FUN_004d5740,
         "thiscall(ptr[0x150]:{*bytes, 0x13c:ptr[0x20]:bytes, 0x140:ptr[0x20]:bytes, 0x144:nptr[0x10]:bytes, 0x148:u8{=0,1,2}}, i32, i32, i32) -> i32; emu=skip:win32 RegOpenKeyExA+RegCreateKeyExA+RegSetValueExA+RegCloseKey")
