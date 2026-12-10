#include <gp4/gp4.h>
#include <gp4/types/CAAudioDriverDX8EAX.h>

// CAAudioDriverDX8EAX constructor: runs the base constructor 0x005b2b70, stores
// vtable 0x005f9c80, allocates the per-channel tables and clears them.
// +0x268, +0x26c and +0x270 sit in the header's unnamed padding (u16 counter and two heap blocks).
// FUNCTION: GP4 0x005ac7a0
int32_t __fastcall CAAudioDriverDX8EAX_Constructor(CAAudioDriverDX8EAX* self, void* /*edx*/, uint32_t arg0, int32_t arg1, int32_t arg2) {
    gp4::thiscall_<0x005b2b70, int>(self, arg0, arg1, arg2);
    self->vtable = reinterpret_cast<const uint32_t*>(0x005f9c80);
    GP4_FIELD(void*, self, 0x26c) = gp4::cdecl_<0x00446a40, void*>((arg0 & 0xffff) * 2);
    GP4_FIELD(void*, self, 0x270) = gp4::cdecl_<0x00446a40, void*>(arg0 & 0xffff);
    self->flag_274 = 1;
    self->byteTable[5] = 1;
    self->byteTable[4] = 1;
    GP4_FIELD(uint16_t, self, 0x268) = 0;
    self->unk_288 = 0;
    self->flag_289 = 0;
    uint32_t* table = static_cast<uint32_t*>(gp4::cdecl_<0x00446a40, void*>((uint32_t)self->channelCount << 2));
    self->unk_278 = table;
    self->eaxListener = 0;
    uint16_t i = 0;
    if (self->channelCount != 0) {
        do {
            table[i] = 0;
            i++;
        } while (i < self->channelCount);
    }
    return (int32_t)(intptr_t)self;
}
GP4_IMPL(0x005ac7a0, CAAudioDriverDX8EAX_Constructor, "thiscall(ptr[0x290]:bytes, u32{=0,1,4,32}, i32{=10}, i32[0..4]) -> i32; wall=900")
