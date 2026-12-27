#include <gp4/gp4.h>

typedef void(__stdcall* OutputDebugStringA_t)(const char*);

// Flushes the event queue held at +0x0c and reports a missing queue or a failed flush to the debugger.
// FUNCTION: GP4 0x004e4e90
void __fastcall FUN_004e4e90(void* self) {
    void* queue = GP4_FIELD(void*, self, 0x0c);
    if (queue) {
        if (gp4::thiscall_<0x004e44b0, int>(queue) != 0) {
            GP4_IAT(OutputDebugStringA_t, 0x005f0290)("** CASH - Failed to flush event queue.\n");
        }
    } else {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)("Flush called on uninitialised event queue.\n");
    }
}
GP4_IMPL(0x004e4e90, FUN_004e4e90,
         "thiscall(ptr[0x100]:{0xc:nptr[0x10]:{4:ptr[0x40]:{0*16/4:nptr[0x10]:bytes}, 8:i32[-1..8]}}) -> void")
