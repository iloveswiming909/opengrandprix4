#include <gp4/gp4.h>

#pragma pack(push, 1)
struct FireBlockSlot {
    uint8_t InUse;
    uint8_t Unknown01[3];
    uint32_t Block;
};

struct CFireManager {
    uint32_t Vtable;
    void* Owner;
    uint32_t Unknown08;
    uint32_t Unknown0c;
    uint32_t Material10;
    uint8_t Unknown14[4];
    uint8_t Flags18;
    uint8_t Unknown19[3];
    FireBlockSlot Slots[22];
    uint8_t Countcc;
    uint8_t Flagcd;
};

struct MaterialDesc_004a46c0 {
    uint32_t Unknown00;
    uint32_t Zero04;
    uint32_t Zero08;
    uint32_t Zero0c;
    uint32_t Unknown10;
    float One14;
    float One18;
    float One1c;
    uint32_t Unknown20;
    float One24;
    float One28;
    float One2c;
    uint32_t Unknown30;
    uint32_t Zero34;
    uint32_t Zero38;
    uint32_t Zero3c;
    uint32_t Unknown40;
    float Fifteen44;
    uint32_t Zero48;
    uint32_t Zero4c;
    uint8_t Flag50;
    uint8_t Unknown51[3];
};
#pragma pack(pop)

typedef void (__stdcall *OutputDebugStringA_t)(const char* text);

// Constructor: stores the owner and scalar constructor fields, registers the default material description in the
// owner's material bin, loads the shared fire texture, clears the block table and initialises fire slot zero.
// FUNCTION: GP4 0x004a46c0
int32_t __fastcall CFireManager_Ctor(CFireManager* self, void* /*edx*/, void* owner, uint32_t arg1,
                                     uint32_t arg2, uint32_t arg3, uint32_t /*arg4*/) {
    MaterialDesc_004a46c0 material;
    material.One14 = 1.0f;
    self->Unknown08 = arg1;
    self->Flags18 = static_cast<uint8_t>(arg3);
    material.Zero48 = 0;
    self->Unknown0c = arg2;
    self->Vtable = 0x005f0ae4;
    self->Owner = owner;
    material.Zero4c = 0;
    material.Flag50 = 0;
    material.One18 = 1.0f;
    material.One1c = 1.0f;
    material.Zero04 = 0;
    material.Zero08 = 0;
    material.Zero0c = 0;
    material.One24 = 1.0f;
    material.One28 = 1.0f;
    material.One2c = 1.0f;
    material.Zero34 = 0;
    material.Zero38 = 0;
    material.Zero3c = 0;
    material.Fifteen44 = 15.0f;
    // As in the original, +0x00, +0x10, +0x20, +0x30, +0x40 and +0x51..0x53 are never set; the material bin
    // copies them as they are.

    void* materialBin = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(owner) + 4);
    self->Material10 = gp4::thiscall_<0x00450b20, uint32_t>(materialBin, &material, 0);

    GP4_GLOBAL(uint32_t, 0x00a58b38) = 0;
    const uint32_t path = static_cast<uint32_t>(gp4::stdcall_<0x0046b070, int32_t>(0x0064aaf4));
    const int32_t hr = gp4::cdecl_<0x00464bb0, int32_t>(
        GP4_GLOBAL(uint32_t, 0x00a6c0fc), path, 0xffffffffu, 0xffffffffu, 1u, 0u, 0x15u, 1u,
        4u, 4u, 0u, 0u, 0u, 0x00a58b38u);
    if (hr < 0) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)("hw_fire.cpp::CreateResources couldn't load fire_multiple.tga \n");
    }

    self->Countcc = 0;
    self->Flagcd = 0;
    for (int i = 0; i != 22; ++i) {
        self->Slots[i].InUse = 0;
        self->Slots[i].Block = 0;
    }
    gp4::thiscall_<0x004a5470, int32_t>(self, 0);
    return reinterpret_cast<int32_t>(self);
}
GP4_IMPL(0x004a46c0, CFireManager_Ctor, "thiscall(ptr[0x100]:bytes, ptr[8]:{4:ptr[0xba0]:{4:ptr[0xc]:{8:ptr[0x10]:com=IDirect3DDevice8}, 0x34:u32{=0xffffffff}, 0xb98:u32{=0xffffffff}, 0xb9c:u32{=0xffffffff}}}, i32{=0xa51fd8}, i32{=0xa512b4}, i32{=1}, i32) -> i32; gfields={0x00a6c0fc:ptr[4]:com=IDirect3DDevice8}")
