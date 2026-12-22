#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0051ad9b
// Returns the address of the "english" string at 0x008339b4.
const char* __cdecl AudioBridge_GetLanguageNamePtr_RetEAX() {
    return GP4_ARRAY(const char, 0x008339b4);
}
GP4_IMPL(0x0051ad9b, AudioBridge_GetLanguageNamePtr_RetEAX, "cdecl() -> u32")
