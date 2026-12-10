#include <gp4/gp4.h>
#include <gp4/types/CAAudioDriverDX8EAX.h>

// Destructor body of the DirectSound engine object: stamps vtable 0x005f9c80, frees three
// heap blocks (the busy byte +0x3c is set around the first free), then runs the middle class
// destructor 0x005b2cd0. Blocks at +0x26c and +0x270 are in the header's unnamed padding.
// FUNCTION: GP4 0x005ac8a0
void __fastcall CAAudioDriverDX8EAX_Destructor(CAAudioDriverDX8EAX* self, void* /*edx*/)
{
    self->vtable = reinterpret_cast<const uint32_t*>(0x005f9c80);
    self->busy = 1;
    gp4::cdecl_<0x00446a60, int>(reinterpret_cast<uint32_t>(self->unk_278));
    self->busy = 0;
    gp4::cdecl_<0x00446a60, int>(GP4_FIELD(uint32_t, self, 0x26c));
    gp4::cdecl_<0x00446a60, int>(GP4_FIELD(uint32_t, self, 0x270));
    gp4::thiscall_<0x005b2cd0, void>(self);
}
GP4_IMPL(0x005ac8a0, CAAudioDriverDX8EAX_Destructor, "thiscall(ptr[0x290]:layout=sndeng_005ac7a0) -> void")
