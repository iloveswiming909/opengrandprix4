#include <gp4/gp4.h>

#pragma pack(push, 1)
struct TextureManager_0045e2d0 {
    uint8_t Unknown00[4];
    void* Engine04;
    uint32_t Count08;
    uint8_t Unknown0c[0x14];
    uint8_t Flag20;
    uint8_t Unknown21[3];
    uint8_t* Records24;
    uint8_t Unknown28[8];
    uint32_t Cached30;
    uint8_t Unknown34[8];
    uint32_t Capacity3c;
    uint8_t Unknown40[0x8ac];
    uint8_t Flag8ec;
    uint8_t Unknown8ed[3];
    uint32_t Default8f0;
    uint32_t Default8f4;
};

struct TextureOwner_0045e2d0 {
    uint8_t Unknown00[4];
    TextureManager_0045e2d0* Manager04;
};

struct Unknown_0045e2d0 {
    uint8_t Unknown00[4];
    TextureOwner_0045e2d0* Owner04;
    uint32_t Count08;
    uint8_t* Entries0c;
    uint32_t Blocks10;
    void* Block14;
    uint8_t Unknown18[0xec];
    uint8_t Flag104;
    uint8_t Unknown105[3];
    uint32_t AtlasStride108;
    uint32_t AtlasSize10c;
    uint8_t* AtlasBits110;
};
#pragma pack(pop)

static __declspec(noinline) void StoreArgSlot_0045e2d0(uint32_t* slot, uint32_t value) {
    *slot = value;
}

// Adds one texture reference to the atlas table. The texture index comes from the texture manager;
// the first path also asks the atlas allocator for a position and releases the texture when that fails.
// FUNCTION: GP4 0x0045e2d0
int __fastcall FUN_0045e2d0(Unknown_0045e2d0* self, void* /*edx*/, uint32_t arg0, uint32_t arg1,
                            uint32_t arg2, uint32_t arg3, uint32_t arg4) {
    TextureManager_0045e2d0* manager = self->Owner04->Manager04;
    if (self->Flag104 == 0 || (uint8_t)arg4 != 0) {
        const uint8_t oldFlag = manager->Flag8ec;
        manager->Flag8ec = 1;
        const int texture = gp4::thiscall_<0x00450710, int>(
            manager, 0, 4, -2, 0, 0, arg0, arg1);
        manager->Flag8ec = oldFlag;
        if (texture != -1) {
            uint8_t* textureRecord = manager->Records24 + texture * 0x4c;
            const uint32_t width = *reinterpret_cast<uint32_t*>(textureRecord + 0x18);
            const uint32_t height = *reinterpret_cast<uint32_t*>(textureRecord + 0x1c);
            const int placed = gp4::thiscall_<0x0045e1d0, int>(
                self, width, height, &arg4, &arg0);
            StoreArgSlot_0045e2d0(&arg1, height);
            if ((placed & 0xff) == 0) {
                gp4::thiscall_<0x00451220, int>(manager, texture);
                return -1;
            }
            const int slot = gp4::thiscall_<0x0045e130, int>(self);
            if (slot == -1) return -1;
            uint8_t* entry = self->Entries0c + slot * 0x1c;
            *reinterpret_cast<uint32_t*>(entry + 0x18) = (uint32_t)texture;
            *reinterpret_cast<uint32_t*>(entry + 0x10) = arg4;
            *reinterpret_cast<uint32_t*>(entry + 0x14) = arg0;
            uint32_t* refcount = reinterpret_cast<uint32_t*>(manager->Records24 + texture * 0x4c);
            *refcount = *refcount + 1;
            *reinterpret_cast<uint32_t*>(entry + 8) = arg2;
            *reinterpret_cast<uint32_t*>(entry + 0xc) = arg3;
            *reinterpret_cast<uint32_t*>(entry + 0) = width;
            *reinterpret_cast<uint32_t*>(entry + 4) = height;
            return slot;
        }
    } else {
        const uint8_t oldFlag = manager->Flag8ec;
        manager->Flag8ec = 1;
        const uint32_t flags = arg3 != 0 ? 0x40 : 0x80;
        const int texture = gp4::thiscall_<0x00450710, int>(
            manager, 0, flags, arg2, arg3, 0, arg0, arg1);
        manager->Flag8ec = oldFlag;
        if (texture != -1) {
            uint8_t* textureRecord = manager->Records24 + texture * 0x4c;
            const uint32_t width = *reinterpret_cast<uint32_t*>(textureRecord + 0x18);
            const uint32_t height = *reinterpret_cast<uint32_t*>(textureRecord + 0x1c);
            const int slot = gp4::thiscall_<0x0045e130, int>(self);
            if (slot == -1) return -1;
            uint8_t* entry = self->Entries0c + slot * 0x1c;
            *reinterpret_cast<uint32_t*>(entry + 0x18) = (uint32_t)texture;
            *reinterpret_cast<uint32_t*>(entry + 0x14) = 0xffffffff;
            *reinterpret_cast<uint32_t*>(entry + 0x10) = 0xffffffff;
            *reinterpret_cast<uint32_t*>(entry + 8) = arg2;
            *reinterpret_cast<uint32_t*>(entry + 0xc) = arg3;
            *reinterpret_cast<uint32_t*>(entry + 0) = width;
            *reinterpret_cast<uint32_t*>(entry + 4) = height;
            return slot;
        }
    }
    return -1;
}
GP4_IMPL(0x0045e2d0, FUN_0045e2d0, "thiscall(ptr[0x118]:{4:ptr[0x10]:{4:ptr[0x900]:{4:ptr[0x24c8]:{4:ptr[0x30]:{0x24:ptr[0x98]:{0x44:u32{=0}}}, 8:ptr[16]:com=IDirect3DDevice8}, 8:u32{=0,1}, 0x20:u8{=0,1}, 0x24:ptr[0x98]:bytes, 0x30:u32{=0xffffffff}, 0x3c:u32{=2}, 0x8ec:u8{=0,1}, 0x8f0:u32{=0xffffffff}, 0x8f4:u32{=0xffffffff}}}, 8:u32{=0,1,0xffffffff}, 0xc:ptr[0x100]:bytes, 0x10:u32{=1}, 0x14:u32{=0}, 0x104:u8{=0,1}, 0x108:u32{=1}, 0x10c:u32{=0,1}, 0x110:ptr[0x20]:u8{=0,1}}, u32{=0x20}, u32{=0x20}, i32{=0}, u32{=0,1}, u32{=0,1}) -> i32; comfail=off")
