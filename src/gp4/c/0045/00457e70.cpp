#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00457e70 {
    uint8_t Unknown00[0x1b0];
    uint32_t Count1b0;
    uint8_t Unknown1b4[0x10];
    int32_t* Links1c4;  // 3-dword entries per object, first dword -1 when the object has no parent
    uint8_t Unknown1c8[0x30];
    uint8_t Flag1f8;
    uint8_t Unknown1f9[3];
    int32_t Object1fc;
    uint8_t Unknown200[0x94];
    uint8_t Dirty294;
};
#pragma pack(pop)

// Refreshes the transforms of the mesh objects (0x00457be0) while the dirty byte at +0x294 is 1: the single
// object at +0x1fc when the flag at +0x1f8 is set, all root objects (link dword -1) for index -1, else the
// given object. The dirty byte is cleared after the first two forms.
// FUNCTION: GP4 0x00457e70
void __fastcall MeshUpdateTransforms(Unknown_00457e70* self, void* /*edx*/, int32_t index, int32_t flag)
{
    if (self->Dirty294 != 1) {
        return;
    }
    if (self->Flag1f8 != 0) {
        gp4::thiscall_<0x00457be0, int32_t>(self, self->Object1fc, flag);
        self->Dirty294 = 0;
        return;
    }
    if (index == -1) {
        uint32_t i = 0;
        uint32_t offset = 0;
        if (self->Count1b0 != 0) {
            do {
                if (*reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(self->Links1c4) + offset) == -1) {
                    gp4::thiscall_<0x00457be0, int32_t>(self, static_cast<int32_t>(i), flag);
                }
                i++;
                offset += 0xc;
            } while (i < self->Count1b0);
        }
        self->Dirty294 = 0;
        return;
    }
    gp4::thiscall_<0x00457be0, int32_t>(self, index, flag);
}
GP4_IMPL(0x00457e70, MeshUpdateTransforms, "thiscall(ptr[0x2a0]:{0x1b0:u32[0..4], 0x1b4:u32{=0}, 0x1c4:ptr[0x40]:{0*4/12:i32{=-1,-1,0,3}}, 0x1f8:u8{=0,0,1}, 0x1fc:i32[0..4], 0x294:u8{=0,1,1}}, i32{=-1,-1,0,1,2,5}, i32{=0,1}) -> void")
