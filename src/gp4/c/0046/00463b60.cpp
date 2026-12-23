#include <gp4/gp4.h>
#include <gp4/d3d8.h>
#include <gp4/types/CGP4TrackShader.h>

#define DAT_009fa968 GP4_GLOBAL(uint32_t, 0x009fa968)
#define DAT_009fa96c GP4_GLOBAL(uint32_t, 0x009fa96c)
#define DAT_009fb348 GP4_GLOBAL(uint8_t*, 0x009fb348)
#define DAT_009fb3e4 GP4_GLOBAL(uint8_t*, 0x009fb3e4)
#define DAT_009fb3ec GP4_GLOBAL(uint8_t*, 0x009fb3ec)

#pragma pack(push, 1)
// Draw element (stride 0x40 from the start of the batch).
struct Element_00463b60 {
    uint8_t  Pad00[0x2c];
    uint32_t StartTriangle;   // +0x2c: read from the first element only
    uint32_t PrimCount;       // +0x30
    uint32_t MinVertex;       // +0x34
    uint32_t NumVertices;     // +0x38
    uint8_t  Pad3c[4];
};
// The D3DMATERIAL8 at 0x009fb4b0, written as raw dwords.
struct Material_00463b60 {
    uint32_t Diffuse[4];      // 0x009fb4b0
    uint32_t Ambient[4];      // 0x009fb4c0
    uint32_t Specular[4];     // 0x009fb4d0
    uint32_t Emissive[4];     // 0x009fb4e0
    uint32_t Power;           // 0x009fb4f0
};
#pragma pack(pop)

#define DAT_009fb4b0 GP4_GLOBAL(Material_00463b60, 0x009fb4b0)

static void QueueRenderState_00463b60(uint32_t state, uint32_t value) {
    gp4::thiscall_<0x0044d290, int>(DAT_009fb3e4, state, value);
}

static void QueueStageState_00463b60(uint32_t stage, uint32_t state, uint32_t value) {
    gp4::thiscall_<0x0044d310, int>(DAT_009fb3e4, stage, state, value);
}

static int32_t TextureHandle_00463b60(int32_t slot) {
    if (slot == -1) {
        return 0;
    }
    return *(int32_t*)(*(uint8_t**)(DAT_009fb348 + 0x24) + slot * 0x4c + 0x38);
}

// FUNCTION: GP4 0x00463b60
void __fastcall FUN_00463b60(CGP4TrackShader* self, void* /*edx*/, uint8_t* batch, int32_t count, uint32_t pass) {
    if ((pass & 0xff) >= self->unk_5c) {
        return;
    }
    DAT_009fb3ec = batch;
    QueueRenderState_00463b60(0x89, 1);

    uint8_t* cache = DAT_009fb3e4;
    CGP4Shader* previous = *(CGP4Shader**)(cache + 0x24a0);
    *(CGP4Shader**)(cache + 0x24a0) = self;
    const bool changed = previous != self;
    if (changed) {
        QueueRenderState_00463b60(0x89, 1);
        QueueRenderState_00463b60(0xe, 1);
        QueueRenderState_00463b60(0x17, 4);
        QueueRenderState_00463b60(0x8d, 1);
        QueueRenderState_00463b60(0x91, 1);
        QueueRenderState_00463b60(0x93, 0);
        QueueRenderState_00463b60(0x92, 0);
        QueueRenderState_00463b60(0x94, 1);
        if (DAT_009fa968 == 1) {
            QueueRenderState_00463b60(0x13, 2);
            QueueRenderState_00463b60(0x14, 5);
        } else {
            QueueRenderState_00463b60(0x13, 5);
            QueueRenderState_00463b60(0x14, 6);
        }
        QueueRenderState_00463b60(0xf, 0);
        QueueRenderState_00463b60(0x1b, 1);
        gp4::thiscall_<0x0044cb50, int>(DAT_009fb3e4);
        QueueRenderState_00463b60(0x8e, 0);
        DAT_009fb4b0.Diffuse[3] = 0x3f800000;
        DAT_009fb4b0.Diffuse[2] = 0x3f800000;
        DAT_009fb4b0.Diffuse[1] = 0x3f800000;
        DAT_009fb4b0.Diffuse[0] = 0x3f800000;
        DAT_009fb4b0.Ambient[3] = 0x3f800000;
        DAT_009fb4b0.Ambient[2] = 0x3f800000;
        DAT_009fb4b0.Ambient[1] = 0x3f800000;
        DAT_009fb4b0.Ambient[0] = 0x3f800000;
        DAT_009fb4b0.Emissive[3] = 0;
        DAT_009fb4b0.Emissive[2] = 0;
        DAT_009fb4b0.Emissive[1] = 0;
        DAT_009fb4b0.Emissive[0] = 0;
        QueueStageState_00463b60(0, 0xb, 0);
        QueueStageState_00463b60(0, 1, 4);
        QueueStageState_00463b60(0, 2, 2);
        QueueStageState_00463b60(0, 3, 0);
        QueueStageState_00463b60(0, 4, 2);
        QueueStageState_00463b60(0, 5, 2);
        QueueStageState_00463b60(0, 6, 1);
        QueueStageState_00463b60(0, 0xd, 1);
        QueueStageState_00463b60(0, 0xe, 1);
        QueueRenderState_00463b60(0x80, 0);
        QueueRenderState_00463b60(0x81, 0);
        QueueStageState_00463b60(0, 0x18, 0);
        QueueStageState_00463b60(1, 0x18, 0);
    }

    int32_t texture = TextureHandle_00463b60(GP4_FIELD(int32_t, self, 0x68));
    uint8_t* c = DAT_009fb3e4;
    if (*(int8_t*)(c + 0x1f9c) < 0 || *(int32_t*)(c + 0x1f7c) != texture) {
        *(int32_t*)(c + 0x1f7c) = texture;
        c[0x1f9c] = 1;
        c[0x1fa4] = 1;
    }

    if (GP4_FIELD(int32_t, self, 0x6c) != -1) {
        QueueStageState_00463b60(1, 0xb, 0);
        QueueStageState_00463b60(1, 2, 2);
        QueueStageState_00463b60(1, 1, DAT_009fa96c == 0 ? 7 : 5);
        QueueStageState_00463b60(1, 3, 1);
        QueueStageState_00463b60(1, 5, 2);
        QueueStageState_00463b60(1, 4, 3);
        QueueStageState_00463b60(1, 6, 1);
        QueueStageState_00463b60(1, 0xd, 1);
        QueueStageState_00463b60(1, 0xe, 1);
        int32_t detail = TextureHandle_00463b60(GP4_FIELD(int32_t, self, 0x6c));
        c = DAT_009fb3e4;
        if (*(int8_t*)(c + 0x1f9d) < 0 || *(int32_t*)(c + 0x1f80) != detail) {
            *(int32_t*)(c + 0x1f80) = detail;
            c[0x1f9d] = 1;
            c[0x1fa4] = 1;
        }
        QueueStageState_00463b60(2, 1, 1);
        QueueStageState_00463b60(2, 4, 1);
        QueueRenderState_00463b60(0x1d, 1);
        DAT_009fb4b0.Specular[3] = 0x3f19999a;
        DAT_009fb4b0.Specular[2] = 0x3f19999a;
        DAT_009fb4b0.Specular[1] = 0x3f19999a;
        DAT_009fb4b0.Specular[0] = 0x3f19999a;
        DAT_009fb4b0.Power = 0x41000000;
        QueueRenderState_00463b60(0x1d, 1);
        QueueRenderState_00463b60(0x1b, 1);
        QueueRenderState_00463b60(0x8d, 1);
        QueueRenderState_00463b60(0x91, 1);
        QueueRenderState_00463b60(0x94, 1);
    } else {
        QueueStageState_00463b60(1, 1, 1);
        QueueStageState_00463b60(1, 4, 1);
        c = DAT_009fb3e4;
        if (*(int8_t*)(c + 0x1f9d) < 0 || *(int32_t*)(c + 0x1f80) != 0) {
            *(int32_t*)(c + 0x1f80) = 0;
            c[0x1f9d] = 1;
            c[0x1fa4] = 1;
        }
        QueueRenderState_00463b60(0x1d, 0);
        QueueRenderState_00463b60(0x1b, 0);
        DAT_009fb4b0.Specular[3] = 0;
        DAT_009fb4b0.Specular[2] = 0;
        DAT_009fb4b0.Specular[1] = 0;
        DAT_009fb4b0.Specular[0] = 0;
        DAT_009fb4b0.Power = 0;
        QueueRenderState_00463b60(0x8d, 1);
        QueueRenderState_00463b60(0x91, 0);
        QueueRenderState_00463b60(0x94, 0);
    }

    c = DAT_009fb3e4;
    if (*(int8_t*)(c + 0x1fac) < 0 || *(Material_00463b60**)(c + 0x1fa8) != &DAT_009fb4b0) {
        *(Material_00463b60**)(c + 0x1fa8) = &DAT_009fb4b0;
        c[0x1fac] = 1;
    }

    if (count != 0) {
        const Element_00463b60* element = (const Element_00463b60*)DAT_009fb3ec;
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
GP4_IMPL(0x00463b60, FUN_00463b60, "thiscall(ptr[0x100]:{*bytes, 0x5c:u32[0..3], 0x68:i32{=-1,0,1,2}, 0x6c:i32{=-1,0,1,2}}, ptr[0x140]:{*bytes, 0x2c:u32[0..1000], 0x30*4/0x40:u32[0..1000], 0x34*4/0x40:u32{=0,3,100,200,0x80000000,0xffffffff}, 0x38*4/0x40:u32{=0,4,50,300,0x80000000}}, i32[0..4], i32{=0,1,2,0x100,0x101,0xff}) -> void; gfields={0x009fb348:ptr[0x30]:{0x24:ptr[0x200]:{*bytes, 0x38*3/0x4c:i32{=0,1,2}}}, 0x009fa968:u32{=0,1,2}, 0x009fa96c:u32{=0,1}, 0x009fb3e4:ptr[0x2500]:{8:ptr[16]:com=IDirect3DDevice8, 0x8c:i32{=0,1,2,3}, 0x34*256/4:u32{=0,1}, 0x44a:u8{=0,0x80}, 0x554:u32{=0,1,2,3}, 0x56c:u8{=0,1}, 0x56d:u8{=0,1}, 0x58a:u8{=0xff,0xff,3}, 0x674*256/8:u32{=0,1}, 0xe74:u8[0..6], 0xe78*256/4:u32{=0,1,2}, 0x1378*256/4:u32{=0xffffffff,0,1,2}, 0x1778*256/8:u32{=0,1}, 0x1f78:u8[0..6], 0x1f7c:i32{=0,1,2}, 0x1f80:i32{=0,1,2}, 0x1f84:i32{=0,1}, 0x1f9c:u8{0,1,0xff}, 0x1f9d:u8{0,1,0xff}, 0x1f9e:u8{0,1,0xff}, 0x1fa4:u8[0..1], 0x1fa8:u32{=0,0x009fb4b0}, 0x1fac:u8{0,1,0xff}, 0x24a0:u32{=0}}}")
