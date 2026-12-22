#include <gp4/gp4.h>

typedef void(__stdcall* OutputDebugStringA_t)(const char* text);

#pragma pack(push, 1)
struct Object_0046e000 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual int32_t Release(Object_0046e000* arg) = 0;
};
struct Manager_0046e000 {
    uint8_t Unknown00[4];
    void* Handles04;
};
struct CSkyDome_0046e000 {
    uint8_t Unknown00[0x24];
    int32_t Count24;
    uint8_t Unknown28[8];
    Object_0046e000* Textures30[0x80];
};
#pragma pack(pop)

// ~CSkyDome body: releases the global handle at 0x00a49ad4, then releases every texture object (slot +8) and
// reports the ones that still have references.
// FUNCTION: GP4 0x0046e000
int32_t __fastcall CSkyDome_Destructor(CSkyDome_0046e000* self, void* /*edx*/) {
    if (GP4_GLOBAL(uint32_t, 0x00a49ad4) != 0) {
        gp4::thiscall_<0x0044f350, int>(GP4_GLOBAL(Manager_0046e000*, 0x00a4dc28)->Handles04,
                                        &GP4_GLOBAL(uint32_t, 0x00a49ad4));
    }
    for (int i = 0; i < self->Count24; i++) {
        Object_0046e000* tex = self->Textures30[i];
        if (tex != nullptr && tex->Release(tex) != 0) {
            GP4_IAT(OutputDebugStringA_t, 0x005f0290)("~CSkyDome() - didn't release sky texture\r\n");
        }
    }
    return self->Count24;
}
GP4_IMPL(0x0046e000, CSkyDome_Destructor, "thiscall(ptr[0x240]:{0x24:i32[0..4], 0x30*4/4:nptr[8]:{0:ptr[0x10]:{8:u32{=0x0046b3c0}}}}) -> i32; gfields={0x00a4dc28:ptr[0x10]:{4:ptr[0xba0]:{0xb80:u32{=0,1,2,3}, 0xb90:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}}}}, 0x00a49ad4:u32{=0,0x00a80100,0x00a80200}, 0x00a80000*0x500/1:u8, 0x00a80100:u32{=0x00a80300}, 0x00a80200:u32{=0x00a80300}, 0x00a80308:u32{=0x0046b3c0}}")
