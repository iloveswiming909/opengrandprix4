#include <gp4/gp4.h>
#include <gp4/d3d8.h>
#include <gp4/types/Class_005f04b8.h>
#include <gp4/types/CGP4Shader.h>

#pragma pack(push, 1)
struct Section_0045d9d0 {
    uint8_t Unknown00[0x2c];
    uint32_t Unknown2c;
    uint32_t Unknown30;
    uint32_t Unknown34;
    uint32_t Unknown38;
    uint8_t Unknown3c[4];
};
struct Unknown_0045d9d0_Mat {
    uint8_t Unknown00[0x40];
    float Unknown40;
    uint8_t Unknown44;
    uint8_t Unknown45[0x4c - 0x45];
    uint8_t Unknown4c;
    uint8_t Unknown4d[0x54 - 0x4d];
};
struct Unknown_0045d9d0_Tex {
    uint8_t Unknown00[0x20];
    uint8_t Unknown20;
    uint8_t Unknown21;
    uint8_t Unknown22;
    uint8_t Unknown23[0x38 - 0x23];
    IDirect3DBaseTexture8* Unknown38;
    uint8_t Unknown3c[0x4c - 0x3c];
};
struct Unknown_0045d9d0_Lib {
    uint8_t Unknown00[0x24];
    Unknown_0045d9d0_Tex* Unknown24;
    uint8_t* Unknown28;
};
struct Unknown_0045d9d0_Flags {
    uint32_t Unknown00;
    uint8_t Unknown04[0x10];
};
struct Unknown_0045d9d0_Rec {
    uint8_t Unknown00[8];
    Unknown_0045d9d0_Flags** Unknown08;
    uint32_t Unknown0c;
    uint8_t Unknown10[0x34 - 0x10];
};
struct Unknown_0045d9d0_Root {
    uint8_t Unknown00[0x1b0];
    uint32_t Unknown1b0;
    Unknown_0045d9d0_Rec* Unknown1b4;
    uint8_t Unknown1b8[0x204 - 0x1b8];
    int32_t* Unknown204;
    uint8_t Unknown208[4];
    int32_t* Unknown20c;
};
struct Unknown_0045d9d0_Self {
    CGP4Shader base;
    uint8_t Unknown60;
    uint8_t Unknown61[3];
    uint32_t Unknown64;
};
#pragma pack(pop)

#define DAT_009fb448 GP4_GLOBAL(Unknown_0045d9d0_Root*, 0x009fb448)
#define DAT_009fb348 GP4_GLOBAL(Unknown_0045d9d0_Lib*, 0x009fb348)
#define DAT_009fb3e4 GP4_GLOBAL(Class_005f04b8*, 0x009fb3e4)
#define DAT_009fb3ec GP4_GLOBAL(Section_0045d9d0*, 0x009fb3ec)
#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)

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

static Unknown_0045d9d0_Mat* MaterialAt(int32_t mat) {
    return mat == -1 ? 0 : reinterpret_cast<Unknown_0045d9d0_Mat*>(DAT_009fb348->Unknown28 + 4 + mat * 0x54);
}

// Queues render, texture-stage, material and texture state for one section list of the reflection
// shader, then flushes the state cache and issues one indexed triangle-list draw covering all
// `count` sections.
// FUNCTION: GP4 0x0045d9d0
void __fastcall FUN_0045d9d0(Unknown_0045d9d0_Self* self, void* /*edx*/, int32_t* job, int32_t count, uint32_t index) {
    if ((index & 0xff) >= self->base.unk_5c)
        return;
    DAT_009fb3ec = reinterpret_cast<Section_0045d9d0*>(job);
    int32_t* matTable = DAT_009fb448->Unknown204;
    int32_t* texTable = DAT_009fb448->Unknown20c;
    if (Rebind(self)) {
        QueueRS(0x8d, 1);
        QueueRS(0x91, 1);
        QueueRS(0x93, 0);
        QueueRS(0x92, 0);
        QueueRS(0x94, 0);
        SetTexture(1, 0);
        QueueRS(0x89, 1);
        SetTSS(0, 0xb, 0);
        SetTSS(0, 2, 2);
        SetTSS(0, 1, 4);
        SetTSS(0, 3, 0);
        QueueRS(0x19, 7);
        SetTSS(0, 5, 2);
        SetTSS(0, 6, 3);
        SetTSS(0, 4, 4);
        QueueRS(0x3c, -1);
        QueueRS(0x2f, 0);
        QueueRS(0x1d, 0);
        SetTSS(1, 1, 1);
        SetTSS(1, 4, 1);
        SetTSS(0, 0x18, 0);
        SetTSS(1, 0x18, 0);
    }
    SetMaterial(reinterpret_cast<const D3DMATERIAL8*>(MaterialAt(matTable[job[8]])));
    int32_t tex = texTable[job[0]];
    SetTexture(0, tex == -1 ? 0 : DAT_009fb348->Unknown24[tex].Unknown38);

    int32_t alphaArg;
    bool opaque = false;
    if (self->Unknown60 == 0) {
        const int32_t t = texTable[job[0]];
        if (t == -1 || DAT_009fb348->Unknown24[t].Unknown20 == 0) {
            opaque = true;
        } else {
            QueueRS(0x18, 1);
            QueueRS(0xf, 1);
            QueueRS(0x1b, 1);
            QueueRS(0x13, 5);
            QueueRS(0x14, 6);
            alphaArg = 2;
        }
    } else {
        const uint32_t colour = self->Unknown64;
        if (colour == 0xff000000) {
            opaque = true;
        } else {
            QueueRS(0x3c, colour);
            QueueRS(0x18, 1);
            QueueRS(0xf, 1);
            QueueRS(0x1b, 1);
            QueueRS(0x13, 5);
            QueueRS(0x14, 6);
            alphaArg = 3;
        }
    }
    if (opaque) {
        QueueRS(0x18, 0x80);
        const int32_t t = texTable[job[0]];
        const uint8_t alphaTest = t == -1 ? 0 : DAT_009fb348->Unknown24[t].Unknown21;
        QueueRS(0xf, alphaTest);
        QueueRS(0x1b, 0);
        QueueRS(0x13, 3);
        QueueRS(0x14, 4);
        alphaArg = 1;
    }
    SetTSS(0, 4, alphaArg);

    const int32_t t2 = texTable[job[0]];
    Unknown_0045d9d0_Lib* lib = DAT_009fb348;
    if ((t2 != -1 && lib->Unknown24[t2].Unknown22 != 0) ||
        (job[8] != -1 && reinterpret_cast<Unknown_0045d9d0_Mat*>(lib->Unknown28 + 4)[job[8]].Unknown44 != 0)) {
        SetTSS(0, 0xd, 3);
        SetTSS(0, 0xe, 3);
    } else {
        SetTSS(0, 0xd, 1);
        SetTSS(0, 0xe, 1);
    }
    if (job[8] != -1 && reinterpret_cast<Unknown_0045d9d0_Mat*>(DAT_009fb348->Unknown28 + 4)[job[8]].Unknown4c != 0) {
        QueueRS(0x16, 1);
    } else {
        gp4::thiscall_<0x0044cbe0, int32_t>(DAT_009fb3e4);
    }

    Unknown_0045d9d0_Root* root = DAT_009fb448;
    const uint32_t section = static_cast<uint32_t>(job[9]);
    Unknown_0045d9d0_Rec* rec = section < root->Unknown1b0 ? &root->Unknown1b4[section] : 0;
    const uint32_t sub = rec->Unknown0c;
    if (((*rec->Unknown08)[sub].Unknown00 >> 5) & 1) {
        QueueRS(0x1d, MaterialAt(matTable[job[8]])->Unknown40 > DAT_005f0420 ? 1 : 0);
    } else {
        QueueRS(0x1d, 0);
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
GP4_IMPL(0x0045d9d0, FUN_0045d9d0, "thiscall(ptr[0x100]:{0x5c:u32{=0,1,2,64,255,256}, 0x60:u8{=0,1}, 0x64:u32{=0xff000000,0x80ffffff,0x12345678}}, ptr[0x100]:{*bytes, 0:i32[0..2], 4:i32{=0xffffffff,0,1,2}, 0x20:i32{=0xffffffff,0,1,2}, 0x24:u32{=0,1}, 0x2c*4/0x40:u32[0..4], 0x30*4/0x40:u32[0..8], 0x34*4/0x40:u32[0..16], 0x38*4/0x40:u32[0..8]}, i32{=0,1,2,3}, i32[0..511]) -> void; gfields={0x009fb448:ptr[0x220]:{0x1b0:u32{=2,3}, 0x1b4:ptr[0x68]:{8:ptr[8]:{0:ptr[0x40]:{0*3/0x14:u32{=0,1,0xffffffdf,2,3,4,0x20,0x21}}}, 0xc:u32{=0,1,2}, 0x3c:ptr[8]:{0:ptr[0x40]:{0*3/0x14:u32{=0,1,0xffffffdf,2,3,4,0x20,0x21}}}, 0x40:u32{=0,1,2}}, 0x204:ptr[0x44]+4:{0*9/4:i32{=0,1,0,1,0,1}}, 0x20c:ptr[0x40]:{0*8/4:i32{=0xffffffff,0,1}}}, 0x009fb348:ptr[0x160]:{0x24:ptr[0x100]:{0x20*3/0x4c:u8{=0,1}, 0x21*3/0x4c:u8{=0,1,0xff}, 0x22*3/0x4c:u8{=0,0,1}, 0x38*3/0x4c:nptr[16]:com=IDirect3DTexture8}, 0x28:ptr[0x120]:{*bytes, 0x44:f32{=0.0,0.5,1.0,2.0,-1.0}, 0x48:u8{=0,0,1}, 0x50:u8{=0,1}, 0x98:f32{=0.0,0.5,1.0,2.0,-1.0}, 0x9c:u8{=0,0,1}, 0xa4:u8{=0,1}, 0xec:f32{=0.0,0.5,1.0,2.0,-1.0}, 0xf0:u8{=0,0,1}, 0xf8:u8{=0,1}}}, 0x009fb3e4:ptr[0x2500]:{8:ptr[16]:com=IDirect3DDevice8, 0x34*8/4:i32{=0,1,2}, 0x8c:i32{=0,1,2,3}, 0x434*8/1:u8, 0x44a:u8{=0,0x80}, 0x554:u32{=0,1,2,3}, 0x56c:u8{=0,1}, 0x56d:u8{=0,1}, 0x574*8/1:u8{0xff,0xff,0,1,2}, 0x58a:u8{=0xff,0xff,3}, 0x674*8/8:i32{=0,1,2}, 0x678*8/8:u8[0..7], 0xe74:u8[0..64], 0xe78*0x60/4:u32{=0,1,2}, 0x1278*0x60/1:u8{=0,0x80}, 0x1378*0x60/4:i32{=0xffffffff,0,1,2}, 0x1778*4/8:i32{=0,1,2}, 0x177c*4/8:u8{=0,1}, 0x177d*4/8:u8[0..31], 0x1f78:u8{=0,1,2,3}, 0x1f7c*8/4:nptr[16]:com=IDirect3DTexture8, 0x1f80:i32{=0,1}, 0x1f84:i32{=0,1}, 0x1f9c*8/1:u8{=0,1}, 0x1f9c:u8{=0,1,0x80},0x1f9d:u8{=0,1,0x80}, 0x1f9e:u8{=0,1,0x80}, 0x1fa4:u8{=0,1}, 0x1fa8:nptr[0x44]:bytes, 0x1fac:u8{=0,1,0x80}, 0x24a0:u32{=0}}}; seed=4")
