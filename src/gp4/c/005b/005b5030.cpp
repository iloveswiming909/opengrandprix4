#include <gp4/gp4.h>

typedef void(__stdcall* OutputDebugStringA_t)(const char* text);

// Constructor of the D3D wrapper: clears the byte at +0 and the two flag bytes at 0x00b2dcf8/0x00b2dd08,
// prints "D3D Constructor!" to the debugger and returns this.
// FUNCTION: GP4 0x005b5030
uint32_t __fastcall D3DWrapper_Constructor(uint8_t* self, void* /*edx*/) {
    *self = 0;
    GP4_GLOBAL(uint8_t, 0x00b2dcf8) = 0;
    GP4_GLOBAL(uint8_t, 0x00b2dd08) = 0;
    GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x009ed59c));
    return (uint32_t)(uintptr_t)self;
}
GP4_IMPL(0x005b5030, D3DWrapper_Constructor, "thiscall(ptr[0x10]:bytes) -> u32")
