#include <gp4/gp4.h>
#include <gp4/d3d8.h>
#include <gp4/types/CGP4Shader.h>

#define DAT_009fb3e4 GP4_GLOBAL(uint8_t*, 0x009fb3e4)
#define DAT_009fb3ec GP4_GLOBAL(MeshPart_45ef60*, 0x009fb3ec)
#define DAT_009fb448 GP4_GLOBAL(uint8_t*, 0x009fb448)

#pragma pack(push, 1)
struct MeshPart_45ef60 {
    uint8_t pad_00[0x20];
    int textureSlot;
    uint8_t pad_24[8];
    int firstTriangle;
    int triangleCount;
    uint32_t firstVertex;
    uint32_t vertexCount;
    uint8_t pad_3c[4];
};
#pragma pack(pop)

static inline void SetState(int state, int value)
{
    gp4::thiscall_<0x0044d290, int>(DAT_009fb3e4, state, value);  // DeviceQueueRenderState
}

static inline bool SelectShader(uint8_t* device, CGP4Shader* shader)
{
    CGP4Shader* previous = GP4_FIELD(CGP4Shader*, device, 0x24a0);
    GP4_FIELD(CGP4Shader*, device, 0x24a0) = shader;
    return previous != shader;
}

// Draws a run of mesh parts with this shader's state.
// FUNCTION: GP4 0x0045ef60
void __fastcall FUN_0045ef60(CGP4Shader* self, void* /*edx*/, MeshPart_45ef60* parts, int count, uint32_t pass)
{
    if ((pass & 0xff) >= self->unk_5c)
        return;

    DAT_009fb3ec = parts;
    int* textureTable = GP4_FIELD(int*, DAT_009fb448, 0x204);

    if (SelectShader(DAT_009fb3e4, self)) {
        SetState(0x8d, 1);
        SetState(0x91, 1);
        SetState(0x93, 0);
        SetState(0x92, 0);
        SetState(0x94, 0);
        uint8_t* device = DAT_009fb3e4;
        if (GP4_FIELD(int8_t, device, 0x1f9c) < 0 || GP4_FIELD(int, device, 0x1f7c) != 0) {
            GP4_FIELD(int, device, 0x1f7c) = 0;
            GP4_FIELD(uint8_t, device, 0x1f9c) = 1;
            GP4_FIELD(uint8_t, device, 0x1fa4) = 1;
        }
        SetState(0x89, 1);
        SetState(0x1b, 0);
        SetState(0x13, 3);
        SetState(0x14, 4);
        SetState(0x2f, 0);
        gp4::thiscall_<0x0044cb50, int>(DAT_009fb3e4);
    }

    int slot = textureTable[parts->textureSlot];
    uint8_t* device = DAT_009fb3e4;
    uint8_t* texture;
    if (slot == -1)
        texture = 0;
    else
        texture = GP4_FIELD(uint8_t*, GP4_FIELD(uint8_t*, device, 4), 0x28) + slot * 0x54 + 4;

    if ((GP4_FIELD(uint8_t, device, 0x1fac) & 0x80) != 0 || GP4_FIELD(uint8_t*, device, 0x1fa8) != texture) {
        GP4_FIELD(uint8_t*, device, 0x1fa8) = texture;
        GP4_FIELD(uint8_t, device, 0x1fac) = 1;
    }

    if (count != 0) {
        int triangles = 0;
        uint32_t lowest = 0xffffffff;
        uint32_t highest = 0;
        int firstTriangle = DAT_009fb3ec->firstTriangle;
        do {
            triangles += DAT_009fb3ec->triangleCount;
            uint32_t first = DAT_009fb3ec->firstVertex;
            if (first < lowest)
                lowest = first;
            uint32_t end = first + DAT_009fb3ec->vertexCount;
            if (end > highest)
                highest = end;
            DAT_009fb3ec++;
        } while (--count);

        uint8_t* drawDevice = DAT_009fb3e4;
        gp4::thiscall_<0x0044d440, int>(drawDevice);  // D3DStateCache_Flush
        GP4_FIELD(IDirect3DDevice8*, drawDevice, 8)->DrawIndexedPrimitive(
            4, lowest, highest - lowest, firstTriangle * 3, triangles);
    }
}
GP4_IMPL(0x0045ef60, FUN_0045ef60, "thiscall(ptr[0x100]:{0x5c:u32[0..4]}, ptr[0x100]:{*bytes, 0x20:u32[0..3], 0x2c*3/64:u32[0..100], 0x30*3/64:u32[0..100], 0x34*3/64:u32[0..100], 0x38*3/64:u32[0..100]}, i32[0..3], i32{=0,1,2,3,4,0x101}) -> void; gfields={0x009fb3e4:ptr[0x2500]:{*bytes, 4:ptr[0x40]:{0x28:ptr[0x100]:bytes}, 8:ptr[16]:com=IDirect3DDevice8, 0x8c:i32{=0,1,2,3}, 0x34*256/4:u32{=0,1}, 0x44a:u8{=0,0x80}, 0x554:u32{=0,1,2,3}, 0x56c:u8{=0,1}, 0x56d:u8{=0,1}, 0x58a:u8{=0xff,0xff,3}, 0x674*256/8:u32{=0,1}, 0xe78*256/4:u32{=0,1}, 0x1778*256/8:u32{=0,1}, 0x1fa8:nptr[0x50]:bytes, 0x434*256/1:i8[-1..1], 0x1278*256/1:i8[-1..1], 0x1f7c:u32{=0,1}, 0x1f9c:u8{=0,1,0x80}, 0x1fa4:u8[0..1], 0x1fac:u8{=0,1,0x80}, 0xe74:u8[0..6], 0x1f78:u8[0..6], 0x177c*256/8:u8[0..7], 0x177d*256/8:u8[0..31], 0x24a0:u32{=0,0x20000000,0x20004000}}, 0x009fb448:ptr[0x208]:{0x204:ptr[0x10]:{0:i32{=0xffffffff,0,1},4:i32{=0xffffffff,0,1},8:i32{=0xffffffff,0,1},12:i32{=0xffffffff,0,1}}}}")
