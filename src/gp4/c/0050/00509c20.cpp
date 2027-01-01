#include <gp4/gp4.h>

enum { kVersion = 0x101, kNameSize = 50, kAddressList = 0xc };

// Shows the address of this computer on the network. Returns 1 when it was found.
// FUNCTION: GP4 0x00509c20
uint8_t __cdecl FUN_00509c20()
{
    uint8_t data[0x190];
    char name[kNameSize];
    uint8_t found = 0;
    if (gp4::stdcall_<0x005a49c0, int>(kVersion, data) != 0) return found;  // WSAStartup
    if (gp4::stdcall_<0x005a49ba, int>(name, kNameSize) == 0) {  // gethostname
        const uint32_t host = gp4::stdcall_<0x005a49b4, uint32_t>(name);  // gethostbyname
        if (host != 0) {
            const uint32_t first = GP4_GLOBAL(uint32_t, GP4_FIELD(uint32_t, host, kAddressList));
            gp4::stdcall_<0x00541da3, void>(first);  // Net_FormatIpv4AddressText_Stdcall
            found = 1;
        }
    }
    gp4::stdcall_<0x005a49ae, int>();  // WSACleanup
    return found;
}
GP4_IMPL(0x00509c20, FUN_00509c20, "cdecl() -> u8; model=0x5a49c0+0x5a49ba+0x5a49b4+0x541da3+0x5a49ae")
