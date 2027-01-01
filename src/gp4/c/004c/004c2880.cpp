#include <gp4/gp4.h>
#include <string.h>

#define g_dwBridgeVar_87C GP4_GLOBAL(const char*, 0x00a6987c)

// Kept out of line so the call to the CRT reverse search stays a call of its own.
static __declspec(noinline) char* FindLast_004c2880(const char* text, int character)
{
    return gp4::cdecl_<0x005db3d0, char*>(text, character);
}

// Shortens the driver's name to 13 characters for the TV overlay: "M Schumacher" and "P DE LA ROSA"
// by hand, short names as they are, others as initials and surname if that fits. The spec gives
// each driver slot one name shape.
// FUNCTION: GP4 0x004c2880
uint32_t __fastcall TVOverlay_BuildShortNameOfBestLapDriver(uint8_t* self, void* /*edx*/, int32_t)
{
    struct { char name[24]; char shortName[24]; } text;
    char* const name = text.name;
    char* const shortName = text.shortName;

    gp4::Regs regs{};
    gp4::call_regs(0x00516800, regs);

    const char* src = g_dwBridgeVar_87C;
    char* dst = name;
    while ((*dst++ = *src++) != 0) {
    }

    if (gp4::cdecl_<0x005db400, const char*>(name, "umacher")) {
        char* surname = FindLast_004c2880(name, 0x20) + 1;
        gp4::cdecl_<0x005db088, int>(shortName, "%c %s", name[0], surname);
    } else if (gp4::cdecl_<0x005db400, const char*>(name, "de la rosa")) {
        gp4::cdecl_<0x005db088, int>(shortName, "P DE LA ROSA");
    } else if (strlen(name) < 6) {
        int i = 0;
        do {
            shortName[i] = name[i];
        } while (name[i++] != 0);
    } else {
        int length = strlen(name);
        char* second = gp4::cdecl_<0x005db7d0, char*>(name, 0x20);
        if (!second) {
            if (length > 13) {
                length = 13;
            }
            gp4::cdecl_<0x005dba30, char*>(shortName, name, length);
            shortName[length + 1] = 0;
        } else {
            second++;
            char* third = gp4::cdecl_<0x005db7d0, char*>(second, 0x20);
            if (third) {
                third++;
                if (strlen(third) + 4 > 13) {
                    gp4::cdecl_<0x005dba30, char*>(shortName, name, 13);
                    shortName[14] = 0;
                } else {
                    gp4::cdecl_<0x005db088, int>(shortName, "%c %c %s", name[0], *second, third);
                }
            } else {
                if (strlen(second) + 2 > 13) {
                    gp4::cdecl_<0x005dba30, char*>(shortName, name, 13);
                    shortName[14] = 0;
                } else {
                    gp4::cdecl_<0x005db088, int>(shortName, "%c %s", name[0], second);
                }
            }
        }
    }

    return gp4::thiscall_<0x00477af0, uint32_t>(*reinterpret_cast<uint8_t**>(self + 4), shortName);
}
GP4_IMPL(0x004c2880, TVOverlay_BuildShortNameOfBestLapDriver, "thiscall(ptr[0x10]:{4:ptr[0x190]:bytes}, i32) -> u32; gfields={0x00675958:u8{=0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,0x42}, "
    "0x007c2b3c:u32{=0x6353204d}, 0x007c2b40:u32{=0x616d7568}, 0x007c2b44:u32{=0x72656863}, 0x007c2b48:u32{=0x00000000}, 0x007c2b4c:u32{=0x00000000}, 0x007c2b50:u32{=0x00000000}, "
    "0x007c2b54:u32{=0x65642050}, 0x007c2b58:u32{=0x20616c20}, 0x007c2b5c:u32{=0x61736f72}, 0x007c2b60:u32{=0x00000000}, 0x007c2b64:u32{=0x00000000}, 0x007c2b68:u32{=0x00000000}, "
    "0x007c2b6c:u32{=0x00626f42}, 0x007c2b70:u32{=0x00000000}, 0x007c2b74:u32{=0x00000000}, 0x007c2b78:u32{=0x00000000}, 0x007c2b7c:u32{=0x00000000}, 0x007c2b80:u32{=0x00000000}, "
    "0x007c2b84:u32{=0x64636241}, 0x007c2b88:u32{=0x68676665}, 0x007c2b8c:u32{=0x6c6b6a69}, 0x007c2b90:u32{=0x706f6e6d}, 0x007c2b94:u32{=0x00737271}, 0x007c2b98:u32{=0x00000000}, "
    "0x007c2b9c:u32{=0x7254204a}, 0x007c2ba0:u32{=0x696c6c75}, 0x007c2ba4:u32{=0x00000000}, 0x007c2ba8:u32{=0x00000000}, 0x007c2bac:u32{=0x00000000}, 0x007c2bb0:u32{=0x00000000}, "
    "0x007c2bb4:u32{=0x6e61754a}, 0x007c2bb8:u32{=0x62615020}, 0x007c2bbc:u32{=0x4d206f6c}, 0x007c2bc0:u32{=0x6f746e6f}, 0x007c2bc4:u32{=0x00006179}, 0x007c2bc8:u32{=0x00000000}, "
    "0x007c2bcc:u32{=0x56206f4a}, 0x007c2bd0:u32{=0x44206e61}, 0x007c2bd4:u32{=0x42207265}, 0x007c2bd8:u32{=0x68677265}, 0x007c2bdc:u32{=0x006d6965}, 0x007c2be0:u32{=0x00000000}, "
    "0x007c2be4:u32{=0x6e696548}, 0x007c2be8:u32{=0x6148207a}, 0x007c2bec:u32{=0x646c6172}, 0x007c2bf0:u32{=0x6572462d}, 0x007c2bf4:u32{=0x657a746e}, 0x007c2bf8:u32{=0x0000736e}, "
    "0x007c2bfc:u32{=0x42206c41}, 0x007c2c00:u32{=0x7943206f}, 0x007c2c04:u32{=0x00000000}, 0x007c2c08:u32{=0x00000000}, 0x007c2c0c:u32{=0x00000000}, 0x007c2c10:u32{=0x00000000}, "
    "0x007c2c14:u32{=0x69726843}, 0x007c2c18:u32{=0x61697473}, 0x007c2c1c:u32{=0x6946206e}, 0x007c2c20:u32{=0x70697474}, 0x007c2c24:u32{=0x69646c61}, 0x007c2c28:u32{=0x00000000}, "
    "0x007c2c2c:u32{=0x73656c41}, 0x007c2c30:u32{=0x00323169}, 0x007c2c34:u32{=0x00000000}, 0x007c2c38:u32{=0x00000000}, 0x007c2c3c:u32{=0x00000000}, 0x007c2c40:u32{=0x00000000}, "
    "0x007c2c44:u32{=0x64636241}, 0x007c2c48:u32{=0x68676665}, 0x007c2c4c:u32{=0x6c6b6a69}, 0x007c2c50:u32{=0x0000006d}, 0x007c2c54:u32{=0x00000000}, 0x007c2c58:u32{=0x00000000}, "
    "0x007c2c5c:u32{=0x56206f4a}, 0x007c2c60:u32{=0x42206e61}, 0x007c2c64:u32{=0x00007265}, 0x007c2c68:u32{=0x00000000}, 0x007c2c6c:u32{=0x00000000}, 0x007c2c70:u32{=0x00000000}, "
    "0x007c2c74:u32{=0x63422041}, 0x007c2c78:u32{=0x67666564}, 0x007c2c7c:u32{=0x6b6a6968}, 0x007c2c80:u32{=0x00000000}, 0x007c2c84:u32{=0x00000000}, 0x007c2c88:u32{=0x00000000}}")
