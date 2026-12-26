#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);
typedef void(__stdcall* OutputDebugStringA_t)(const char* msg);

#pragma pack(push, 1)
struct TextureNode_004549a0 {
    int32_t TextureIndex00;
    TextureNode_004549a0* Next04;
};

struct MeshTextureListOwner_004549a0 {
    uint8_t Unknown000[0x1ac];
    void* TextureBinOwner1ac;
    uint8_t Unknown1b0[0x60];
    TextureNode_004549a0* TextureList210;
    uint8_t Unknown214[8];
    void* Parser21c;
};
#pragma pack(pop)

// HeapAlloc(GetProcessHeap(), 0, 8): the GetProcessHeap IAT call the original makes at each
// iteration (HeapAlloc goes through the slot value the original caches in ebp).
static __declspec(noinline) void* AllocTextureNode(HeapAlloc_t heapAlloc) {
    return heapAlloc(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, 8);
}

// Reads a binary-token texture count block and prepends one node per texture index to the list at +0x210.
// The test input leaves the cursor on a zero byte, so every extracted texture name is empty and matches
// the empty name in the scripted texture-bin entry.
// FUNCTION: GP4 0x004549a0
void __fastcall FUN_004549a0(MeshTextureListOwner_004549a0* self, void* /*edx*/) {
    void* parser = self->Parser21c;
    if (gp4::thiscall_<0x0045a330, uint32_t>(parser) != 0x11) {
        return;
    }
    gp4::thiscall_<0x0045a1d0, void>(parser);
    uint32_t count = gp4::thiscall_<0x0045a230, uint32_t>(parser);
    gp4::thiscall_<0x0045a2c0, void>(parser);
    if (count != 0) {
        const OutputDebugStringA_t outputDebugStringA = GP4_IAT(OutputDebugStringA_t, 0x5f0290);
        const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x5f02a8);
        uint32_t remaining = count;
        do {
            gp4::thiscall_<0x0045a490, void>(parser);
            gp4::thiscall_<0x0045a2c0, void>(parser);
            void* textureBin = *reinterpret_cast<void**>(static_cast<char*>(self->TextureBinOwner1ac) + 4);
            const int32_t textureIndex = gp4::thiscall_<0x00450710, int32_t>(
                textureBin, static_cast<char*>(parser) + 0x12, 2, 0x7fffffff, 0x7fffffff, 0, 0, 0);
            if (textureIndex == -1) {
                outputDebugStringA(GP4_ARRAY(const char, 0x0063ee84));
                outputDebugStringA(static_cast<char*>(parser) + 0x12);
                outputDebugStringA(GP4_ARRAY(const char, 0x0063e31c));
            }
            TextureNode_004549a0* node = static_cast<TextureNode_004549a0*>(AllocTextureNode(heapAlloc));
            if (node != nullptr) {
                node->TextureIndex00 = textureIndex;
                node->Next04 = self->TextureList210;
                self->TextureList210 = node;
            }
            --remaining;
        } while (remaining != 0);
    }
    gp4::thiscall_<0x0045a330, uint32_t>(parser);
    gp4::thiscall_<0x0045a2c0, void>(parser);
}
GP4_IMPL(0x004549a0, FUN_004549a0, "thiscall(ptr[0x230]:{0x1ac:ptr[8]:{4:ptr[0x900]:{8:u32{=1},0x24:ptr[0x4c]:{0*1/4:u32{=1},4:ptr[8]:{1:u8{=0}}},0x30:u32{=0xffffffff}}},0x210:u32,0x21c:ptr[0x100]:{8:ptr[0x40]:{0*1/4:u32{=0x11,0},4:u32[0..2]},0x10:u8{=1},0x11:u8{=1}}}) -> void; allocfail=1")
