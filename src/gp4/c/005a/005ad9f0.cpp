#include <gp4/gp4.h>
#include <gp4/com.h>
#include <gp4/dsound.h>
#include <gp4/types/CAAudioDriverDX8EAX.h>

// Releases a COM object until its reference count reaches zero.
static inline void ReleaseAll(IUnknown_* obj) {
    while (obj->Release() > 0) {
    }
}

// Frees one channel (index & 0xffff): releases its 3D property set (+0x278) and 3D buffer (+0x260),
// stops and releases its sound buffer (+0x25c), clears its slots and frees the channel state.
// Returns 0xbbf when the channel has no sound buffer, otherwise whether Stop() returned non-zero.
// FUNCTION: GP4 0x005ad9f0
int32_t __fastcall FUN_005ad9f0(CAAudioDriverDX8EAX* self, void* /*edx*/, uint32_t index) {
    gp4::thiscall_<0x005a95a0, int>(self, index);
    uint32_t slot = index & 0xffff;
    IUnknown_** propertySets = reinterpret_cast<IUnknown_**>(self->unk_278);
    IUnknown_** buffers3d = reinterpret_cast<IUnknown_**>(self->buffers3d);
    IDirectSoundBuffer8** buffers = self->buffers;
    if (self->unk_288 != 0 && propertySets[slot] != nullptr) {
        ReleaseAll(propertySets[slot]);
        if (self->eaxListener == propertySets[slot]) {
            propertySets[slot] = nullptr;
            gp4::thiscall_<0x005adc30, int>(self);
        }
        propertySets[slot] = nullptr;
    }
    if (buffers3d[slot] != nullptr) {
        ReleaseAll(buffers3d[slot]);
        buffers3d[slot] = nullptr;
    }
    if (buffers[slot] == nullptr) {
        return 0xbbf;
    }
    int32_t stopped = buffers[slot]->Stop();
    uint8_t* channelFlags = self->channelFlags;
    if (channelFlags[slot] == 1) {
        channelFlags[slot] = 0;
        gp4::cdecl_<0x004d4710, int>(GP4_FIELD(void**, self, 0x1c)[slot]);
    }
    typedef int(__fastcall * SelfMethod)(CAAudioDriverDX8EAX*);
    if (reinterpret_cast<SelfMethod>(self->vtable[0xc / 4])(self) == 0 && buffers[slot] != nullptr) {
        ReleaseAll(buffers[slot]);
        buffers[slot] = nullptr;
    }
    reinterpret_cast<SelfMethod>(self->vtable[0x14 / 4])(self);
    gp4::thiscall_<0x005b2190, int>(self->unk_004, index);
    return stopped != 0;
}
GP4_IMPL(0x005ad9f0, FUN_005ad9f0, "thiscall(ptr[0x290]:{0:u32{=0x005f9c80}, 4:ptr[0x14]:{0xc:ptr[0x40]:u32{0,1,2}, 0x10:ptr[0x10]:bytes}, 0x14:ptr[0x40]:bytes, 0x1c:ptr[0x40]:{0*16/4:ptr[0x40]:bytes}, 0x2c:ptr[0x40]:u8{=0,1}, 0x3c:u8{=0,1}, 0x25c:ptr[0x80]:{0*32/4:nptr[16]:com=IDirectSoundBuffer}, 0x260:ptr[0x80]:{0*32/4:nptr[16]:com=IDirectSound3DBuffer}, 0x278:ptr[0x80]:{0*32/4:nptr[16]:com=IDirectSound3DBuffer}, 0x284:nptr[16]:com=IDirectSound3DBuffer, 0x288:u8{=0,1}}, u32{=0,1,2,3,0x10001}) -> i32")
