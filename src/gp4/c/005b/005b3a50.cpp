#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Com_005b3a50;
struct ComVtbl_005b3a50 {
    void* slot00[2];
    uint32_t(__stdcall* Release)(Com_005b3a50* self);                    // +0x08
    void* slot0c[15];
    int32_t(__stdcall* Stop)(Com_005b3a50* self);                        // +0x48
};
struct Com_005b3a50 { const ComVtbl_005b3a50* vtable; };
struct Sound_005b3a50;
struct SoundVtbl_005b3a50 {
    void* slot00[3];
    int32_t(__fastcall* Lock)(Sound_005b3a50* self, void* edx);          // +0x0c
    void* slot10;
    void(__fastcall* Unlock)(Sound_005b3a50* self, void* edx);           // +0x14
};
struct Sound_005b3a50 {
    const SoundVtbl_005b3a50* vtable;
    void* channels;                       // +0x004
    uint8_t Unknown08[0x14];
    void** blocks;                        // +0x01c
    uint8_t Unknown20[0xc];
    uint8_t* channelFlags;                // +0x02c
    uint8_t Unknown30[0x22c];
    Com_005b3a50** buffers;               // +0x25c
    Com_005b3a50** buffers3d;             // +0x260
};
#pragma pack(pop)

// Releases the channel's two sound buffers (after stopping the first), frees its flagged data block
// and returns the channel to the allocator at +4. Returns 0xbbf when the channel has no buffer,
// else whether Stop failed.
// FUNCTION: GP4 0x005b3a50
int32_t __fastcall FUN_005b3a50(Sound_005b3a50* self, void* /*edx*/, uint32_t channel) {
    uint32_t index = channel & 0xffff;
    if (self->buffers3d[index] != nullptr) {
        while (self->buffers3d[index]->vtable->Release(self->buffers3d[index]) > 0) {
        }
        self->buffers3d[index] = nullptr;
    }
    Com_005b3a50* buffer = self->buffers[index];
    if (buffer == nullptr) {
        return 0xbbf;
    }
    int32_t result = buffer->vtable->Stop(buffer);
    if (self->channelFlags[index] == 1) {
        self->channelFlags[index] = 0;
        gp4::cdecl_<0x004d4710, int>(self->blocks[index]);
    }
    if (self->vtable->Lock(self, nullptr) == 0) {
        while (self->buffers[index]->vtable->Release(self->buffers[index]) > 0) {
        }
        self->buffers[index] = nullptr;
    }
    self->vtable->Unlock(self, nullptr);
    gp4::thiscall_<0x005b2190, int>(self->channels, channel);
    return result != 0;
}
GP4_IMPL(0x005b3a50, FUN_005b3a50, "thiscall(ptr[656]:layout=sound_005f9eb8, u32{=0,1,2,3,4,5,6,7,0x10003,0xffff0007}) -> i32")
