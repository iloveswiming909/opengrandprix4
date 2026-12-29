#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Unknown_005cc220 {
    IUnknown_* Object00;
    uint8_t Unknown04[0x108];
    int32_t Counter10c;
    uint8_t Unknown110[4];
    int32_t Index114;
};
#pragma pack(pop)

// Drops one use of the cached object (counter at +0x10c). Once the counter is no longer positive it
// unbinds texture stages 0 and 1 on the device, releases the COM object at +0 and, if that was the last
// reference, clears its slot in the byte table at 0x00b3d32c (indexed by +0x114) and the pointer.
// Returns 1 when the counter ran out, else 0.
// Callers can read edx after the call, so edx is passed along and returned with eax as the original leaves it.
// FUNCTION: GP4 0x005cc220
uint64_t __fastcall FUN_005cc220(Unknown_005cc220* self)  {
    typedef uint64_t(__stdcall* SetTexture_t)(IDirect3DDevice8*, uint32_t, void*);
    typedef uint64_t(__stdcall* Release_t)(IUnknown_*);
    const int32_t count = self->Counter10c - 1;
    self->Counter10c = count;
    if (count > 0) return (static_cast<uint64_t>(static_cast<uint32_t>(count)) << 32) | static_cast<uint32_t>(static_cast<uint32_t>(count) & 0xffffff00u);
    IDirect3DDevice8* device = GP4_D3D_DEVICE;
    (*reinterpret_cast<SetTexture_t**>(device))[0xf4 / 4](device, 0, nullptr);
    device = GP4_D3D_DEVICE;
    uint32_t edx = static_cast<uint32_t>((*reinterpret_cast<SetTexture_t**>(device))[0xf4 / 4](device, 1, nullptr) >> 32);
    if (self->Object00 != nullptr) {
        const uint64_t left = (*reinterpret_cast<Release_t**>(self->Object00))[2](self->Object00);
        edx = static_cast<uint32_t>(left >> 32);
        if (static_cast<uint32_t>(left) == 0) {
            edx = static_cast<uint32_t>(self->Index114);
            GP4_ARRAY(uint8_t, 0x00b3d32c)[self->Index114] = 0;
            self->Object00 = nullptr;
        }
    }
    return (static_cast<uint64_t>(edx) << 32) | static_cast<uint32_t>(1u);
}
GP4_IMPL(0x005cc220, FUN_005cc220,
         "thiscall(ptr[0x118]:{0:nptr[16]:com=IDirect3DTexture8, 0x10c:i32{=0,1,2,-1}, 0x114:u32[0..63]}) -> u8; globals=layout=d3ddev_00b2e808")
