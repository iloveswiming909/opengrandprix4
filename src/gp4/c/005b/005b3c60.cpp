#include <gp4/gp4.h>
#include <gp4/dsound.h>

#pragma pack(push, 1)
struct Unknown_005b3c60 {
    uint8_t Unknown00[0x260];
    IDirectSound3DBuffer** Buffers3d260;
};
#pragma pack(pop)

// Sets the maximum and then the minimum distance (deferred) of one channel's 3D buffer. Returns 0xbbf
// without a buffer, 1 if either call fails, 0 otherwise.
// FUNCTION: GP4 0x005b3c60
uint32_t __fastcall FUN_005b3c60(Unknown_005b3c60* self, void* /*edx*/, uint32_t channel,
                                 float minDistance, float maxDistance) {
    uint32_t index = channel & 0xffff;
    if (self->Buffers3d260[index] == 0) {
        return 0xbbf;
    }
    if (self->Buffers3d260[index]->SetMaxDistance(maxDistance, 1) != 0) {
        return 1;
    }
    return self->Buffers3d260[index]->SetMinDistance(minDistance, 1) != 0;
}
GP4_IMPL(0x005b3c60, FUN_005b3c60,
         "thiscall(ptr[0x2a0]:{0x260:ptr[0x10]:{0*4/4:nptr[16]:com=IDirectSound3DBuffer}}, u32{=0,1,2,3,0x10002,0xffff0001}, f32[-1000..1000], f32[-1000..1000]) -> u32")
