#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>
#include <gp4/types/CGP4Shader.h>

#pragma pack(push, 1)
// A shader object derived from CGP4Shader with one flag byte of its own.
struct ShaderWithFlag {
    CGP4Shader base;
    uint8_t drawn;
};

// One 0x40-byte draw batch; the first one of a run also selects the material.
struct DrawBatch {
    int textureB;           // 0x00
    uint8_t pad_04[0x1c];
    int textureA;           // 0x20
    uint32_t material;      // 0x24
    uint8_t pad_28[4];
    uint32_t startTriangle; // 0x2c
    uint32_t primCount;     // 0x30
    uint32_t minIndex;      // 0x34
    uint32_t numVertices;   // 0x38
    uint8_t pad_3c[4];
};

struct MaterialEntry {
    uint8_t pad_00[8];
    uint8_t** layers;       // 0x08
    int layer;              // 0x0c
    uint8_t pad_10[0x24];
};
#pragma pack(pop)

#define DAT_009fb3e4 GP4_GLOBAL(uint8_t*, 0x009fb3e4)
#define DAT_009fb448 GP4_GLOBAL(uint8_t*, 0x009fb448)
#define DAT_009fb348 GP4_GLOBAL(uint8_t*, 0x009fb348)
#define DAT_009fb3ec GP4_GLOBAL(DrawBatch*, 0x009fb3ec)

static __forceinline void SetState(int state, int value) {
    gp4::thiscall_<0x0044d290, int>(DAT_009fb3e4, state, value);
}

static __forceinline void SetStage(int stage, int type, int value) {
    gp4::thiscall_<0x0044d310, void>(DAT_009fb3e4, stage, type, value);
}

static __forceinline MaterialEntry* FindMaterial(const DrawBatch* batch) {
    uint8_t* scene = DAT_009fb448;
    if (batch->material < *reinterpret_cast<uint32_t*>(scene + 0x1b0))
        return *reinterpret_cast<MaterialEntry**>(scene + 0x1b4) + batch->material;
    return 0;
}

// FUNCTION: GP4 0x00468930
void __fastcall FUN_00468930(ShaderWithFlag* self, void* /*edx*/, DrawBatch* batch, int batchCount,
                             uint32_t pass) {
    if ((pass & 0xff) >= self->base.unk_5c)
        return;

    MaterialEntry* material = FindMaterial(batch);
    const float level = *reinterpret_cast<float*>(*material->layers + material->layer * 0x14 + 0x10);
    if (level <= GP4_GLOBAL(float, 0x005f04e4)) {
        self->drawn = 0;
        return;
    }

    DAT_009fb3ec = batch;
    uint8_t* scene = DAT_009fb448;
    const int* texturesA = *reinterpret_cast<int**>(scene + 0x204);
    const int* texturesB = *reinterpret_cast<int**>(scene + 0x20c);

    uint8_t* device = DAT_009fb3e4;
    void* const previous = *reinterpret_cast<void**>(device + 0x24a0);
    *reinterpret_cast<void**>(device + 0x24a0) = self;
    if (previous != self) {
        SetState(0x8d, 1);
        SetState(0x91, 1);
        SetState(0x93, 0);
        SetState(0x92, 0);
        SetState(0x94, 0);
        device = DAT_009fb3e4;
        if (*reinterpret_cast<int8_t*>(device + 0x1f9d) < 0 || *reinterpret_cast<int*>(device + 0x1f80) != 0) {
            *reinterpret_cast<int*>(device + 0x1f80) = 0;
            device[0x1f9d] = 1;
            device[0x1fa4] = 1;
        }
        SetStage(0, 0xb, 0);
        SetStage(0, 2, 2);
        SetStage(0, 1, 4);
        SetStage(0, 3, 0);
        SetStage(0, 5, 2);
        SetStage(0, 4, 4);
        SetStage(0, 6, 0);
        SetState(0x18, 1);
        SetState(0x19, 7);
        SetState(0x13, 5);
        SetState(0x14, 6);
        SetState(0xf, 1);
        SetState(0x1b, 1);
        SetState(0x18, 1);
        SetState(0x2f, 0);
    }

    SetState(0x89, DAT_009fb448[0x23c] == 0);

    const int textureA = texturesA[batch->textureA];
    const int textureB = texturesB[batch->textureB];

    uint8_t* infoA;
    if (textureA == -1)
        infoA = 0;
    else
        infoA = *reinterpret_cast<uint8_t**>(DAT_009fb348 + 0x28) + 4 + textureA * 0x54;
    device = DAT_009fb3e4;
    if ((device[0x1fac] & 0x80) != 0 || *reinterpret_cast<uint8_t**>(device + 0x1fa8) != infoA) {
        *reinterpret_cast<uint8_t**>(device + 0x1fa8) = infoA;
        device[0x1fac] = 1;
    }

    int handleB;
    if (textureB == -1)
        handleB = 0;
    else
        handleB = *reinterpret_cast<int*>(*reinterpret_cast<uint8_t**>(DAT_009fb348 + 0x24) + 0x38 + textureB * 0x4c);
    device = DAT_009fb3e4;
    if ((device[0x1f9c] & 0x80) != 0 || *reinterpret_cast<int*>(device + 0x1f7c) != handleB) {
        *reinterpret_cast<int*>(device + 0x1f7c) = handleB;
        device[0x1f9c] = 1;
        device[0x1fa4] = 1;
    }

    int addressMode;
    if ((textureB != -1 &&
         (*reinterpret_cast<uint8_t**>(DAT_009fb348 + 0x24))[textureB * 0x4c + 0x22] != 0) ||
        (textureA != -1 &&
         (*reinterpret_cast<uint8_t**>(DAT_009fb348 + 0x28))[textureA * 0x54 + 0x48] != 0)) {
        SetStage(0, 0xd, 3);
        addressMode = 3;
    } else {
        SetStage(0, 0xd, 1);
        addressMode = 1;
    }
    SetStage(0, 0xe, addressMode);

    if (textureA != -1 && (*reinterpret_cast<uint8_t**>(DAT_009fb348 + 0x28))[textureA * 0x54 + 0x50] != 0)
        SetState(0x16, 1);
    else
        gp4::thiscall_<0x0044cb50, int>(DAT_009fb3e4);

    material = FindMaterial(batch);
    int specular = 0;
    if ((*reinterpret_cast<uint32_t*>(*material->layers + material->layer * 0x14) >> 5) & 1) {
        const uint8_t* info;
        if (textureA == -1)
            info = 0;
        else
            info = *reinterpret_cast<uint8_t**>(DAT_009fb348 + 0x28) + 4 + textureA * 0x54;
        if (*reinterpret_cast<const float*>(info + 0x40) > GP4_GLOBAL(float, 0x005f0420))
            specular = 1;
    }
    SetState(0x1d, specular);

    if (level < GP4_GLOBAL(float, 0x005f0428)) {
        gp4::Regs conv = {};
        conv.st_in = 1;
        gp4::x87::set_in_st(conv, 0,
                            gp4::x87::ext_f32(level) * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0448)));
        gp4::call_regs(0x005daabc, conv);
        const uint32_t alpha = conv.eax;
        SetState(0x3c, (((((alpha << 8) | alpha) << 8) | alpha) << 8) | alpha);
        SetStage(1, 5, 1);
        SetStage(1, 4, 4);
        SetStage(1, 6, 3);
        SetStage(2, 1, 1);
        SetStage(2, 4, 1);
    } else {
        SetStage(1, 1, 1);
        SetStage(1, 4, 1);
    }

    self->drawn = 1;
    if (batchCount == 0)
        return;

    const uint32_t startTriangle = DAT_009fb3ec->startTriangle;
    uint32_t primitives = 0;
    uint32_t minIndex = 0xffffffff;
    uint32_t endIndex = 0;
    DrawBatch* current = DAT_009fb3ec;
    int remaining = batchCount;
    do {
        primitives += current->primCount;
        if (current->minIndex < minIndex)
            minIndex = current->minIndex;
        if (current->minIndex + current->numVertices > endIndex)
            endIndex = current->minIndex + current->numVertices;
        ++current;
        DAT_009fb3ec = current;
    } while (--remaining != 0);

    device = DAT_009fb3e4;
    gp4::thiscall_<0x0044d440, void>(device);
    (*reinterpret_cast<IDirect3DDevice8**>(device + 8))
        ->DrawIndexedPrimitive(4,minIndex, endIndex - minIndex,
                               startTriangle * 3, primitives);
}
GP4_IMPL(0x00468930, FUN_00468930,
         "thiscall(ptr[0x70]:{*bytes, 0x5c:u32{=0,1,2,0x100}}, "
         "ptr[0x100]:{*bytes, 0*4/0x40:u32{=0,1,2}, 0x20*4/0x40:u32{=0,1,2}, 0x24*4/0x40:u32{=0,1,2,3}}, "
         "i32[0..4], u32{=0,1,2,0x101}) -> void; seed=1; "
         "gfields={0x009fb3e4:ptr[0x2500]:{*bytes, 8:ptr[16]:com=IDirect3DDevice8, 0x34*256/4:u32{=0,1}, "
         "0x674*256/8:u32{=0,1}, 0xe78*256/4:u32{=0,1}, 0x1378*256/4:u32{=0xffffffff,0,1,2}, 0x1778*256/8:u32{=0,1}, "
         "0x434*256/1:i8[-1..1], 0x1278*256/1:i8[-1..1], 0x177c*256/8:u8[0..7], 0x177d*256/8:u8[0..31], "
         "0x1f78:u8[0..6], 0x1f7c:u32{=0,0x1000}, 0x1f80:u32{=0,0,1}, 0x1f9c:u8{=0,1,0x80}, 0x1f9d:u8{=0,1,0x80}, "
         "0x1fa4:u8[0..1], 0x1fa8:nptr[0x50]:bytes, 0x1fac:u8{=0,1,0x80}, 0xe74:u8[0..6]}, "
         "0x009fb448:ptr[0x240]:{0x1b0:u32{=4}, "
         "0x1b4:ptr[0xd0]:{8*4/0x34:ptr[8]:{0:ptr[0x60]:{*bytes, 0*4/0x14:u32{=0,0,0,0,1,1,1,0x20}, 0x10*4/0x14:f32{=0.0,0.25,0.5,1.0,2.0}}}, 0xc*4/0x34:u32{=0,1,2,3}}, "
         "0x204:ptr[0x10]:i32{=0,1,2,0,1,2,0,1,2,0,1,2,0,1,2,-1}, 0x20c:ptr[0x10]:i32{=-1,0,1,2}, 0x23c:u8{=0,1}}, "
         "0x009fb348:ptr[0x30]:{0x24:ptr[0x100]:{*bytes, 0x22*3/0x4c:u8{=0,0,1}}, "
         "0x28:ptr[0x110]:{*bytes, 0x44*3/0x54:f32{=-1.0,0.0,0.5,1.0,100.0}, 0x48*3/0x54:u8{=0,0,1}, 0x50*3/0x54:u8{=0,1}}}}")
