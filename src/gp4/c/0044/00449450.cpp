#include <gp4/gp4.h>
#include <gp4/d3d8.h>
#include <gp4/types/Class_005f04b8.h>

#pragma pack(push, 1)
struct Section_00449450 {
    uint8_t Unknown00[0x2c];
    uint32_t Unknown2c;
    uint32_t Unknown30;
    uint32_t Unknown34;
    uint32_t Unknown38;
    uint8_t Unknown3c[4];
};
struct Unknown_00449450_Mat {
    uint8_t Unknown00[0x54];
};
struct Unknown_00449450_Tex {
    uint8_t Unknown00[0x20];
    uint8_t Unknown20;
    uint8_t Unknown21;
    uint8_t Unknown22[0x38 - 0x22];
    IDirect3DBaseTexture8* Unknown38;
    uint8_t Unknown3c[0x4c - 0x3c];
};
struct Unknown_00449450_Lib {
    uint8_t Unknown00[0x24];
    Unknown_00449450_Tex* Unknown24;
    uint8_t* Unknown28;
};
struct Unknown_00449450_Root {
    uint8_t Unknown00[0x204];
    int32_t* Unknown204;
    uint8_t Unknown208[4];
    int32_t* Unknown20c;
};
struct Unknown_00449450_Self {
    uint8_t Unknown00[0x5c];
    uint32_t Unknown5c;
};
#pragma pack(pop)

#define DAT_009fb448 GP4_GLOBAL(Unknown_00449450_Root*, 0x009fb448)
#define DAT_009fb348 GP4_GLOBAL(Unknown_00449450_Lib*, 0x009fb348)
#define DAT_009fb3e4 GP4_GLOBAL(Class_005f04b8*, 0x009fb3e4)
#define DAT_009fb3ec GP4_GLOBAL(Section_00449450*, 0x009fb3ec)

static void QueueRS(int32_t state, int32_t value) {
    gp4::thiscall_<0x0044d290, int32_t>(DAT_009fb3e4, state, value);
}

static void SetTSS(int32_t stage, int32_t type, int32_t value) {
    gp4::thiscall_<0x0044d310, int32_t>(DAT_009fb3e4, stage, type, value);
}

static void SetTexture(int stage, IDirect3DBaseTexture8* tex) {
    Class_005f04b8* dev = DAT_009fb3e4;
    if (dev->textureFlags_1f9c[stage] < 0 || dev->stageTexture_1f7c[stage] != tex) {
        dev->stageTexture_1f7c[stage] = tex;
        dev->textureFlags_1f9c[stage] = 1;
        dev->texturesDirty_1fa4 = 1;
    }
}

static void SetMaterial(const D3DMATERIAL8* mat) {
    Class_005f04b8* dev = DAT_009fb3e4;
    if (dev->materialDirty_1fac < 0 || dev->material_1fa8 != mat) {
        dev->material_1fa8 = mat;
        dev->materialDirty_1fac = 1;
    }
}

static bool Rebind(void* self) {
    Class_005f04b8* dev = DAT_009fb3e4;
    const bool changed = reinterpret_cast<void*>(dev->field_24a0) != self;
    dev->field_24a0 = reinterpret_cast<uint32_t>(self);
    return changed;
}

// Queues the render, material and texture state for the object's section list, then flushes the
// state cache and issues one indexed triangle-list draw covering all `count` sections.
// FUNCTION: GP4 0x00449450
void __fastcall FUN_00449450(Unknown_00449450_Self* self, void* /*edx*/, int32_t* job, int32_t count, uint32_t index) {
    if ((index & 0xff) >= self->Unknown5c)
        return;
    DAT_009fb3ec = reinterpret_cast<Section_00449450*>(job);
    int32_t* matTable = DAT_009fb448->Unknown204;
    int32_t* texTable = DAT_009fb448->Unknown20c;
    if (Rebind(self)) {
        QueueRS(0x8d, 1);
        QueueRS(0x91, 1);
        QueueRS(0x93, 0);
        QueueRS(0x92, 0);
        QueueRS(0x94, 0);
        SetTexture(1, 0);
        SetTSS(0, 0xb, 0);
        SetTSS(0, 2, 2);
        SetTSS(0, 1, 4);
        SetTSS(0, 3, 0);
        SetTSS(0, 5, 2);
        SetTSS(0, 4, 2);
        SetTSS(1, 1, 1);
        SetTSS(1, 4, 1);
        QueueRS(0x18, 1);
        QueueRS(0x19, 7);
        QueueRS(0x13, 5);
        QueueRS(0x14, 6);
        QueueRS(0x2f, 0x10);
        SetTSS(0, 0xd, 3);
        SetTSS(0, 0xe, 3);
        QueueRS(0x1d, 0);
        SetTSS(1, 1, 1);
        SetTSS(1, 4, 1);
    }
    int32_t mat = matTable[job[8]];
    int32_t tex = texTable[job[0]];
    SetMaterial(mat == -1 ? 0 : reinterpret_cast<const D3DMATERIAL8*>(DAT_009fb348->Unknown28 + 4 + mat * 0x54));
    SetTexture(0, tex == -1 ? 0 : DAT_009fb348->Unknown24[tex].Unknown38);
    if (tex != -1 && DAT_009fb348->Unknown24[tex].Unknown20 != 0) {
        QueueRS(0xf, 1);
        QueueRS(0x1b, 1);
        QueueRS(0x18, 1);
    } else {
        QueueRS(0xf, tex == -1 ? (uint8_t)0 : DAT_009fb348->Unknown24[tex].Unknown21);
        QueueRS(0x1b, 0);
        QueueRS(0x18, 0x80);
    }
    if (count != 0) {
        uint32_t total = 0;
        uint32_t lowest = 0xffffffff;
        uint32_t highest = 0;
        const uint32_t first = DAT_009fb3ec->Unknown2c;
        do {
            total += DAT_009fb3ec->Unknown30;
            const uint32_t base = DAT_009fb3ec->Unknown34;
            if (base < lowest)
                lowest = base;
            if (base + DAT_009fb3ec->Unknown38 > highest)
                highest = base + DAT_009fb3ec->Unknown38;
            DAT_009fb3ec++;
        } while (--count);
        Class_005f04b8* dev = DAT_009fb3e4;
        gp4::thiscall_<0x0044d440, int32_t>(dev);
        dev->device_008->DrawIndexedPrimitive(4, lowest, highest - lowest, first * 3, total);
    }
}
GP4_IMPL(0x00449450, FUN_00449450, "thiscall(ptr[0x100]:{0x5c:u32{=0,1,2,64,255,256}}, ptr[0x100]:{*bytes, 0:i32[0..2], 0x20:i32[0..2], 0x2c*4/0x40:u32[0..4], 0x30*4/0x40:u32[0..8], 0x34*4/0x40:u32[0..16], 0x38*4/0x40:u32[0..8]}, i32{=0,1,2,3}, i32[0..511]) -> void; gfields={0x009fb448:ptr[0x220]:{0x204:ptr[0x40]:{0*8/4:i32{=0xffffffff,0,1}}, 0x20c:ptr[0x40]:{0*8/4:i32{=0xffffffff,0,1}}}, 0x009fb348:ptr[0x160]:{0x24:ptr[0x100]:{0x20*3/0x4c:u8{=0,1}, 0x21*3/0x4c:u8{=0,1}, 0x38*3/0x4c:nptr[16]:com=IDirect3DTexture8}, 0x28:ptr[0x120]:bytes}, 0x009fb3e4:ptr[0x2500]:{8:ptr[16]:com=IDirect3DDevice8, 0x34*8/4:i32{=0,1,2}, 0x434*8/1:u8, 0x574*8/1:u8{0xff,0xff,0,1,2}, 0x674*8/8:i32{=0,1,2}, 0x678*8/8:u8[0..7], 0xe74:u8[0..64], 0xe78*0x40/4:u32{=0,1,2}, 0x1278*0x40/1:u8{=0,0x80}, 0x1378*0x40/4:i32{=0xffffffff,0,1,2}, 0x1778*4/8:i32{=0,1,2}, 0x177c*4/8:u8{=0,1}, 0x177d*4/8:u8[0..31], 0x1f78:u8{=0,1,2,3}, 0x1f7c*8/4:nptr[16]:com=IDirect3DTexture8, 0x1f80:i32{=0,1}, 0x1f9c*8/1:u8{=0,1}, 0x1f9d:u8{=0,1,0x80}, 0x1fa4:u8{=0,1}, 0x1fa8:nptr[0x44]:bytes, 0x1fac:u8{=0,1,0x80}, 0x24a0:u32{=0}}}")
