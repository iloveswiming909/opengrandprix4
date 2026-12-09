#include <gp4/gp4.h>
#include <gp4/dinput8.h>

#pragma pack(push, 1)
struct Unknown_004ad3a0 { IDirectInputDevice8A* Device00; uint8_t Unknown04[0xc]; };
#pragma pack(pop)

// Releases the DirectInput device held at +0 (Unacquire, then Release) and then
// Releases the device kept in the global at 0x00a66194; returns that Release result (0 when null).
// FUNCTION: GP4 0x004ad3a0
int32_t __fastcall FUN_004ad3a0(Unknown_004ad3a0* self, void* /*edx*/) {
    if (self->Device00 != nullptr) {
        self->Device00->Unacquire();
        self->Device00->Release();
    }
    IDirectInputDevice8A* g = GP4_GLOBAL(IDirectInputDevice8A*, 0x00a66194);
    if (g != nullptr) {
        return (int32_t)g->Release();
    }
    return 0;
}
GP4_IMPL(0x004ad3a0, FUN_004ad3a0, "thiscall(ptr[0x10]:{0:nptr[16]:com=IDirectInputDevice8A}) -> i32; gfields={0x00a66194:nptr[16]:com=IDirectInputDevice8A}")
