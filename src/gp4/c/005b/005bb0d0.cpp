#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005bb0d0 {
    uint8_t Unknown00[0x20];
};
#pragma pack(pop)

// Pure forwarder: `jmp 0x005cce90` (thiscall, no stack arguments). 0x005cce90 is the Direct3D resource
// release of the object (unbinds texture stages 0 and 1 and stream 0 and releases the buffer at +0 when
// the flag at +0x1c is set); this entry just tail-calls it with the same ecx.
// Callers can read edx after the call, so edx is passed along and returned with eax as the original leaves it.
// FUNCTION: GP4 0x005bb0d0
uint64_t __fastcall FUN_005bb0d0(Unknown_005bb0d0* self, uint32_t edx)  {
    return reinterpret_cast<uint64_t(__fastcall*)(void*, uint32_t)>(0x005cce90)(self, edx);
}
GP4_IMPL(0x005bb0d0, FUN_005bb0d0, "thiscall(ptr[0x40]:{0:nptr[0x20]:com=IDirect3DVertexBuffer8, 0x1c:u8{=0,1,1}}) -> void; globals=layout=d3ddev_00b2e808")
