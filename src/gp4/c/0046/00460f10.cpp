#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>
#include <gp4/types/CGP4Shader.h>

#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)
#define DAT_005f0448 GP4_GLOBAL(float, 0x005f0448)
#define DAT_005f04e4 GP4_GLOBAL(float, 0x005f04e4)
#define DAT_009fa97c GP4_GLOBAL(uint32_t, 0x009fa97c)
#define DAT_009fb348 GP4_GLOBAL(uint8_t*, 0x009fb348)
#define DAT_009fb3e4 GP4_GLOBAL(uint8_t*, 0x009fb3e4)
#define DAT_009fb3ec GP4_GLOBAL(uint8_t*, 0x009fb3ec)
#define DAT_009fb448 GP4_GLOBAL(uint8_t*, 0x009fb448)

#pragma pack(push, 1)
// Draw element (stride 0x40 from the start of the batch).
struct Element_00460f10 {
    uint8_t  Pad00[0x2c];
    uint32_t StartTriangle;   // +0x2c: read from the first element only
    uint32_t PrimCount;       // +0x30
    uint32_t MinVertex;       // +0x34
    uint32_t NumVertices;     // +0x38
    uint8_t  Pad3c[4];
};
// Batch header (the second argument); the elements overlay it with stride 0x40.
struct Batch_00460f10 {
    int32_t  TextureSlot;     // +0x00
    uint8_t  Pad04[0x1c];
    int32_t  MaterialSlot;    // +0x20
    uint32_t NodeIndex;       // +0x24
};
struct Node_00460f10 {
    uint8_t  Pad00[8];
    uint8_t* Data;            // +0x08
    int32_t  Frame;           // +0x0c
    uint8_t  Pad10[0x24];
};
// Texture-matrix key of one animation frame (stride 0x24, after a 4-byte header).
struct Key_00460f10 {
    int32_t  TextureSlot;     // +0x00
    uint32_t M11;
    uint32_t M12;
    uint32_t M21;
    uint32_t M22;
    uint32_t M31;
    uint32_t M32;
    uint8_t  Pad1c[8];
};
#pragma pack(pop)

static void QueueRenderState_00460f10(uint32_t state, uint32_t value) {
    gp4::thiscall_<0x0044d290, int>(DAT_009fb3e4, state, value);
}

static void QueueStageState_00460f10(uint32_t stage, uint32_t state, uint32_t value) {
    gp4::thiscall_<0x0044d310, int>(DAT_009fb3e4, stage, state, value);
}

static Node_00460f10* FindNode_00460f10(uint32_t index) {
    uint8_t* scene = DAT_009fb448;
    if (index < *(uint32_t*)(scene + 0x1b0)) {
        return *(Node_00460f10**)(scene + 0x1b4) + index;
    }
    return 0;
}

// FUNCTION: GP4 0x00460f10
void __fastcall FUN_00460f10(CGP4Shader* self, void* /*edx*/, Batch_00460f10* batch, int32_t count, uint32_t pass) {
    if ((pass & 0xff) >= self->unk_5c) {
        return;
    }
    uint8_t* scene = DAT_009fb448;
    int32_t* textureMap = *(int32_t**)(scene + 0x20c);
    int32_t* materialMap = *(int32_t**)(scene + 0x204);
    DAT_009fb3ec = (uint8_t*)batch;
    Node_00460f10* node = FindNode_00460f10(batch->NodeIndex);
    const float fade = *(const float*)(*(uint8_t**)node->Data + node->Frame * 0x14 + 0x10);
    if (fade <= DAT_005f04e4) {
        return;
    }

    uint8_t* cache = DAT_009fb3e4;
    CGP4Shader* previous = *(CGP4Shader**)(cache + 0x24a0);
    *(CGP4Shader**)(cache + 0x24a0) = self;
    const bool changed = previous != self;
    if (changed) {
        QueueRenderState_00460f10(0x8d, 1);
        QueueRenderState_00460f10(0x91, 1);
        QueueRenderState_00460f10(0x93, 0);
        QueueRenderState_00460f10(0x92, 0);
        QueueRenderState_00460f10(0x94, 0);
        QueueStageState_00460f10(0, 0xb, 0);
        QueueStageState_00460f10(1, 0xb, 0);
        QueueStageState_00460f10(0, 2, 2);
        QueueStageState_00460f10(0, 1, 4);
        QueueStageState_00460f10(0, 3, 0);
        QueueStageState_00460f10(0, 0xd, 1);
        QueueStageState_00460f10(0, 0xe, 1);
        QueueStageState_00460f10(0, 5, 2);
        QueueStageState_00460f10(0, 4, 4);
        QueueStageState_00460f10(0, 6, 0);
        QueueStageState_00460f10(1, 5, 3);
        QueueStageState_00460f10(1, 4, 4);
        QueueStageState_00460f10(1, 6, 1);
        QueueStageState_00460f10(1, 3, 1);
        QueueStageState_00460f10(1, 1, 3);
        QueueStageState_00460f10(1, 2, 0);
        QueueRenderState_00460f10(0x2f, 1);
        QueueRenderState_00460f10(0x1d, 0);
        gp4::thiscall_<0x0044cb50, int>(DAT_009fb3e4);
        QueueStageState_00460f10(2, 1, 1);
        QueueStageState_00460f10(2, 4, 1);
        QueueStageState_00460f10(1, 0x18, 0);
        uint8_t* c = DAT_009fb3e4;
        if (*(int8_t*)(c + 0x1f9d) < 0 || *(int32_t*)(c + 0x1f80) != 0) {
            *(int32_t*)(c + 0x1f80) = 0;
            c[0x1f9d] = 1;
            c[0x1fa4] = 1;
        }
        c = DAT_009fb3e4;
        if (*(int8_t*)(c + 0x1f9e) < 0 || *(int32_t*)(c + 0x1f84) != 0) {
            *(int32_t*)(c + 0x1f84) = 0;
            c[0x1f9e] = 1;
            c[0x1fa4] = 1;
        }
    }

    node = FindNode_00460f10(batch->NodeIndex);
    const Key_00460f10* key = (const Key_00460f10*)(*(uint8_t**)(node->Data + 0x14) + 4) + node->Frame;
    if (key->TextureSlot != -1 && batch->TextureSlot == key->TextureSlot) {
        uint32_t m[16];
        m[0] = key->M11;
        m[1] = key->M12;
        m[4] = key->M21;
        m[5] = key->M22;
        m[8] = key->M31;
        m[9] = key->M32;
        m[14] = 0;
        m[13] = 0;
        m[12] = 0;
        m[11] = 0;
        m[7] = 0;
        m[6] = 0;
        m[3] = 0;
        m[2] = 0;
        m[15] = 0x3f800000;
        m[10] = 0x3f800000;
        IDirect3DDevice8* device = *(IDirect3DDevice8**)(DAT_009fb3e4 + 8);
        device->SetTransform(0x10, (const D3DMATRIX*)m);
        QueueStageState_00460f10(0, 0x18, 2);
    } else {
        QueueStageState_00460f10(0, 0x18, 0);
    }

    int32_t slot = batch->TextureSlot;
    if (slot == -1) {
        slot = -1;
    } else {
        slot = textureMap[slot];
    }

    gp4::Regs f = {};
    f.st_in = 1;
    gp4::x87::set_in_st(f, 0, gp4::x87::ext_f32(fade) * gp4::x87::ext_f32(DAT_005f0448));
    gp4::call_regs(0x005daabc, f);              // __ftol
    const uint32_t alpha = f.eax;
    QueueRenderState_00460f10(0x3c, (((alpha << 8 | alpha) << 8 | alpha) << 8) | alpha);

    if (!(fade < DAT_005f0428)        && !(slot != -1 && (*(uint8_t**)(DAT_009fb348 + 0x24))[slot * 0x4c + 0x20] != 0 && DAT_009fa97c != 0)) {
        QueueStageState_00460f10(1, 1, 1);
        QueueStageState_00460f10(1, 4, 1);
        QueueRenderState_00460f10(0x1b, 0);
        QueueRenderState_00460f10(0xf, 0);
    } else {
        QueueStageState_00460f10(1, 1, 3);
        QueueStageState_00460f10(1, 4, 4);
        QueueRenderState_00460f10(0x13, 5);
        QueueRenderState_00460f10(0x14, 6);
        QueueRenderState_00460f10(0x1b, 1);
        QueueRenderState_00460f10(0xf, 1);
    }

    const int32_t materialIndex = materialMap[batch->MaterialSlot];
    uint8_t* material = 0;
    if (materialIndex != -1) {
        material = *(uint8_t**)(DAT_009fb348 + 0x28) + materialIndex * 0x54 + 4;
    }
    uint8_t* c = DAT_009fb3e4;
    if (*(int8_t*)(c + 0x1fac) < 0 || *(uint8_t**)(c + 0x1fa8) != material) {
        *(uint8_t**)(c + 0x1fa8) = material;
        c[0x1fac] = 1;
        c = DAT_009fb3e4;
    }
    int32_t texture = 0;
    if (slot != -1) {
        texture = *(int32_t*)(*(uint8_t**)(DAT_009fb348 + 0x24) + slot * 0x4c + 0x38);
    }
    if (*(int8_t*)(c + 0x1f9c) < 0 || *(int32_t*)(c + 0x1f7c) != texture) {
        *(int32_t*)(c + 0x1f7c) = texture;
        c[0x1f9c] = 1;
        c[0x1fa4] = 1;
    }

    if (count != 0) {
        const Element_00460f10* element = (const Element_00460f10*)DAT_009fb3ec;
        uint32_t primitives = 0;
        uint32_t first = 0xffffffff;
        uint32_t last = 0;
        const uint32_t startTriangle = element->StartTriangle;
        int32_t remaining = count;
        do {
            primitives += element->PrimCount;
            uint32_t vertex = element->MinVertex;
            if (vertex < first) {
                first = vertex;
            }
            vertex += element->NumVertices;
            if (vertex > last) {
                last = vertex;
            }
            ++element;
            DAT_009fb3ec = (uint8_t*)element;
        } while (--remaining != 0);

        uint8_t* state = DAT_009fb3e4;
        gp4::thiscall_<0x0044d440, int>(state);
        IDirect3DDevice8* device = *(IDirect3DDevice8**)(state + 8);
        device->DrawIndexedPrimitive(4, first, last - first, startTriangle * 3, primitives);
    }
}
GP4_IMPL(0x00460f10, FUN_00460f10, "thiscall(ptr[0x100]:{*bytes, 0x5c:u32[0..3]}, ptr[0x140]:{*bytes, 0:i32[-1..2], 0x20:i32[0..3], 0x24:i32[0..3], 0x2c:u32[0..1000], 0x30*4/0x40:u32[0..1000], 0x34*4/0x40:u32{=0,3,100,200,0x80000000,0xffffffff}, 0x38*4/0x40:u32{=0,4,50,300,0x80000000}}, i32[0..4], i32{=0,1,2,0x100,0x101,0xff}) -> void; gfields={0x009fb448:ptr[0x220]:{0x1b0:u32{=4}, 0x1b4:ptr[0xd0]:{8*4/0x34:ptr[0x18]:{0:ptr[0x60]:{0x10*4/0x14:f32{=-1.0,0.0,0.001,0.25,0.5,0.75,0.99,1.0,2.0}}, 0x14:ptr[0x100]:{*bytes, 4*4/0x24:i32{=-1,0,1,2}}}, 0xc*4/0x34:i32[0..3]}, 0x204:ptr[0x10]:{0*4/4:i32{=-1,0,1,2}}, 0x20c:ptr[0x10]:{0*4/4:i32{=-1,0,1,2}}}, 0x009fb348:ptr[0x30]:{0x24:ptr[0x200]:{*bytes, 0x20*3/0x4c:u8{=0,1}, 0x38*3/0x4c:i32{=0,1,2}}, 0x28:ptr[0x200]:bytes}, 0x009fa97c:u32{=0,1}, 0x009fb3e4:ptr[0x2500]:{8:ptr[16]:com=IDirect3DDevice8, 0x8c:i32{=0,1,2,3}, 0x34*256/4:u32{=0,1}, 0x44a:u8{=0,0x80}, 0x554:u32{=0,1,2,3}, 0x56c:u8{=0,1}, 0x56d:u8{=0,1}, 0x58a:u8{=0xff,0xff,3}, 0x674*256/8:u32{=0,1}, 0xe74:u8[0..6], 0xe78*256/4:u32{=0,1,2}, 0x1378*256/4:u32{=0xffffffff,0,1,2}, 0x1778*256/8:u32{=0,1}, 0x1f78:u8[0..6], 0x1f7c:i32{=0,1,2}, 0x1f80:i32{=0,1}, 0x1f84:i32{=0,1}, 0x1f9c:u8{0,1,0xff}, 0x1f9d:u8{0,1,0xff}, 0x1f9e:u8{0,1,0xff}, 0x1fa4:u8[0..1], 0x1fa8:u32{=0}, 0x1fac:u8{0,1,0xff}, 0x24a0:u32{=0}}}")
