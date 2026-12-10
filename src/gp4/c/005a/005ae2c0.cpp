#include <gp4/gp4.h>
#include <gp4/com.h>
#include <gp4/types/CAAudioDriverDX8EAX.h>

typedef int(__fastcall* ChannelMethod)(CAAudioDriverDX8EAX* self, void* /*edx*/, uint32_t index);

// Releases a COM object (vtable slot +8) and clears the pointer.
template <typename T>
static inline void ReleaseAndClear(T*& slot) {
    if (slot != nullptr) {
        reinterpret_cast<IUnknown_*>(slot)->Release();
        slot = nullptr;
    }
}

// Closes the engine: runs virtual slot 0x80 (vtable index 32) for every channel, releases the
// EAX property set (+0x284), the 3D listener (+0x1d0), the primary buffer (+0x1cc) and the
// DirectSound object (+0x1a4), and resets the state flags. Always returns 0.
// FUNCTION: GP4 0x005ae2c0
int32_t __fastcall FUN_005ae2c0(CAAudioDriverDX8EAX* self, void* /*edx*/) {
    uint16_t i = 0;
    if (self->channelCount != 0) {
        do {
            reinterpret_cast<ChannelMethod>(self->vtable[0x80 / 4])(self, nullptr, i);
            i++;
        } while (i < self->channelCount);
    }
    ReleaseAndClear(self->eaxListener);
    ReleaseAndClear(self->listener);
    ReleaseAndClear(self->object_1cc);
    ReleaseAndClear(*reinterpret_cast<void**>(&self->unk_1a4));  // IDirectSound8 stored in an int32 member
    self->flag_289 = 0;
    self->unk_288 = 0;
    self->byteTable[0x10] = 0;  // byte at +0x1a0
    self->byteTable[5] = 1;
    self->byteTable[4] = 1;
    self->flag_03b = 0;
    return 0;
}
GP4_IMPL(0x005ae2c0, FUN_005ae2c0, "thiscall(ptr[0x290]:layout=sndeng_005ac7a0) -> i32")
