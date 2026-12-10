#include <gp4/gp4.h>
#include <gp4/types/CAAudioDriverDX8EAX.h>

#pragma pack(push, 1)
struct Listener_005b40e0 { const uint32_t* Vptr00; };
#pragma pack(pop)

typedef int32_t(__stdcall* ListenerSlot_005b40e0)(Listener_005b40e0* self, int32_t a, int32_t b);

// Forwards both arguments to 0x005a9260, then pushes the state words at +0x44 / +0x48 (or 0 when
// bit 2 of the flags at +0x40 / +0x4c is clear) into the object at +0x1d0 through its vtable
// slots +0x30 and +0x2c. Always returns 0.
// FUNCTION: GP4 0x005b40e0
int32_t __fastcall FUN_005b40e0(CAAudioDriverDX8EAX* self, void* /*edx*/, int32_t a, int32_t b)
{
    gp4::thiscall_<0x005a9260, int>(self, a, b);
    int32_t flagsAt4c = self->mode_04c;
    Listener_005b40e0* l = GP4_FIELD(Listener_005b40e0*, self, 0x1d0);
    if ((self->state_040 & 4) == 0) {
        if (l != nullptr) {
            ((ListenerSlot_005b40e0)l->Vptr00[0x30 / 4])(l, 0, 0);
        }
    } else if (l != nullptr) {
        ((ListenerSlot_005b40e0)l->Vptr00[0x30 / 4])(l, (int32_t)self->unk_044, 0);
    }
    if ((flagsAt4c & 4) == 0) {
        l = GP4_FIELD(Listener_005b40e0*, self, 0x1d0);
        if (l != nullptr) {
            ((ListenerSlot_005b40e0)l->Vptr00[0x2c / 4])(l, 0, 0);
            return 0;
        }
    } else {
        l = GP4_FIELD(Listener_005b40e0*, self, 0x1d0);
        if (l != nullptr) {
            ((ListenerSlot_005b40e0)l->Vptr00[0x2c / 4])(l, self->unk_048, 0);
        }
    }
    return 0;
}
GP4_IMPL(0x005b40e0, FUN_005b40e0, "thiscall(ptr[0x200]:{0:ptr[0x100]:{0xdc:u32{=0x005b17a0}, 0xe0:u32{=0x005cb4c0}}, 4:u32{0,1,4,0xf}, 0x24:u32{0,1,4,0xf}, 0x44:u32[0..3], 0x48:u32[0..3], 0x1d0:nptr[0x20]:{0:ptr[0x100]:{0x2c:u32{=0x005a9d40}, 0x30:u32{=0x005a9d40}}}}, u32{0,1,2,4,8,0xf}, u32{0,1,2,4,8,0xf}) -> i32")
