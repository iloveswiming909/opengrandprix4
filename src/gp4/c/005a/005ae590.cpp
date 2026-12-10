#include <gp4/gp4.h>
#include <gp4/types/CAAudioDriverDX8EAX.h>

typedef int32_t(__fastcall* Slot_005ae590)(CAAudioDriverDX8EAX* self, void* edx, uint32_t value);

// Replays eleven stored dwords (+0xb8 .. +0xe0) through the object's own virtual setters at vtable
// +0x174 .. +0x19c, one dword per slot in order. Always returns 0.
// FUNCTION: GP4 0x005ae590
int32_t __fastcall FUN_005ae590(CAAudioDriverDX8EAX* self, void* /*edx*/)
{
    const uint32_t* vtbl = *(const uint32_t* const*)self;
    for (int i = 0; i < 11; i++) {
        uint32_t value = GP4_FIELD(uint32_t, self, 0xb8 + 4 * i);
        vtbl = *(const uint32_t* const*)self;
        ((Slot_005ae590)vtbl[(0x174 + 4 * i) / 4])(self, nullptr, value);
    }
    return 0;
}
GP4_IMPL(0x005ae590, FUN_005ae590, "thiscall(ptr[0x290]:{0:u32{=0x005f9c80}, 0x284:u32{=0}, 0xb8*11/4:u32[0..7]}) -> i32")
