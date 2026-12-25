#include <gp4/gp4.h>
#include <string.h>

// Writes a short display form of a driver's name into shortName: two fixed spellings for special
// names, otherwise the surname (truncated to 13 characters) with its first letter upper-cased.
// FUNCTION: GP4 0x0047a8f0
void __stdcall FUN_0047a8f0(char* fullName, char* shortName) {
    if (gp4::cdecl_<0x005db400, char*>(fullName, GP4_ARRAY(const char, 0x006433c0)) != nullptr) {
        if (*fullName == 'm') {
            gp4::cdecl_<0x005db088, int>(shortName, GP4_ARRAY(const char, 0x006433b0));
            return;
        }
        gp4::cdecl_<0x005db088, int>(shortName, GP4_ARRAY(const char, 0x006433a0));
        return;
    }
    if (gp4::cdecl_<0x005db400, char*>(fullName, GP4_ARRAY(const char, 0x00643394)) != nullptr) {
        gp4::cdecl_<0x005db088, int>(shortName, GP4_ARRAY(const char, 0x00643388));
        return;
    }
    char* surname = gp4::cdecl_<0x005db7d0, char*>(fullName, ' ') + 1;
    char* next = gp4::cdecl_<0x005db7d0, char*>(surname, ' ');
    if (next != nullptr) {
        surname = next + 1;
    }
    if (strlen(surname) > 0xe) {
        gp4::cdecl_<0x005dba30, char*>(shortName, surname, 0xd);
        const int first = static_cast<signed char>(*shortName);
        shortName[0xe] = 0;
        *shortName = static_cast<char>(gp4::cdecl_<0x005dd19b, int>(first));
        return;
    }
    char* dest = shortName;
    char c;
    do {
        c = *surname;
        *dest = c;
        ++surname;
        ++dest;
    } while (c != 0);
    const int initial = static_cast<signed char>(*shortName);
    const int upper = gp4::cdecl_<0x005dd19b, int>(initial);
    *shortName = static_cast<char>(upper);
}
GP4_IMPL(0x0047a8f0, FUN_0047a8f0, "stdcall(ptr[0x40]:{0:u32{=0x2078206d,0x20792078}, 4:u32{=0x63616d75,0x6c206564,0x64636261}, 8:u32{=0x00726568,0x6f722061,0x67206665}, 12:u32{=0x00006173,0x6b6a6968,0}, 16:u32{=0x6f6e6d6c,0x00006f6e,0}, 20:u32{=0x74737271,0}}, ptr[0x40]:bytes) -> void")
