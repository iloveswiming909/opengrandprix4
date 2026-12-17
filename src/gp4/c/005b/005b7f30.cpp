#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005b7f30 {
    uint8_t Unknown00[4];
    uint8_t* Head04;
    uint8_t* Cur08;
    uint8_t Flags0c[1];
};
#pragma pack(pop)

// Removes the node whose key (+0x114) equals `key` from the list headed at +4, clears its flag
// byte at +0xc+key and destroys it, if the node's release (0x5cc220) succeeds.
// FUNCTION: GP4 0x005b7f30
void __fastcall FUN_005b7f30(Unknown_005b7f30* self, void* /*edx*/, int32_t key) {
    self->Cur08 = self->Head04;
    while (self->Cur08 != nullptr) {
        uint8_t* node = self->Cur08;
        if (key == *(int32_t*)(node + 0x114)) {
            if ((uint8_t)gp4::thiscall_<0x005cc220, int>(node) != 0) {
                self->Flags0c[key] = 0;
                uint8_t* n = self->Cur08;
                uint8_t* prev = *(uint8_t**)(n + 8);
                if (prev == nullptr) {
                    self->Head04 = *(uint8_t**)(n + 4);
                } else {
                    *(uint8_t**)(prev + 4) = *(uint8_t**)(n + 4);
                }
                n = self->Cur08;
                uint8_t* next = *(uint8_t**)(n + 4);
                if (next != nullptr) {
                    *(uint8_t**)(next + 8) = *(uint8_t**)(n + 8);
                }
                uint8_t* dead = self->Cur08;
                if (dead != nullptr) {
                    gp4::thiscall_<0x005cbe90, int>(dead);
                    gp4::cdecl_<0x00446a60, int>(dead);
                }
            }
            self->Cur08 = nullptr;
        } else {
            self->Cur08 = *(uint8_t**)(node + 4);
        }
    }
}
GP4_IMPL(0x005b7f30, FUN_005b7f30, "thiscall(ptr[0x100]:{4:nptr[0x118]:{0:nptr[16]:com=IDirect3DTexture8, 8:nptr[0x118]:{4:u32{=0}, 8:u32{=0}}, 0x10c:i32{=0,1,2,-1}, 0x114:u32[0..3], 4:nptr[0x118]:{0:nptr[16]:com=IDirect3DTexture8, 8:nptr[0x118]:{4:u32{=0}}, 0x10c:i32{=0,1,2,-1}, 0x114:u32[0..3], 4:u32{=0}}}}, i32[0..3]) -> void; globals=layout=d3ddev_00b2e808")
