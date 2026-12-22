#include <gp4/gp4.h>

#pragma pack(push, 1)
struct RendererObject_edc30 {
    uint8_t Padding00[0x20];
    void* StateLink20;
    uint8_t Padding24[0x89cc];
    void* DynamicVB89f0;
    uint32_t RowCount89f4;
    void* VertexData89f8;
};

struct DynamicVBAlloc_edc30 {
    uint32_t StateLink00;
    uint32_t VertexBuffer04;
    uint32_t ByteCount08;
    uint32_t Format0c;
    uint8_t Flag10;
    uint8_t Padding11[3];
    uint32_t Count14;
    uint32_t VertexSize18;
    uint32_t Field1c;
    uint32_t Field20;
    uint32_t Field24;
};
#pragma pack(pop)

typedef void* (__stdcall* GetProcessHeap_t)();
typedef void* (__stdcall* HeapAlloc_t)(void*, uint32_t, uint32_t);

// FUNCTION: GP4 0x004edc30
int __fastcall D3D_InitDynamicVertexTable(RendererObject_edc30* self, void* /*edx*/) {
    GP4_GLOBAL(uint32_t, 0x00a97bf0u) = 0;
    GP4_GLOBAL(uint32_t, 0x00a97bf4u) = 0;
    GP4_GLOBAL(uint32_t, 0x00a97bd0u) = 0xffffffffU;
    GP4_GLOBAL(uint32_t, 0x00a97bdcu) = 0;
    GP4_GLOBAL(uint16_t, 0x00a97bf8u) = 0;
    GP4_GLOBAL(uint32_t, 0x00a97bd4u) = 0xffffffffU;
    GP4_GLOBAL(uint32_t, 0x00a97be0u) = 0;
    GP4_GLOBAL(uint8_t, 0x00a97bfau) = 0;
    GP4_GLOBAL(uint16_t, 0x00a97bd8u) = 0xffffU;
    GP4_GLOBAL(uint16_t, 0x00a97be4u) = 0;
    GP4_GLOBAL(uint8_t, 0x00a97bdau) = 0xffU;
    GP4_GLOBAL(uint8_t, 0x00a97be6u) = 0;
    GP4_GLOBAL(uint32_t, 0x00a97becu) = 0;

    uint8_t* const config = reinterpret_cast<uint8_t*>(GP4_GLOBAL(uint32_t, 0x00a539bcu));
    const bool alternate = config[0x183] != 0;
    const uint32_t sign = alternate ? 0x00000000U : 0x80000000U;

    GP4_GLOBAL(uint32_t, 0x00a96bd0u) = 0x3e4ccccdU | sign;
    GP4_GLOBAL(uint32_t, 0x00a96bd4u) = 0x3fb9999aU;
    GP4_GLOBAL(uint32_t, 0x00a96bd8u) = 0x3dcccccdU;
    GP4_GLOBAL(uint32_t, 0x00a96be0u) = 0x3fb33333U;
    GP4_GLOBAL(uint32_t, 0x00a96bdcu) = 0x3e8a3d71U | sign;
    GP4_GLOBAL(uint32_t, 0x00a96be4u) = 0x3dcccccdU;
    GP4_GLOBAL(uint32_t, 0x00a96be8u) = 0x3e800000U | sign;
    GP4_GLOBAL(uint32_t, 0x00a96becu) = 0x3faccccdU;
    GP4_GLOBAL(uint32_t, 0x00a96bf0u) = 0x3dcccccdU;
    GP4_GLOBAL(uint32_t, 0x00a96bf4u) = 0x3e19999aU | sign;
    GP4_GLOBAL(uint32_t, 0x00a96bf8u) = 0x3faccccdU;
    GP4_GLOBAL(uint32_t, 0x00a96bfcu) = 0x3dcccccdU;
    GP4_GLOBAL(uint32_t, 0x00a96c00u) = 0x3e051eb8U | sign;
    GP4_GLOBAL(uint32_t, 0x00a96c04u) = 0x3fb33333U;
    GP4_GLOBAL(uint32_t, 0x00a96c08u) = 0x3dcccccdU;
    if (alternate) {
        self->RowCount89f4 = 6;
        self->VertexData89f8 = GP4_ARRAY(uint8_t, 0x006644d0u);
    } else {
        self->RowCount89f4 = 0xb;
        self->VertexData89f8 = GP4_ARRAY(uint8_t, 0x00664600u);
    }

    void* const heap = GP4_IAT(GetProcessHeap_t, 0x5f02a4)();
    DynamicVBAlloc_edc30* block = reinterpret_cast<DynamicVBAlloc_edc30*>(
        GP4_IAT(HeapAlloc_t, 0x5f02a8)(heap, 0, 0x28));
    if (block != 0) {
        block->Format0c = 0x112;
        block->Count14 = 0x672;
        block->VertexSize18 = 0x20;
        block->Flag10 = 1;
        block->VertexBuffer04 = 0;
        block->Field1c = 0;
        block->ByteCount08 = 0xce40;
        block->Field24 = 0;
        block->Field20 = 0;
        block->StateLink00 = reinterpret_cast<uint32_t>(self->StateLink20);
        gp4::thiscall_<0x004ee2b0, int>(self->StateLink20, 0xce40, 0x208, 0x112, 0,
                                      &block->VertexBuffer04, GP4_ARRAY(const char, 0x00664978u));
    } else {
        block = 0;
    }
    self->DynamicVB89f0 = block;

    GP4_GLOBAL(uint32_t, 0x00a96c0cu) = 0xbdcccccdU;
    GP4_GLOBAL(uint32_t, 0x00a96c10u) = 0x3fa00000U;
    GP4_GLOBAL(uint32_t, 0x00a96c14u) = 0x3e800000U;
    GP4_GLOBAL(uint32_t, 0x00a96c18u) = 0xbe2e147bU;
    GP4_GLOBAL(uint32_t, 0x00a96c1cu) = 0x3f99999aU;
    GP4_GLOBAL(uint32_t, 0x00a96c20u) = 0x3e800000U;
    GP4_GLOBAL(uint32_t, 0x00a96c24u) = 0xbe19999aU;
    GP4_GLOBAL(uint32_t, 0x00a96c28u) = 0x3f933333U;
    GP4_GLOBAL(uint32_t, 0x00a96c2cu) = 0x3e800000U;
    GP4_GLOBAL(uint32_t, 0x00a96c30u) = 0xbd4ccccdU;
    GP4_GLOBAL(uint32_t, 0x00a96c34u) = 0x3f933333U;
    GP4_GLOBAL(uint32_t, 0x00a96c38u) = 0x3e800000U;
    GP4_GLOBAL(uint32_t, 0x00a96c3cu) = 0xbcf5c28fU;
    GP4_GLOBAL(uint32_t, 0x00a96c40u) = 0x3f99999aU;
    GP4_GLOBAL(uint32_t, 0x00a96c44u) = 0x3e800000U;

    GP4_GLOBAL(uint32_t, 0x00a96b40u) = 0x3c9e16d7U;
    GP4_GLOBAL(uint32_t, 0x00a96b44u) = 0xbf28c016U;
    GP4_GLOBAL(uint32_t, 0x00a96b48u) = 0x3d6c3c9fU;
    GP4_GLOBAL(uint32_t, 0x00a96b4cu) = 0x3d733333U;
    GP4_GLOBAL(uint32_t, 0x00a96b50u) = 0xbf23a15eU;
    GP4_GLOBAL(uint32_t, 0x00a96b54u) = 0x3b24b125U;
    GP4_GLOBAL(uint32_t, 0x00a96b58u) = 0xbd3a908aU;
    GP4_GLOBAL(uint32_t, 0x00a96b5cu) = 0xbf23a15eU;
    GP4_GLOBAL(uint32_t, 0x00a96b60u) = 0x3d15ef20U;
    GP4_GLOBAL(uint32_t, 0x00a96b64u) = 0xbd3a908aU;
    GP4_GLOBAL(uint32_t, 0x00a96b68u) = 0xbf1e82a5U;
    GP4_GLOBAL(uint32_t, 0x00a96b6cu) = 0xbd0157efU;
    GP4_GLOBAL(uint32_t, 0x00a96b70u) = 0x3c9e16d7U;
    GP4_GLOBAL(uint32_t, 0x00a96b74u) = 0xbf1e82a5U;
    GP4_GLOBAL(uint32_t, 0x00a96b78u) = 0xbd57a56eU;
    GP4_GLOBAL(uint32_t, 0x00a96b7cu) = 0x3c9e16d7U;
    GP4_GLOBAL(uint32_t, 0x00a96b80u) = 0xbf4f267cU;
    GP4_GLOBAL(uint32_t, 0x00a96b84u) = 0xbc4f398fU;
    GP4_GLOBAL(uint32_t, 0x00a96b88u) = 0x3d733333U;
    GP4_GLOBAL(uint32_t, 0x00a96b8cu) = 0xbf4259b0U;
    GP4_GLOBAL(uint32_t, 0x00a96b90u) = 0xbd05b9e9U;
    GP4_GLOBAL(uint32_t, 0x00a96b94u) = 0xbd3a908aU;
    GP4_GLOBAL(uint32_t, 0x00a96b98u) = 0xbf4259b0U;
    GP4_GLOBAL(uint32_t, 0x00a96b9cu) = 0xbd05b9e9U;
    GP4_GLOBAL(uint32_t, 0x00a96ba0u) = 0xbd3a908aU;
    GP4_GLOBAL(uint32_t, 0x00a96ba4u) = 0xbf32fd87U;
    GP4_GLOBAL(uint32_t, 0x00a96ba8u) = 0xbd57a56eU;
    GP4_GLOBAL(uint32_t, 0x00a96bacu) = 0x3c9e16d7U;
    GP4_GLOBAL(uint32_t, 0x00a96bb0u) = 0xbf32fd87U;
    GP4_GLOBAL(uint32_t, 0x00a96bb4u) = 0xbd57a56eU;

    float* row = &GP4_GLOBAL(float, 0x00a96bd0u);
    for (int i = 0; i < 10; ++i) {
        uint8_t* const config2 = reinterpret_cast<uint8_t*>(GP4_GLOBAL(uint32_t, 0x00a539bcu));
        uint8_t* const matrixOwner = reinterpret_cast<uint8_t*>(*reinterpret_cast<uint32_t*>(config2 + 0x188));
        uint8_t* const matrix = reinterpret_cast<uint8_t*>(*reinterpret_cast<uint32_t*>(matrixOwner + 0x38)) +
                                (self->RowCount89f4 << 6);
        gp4::stdcall_<0x0055bdef, int>(row, row, matrix);
        row += 3;
    }
    return 0;
}
GP4_IMPL(0x004edc30, D3D_InitDynamicVertexTable, "thiscall(ptr[0x8a00]:{*bytes, 0x20:ptr[0x10]:{4:ptr[0xba0]:{4:ptr[0x10]:{8:ptr[0x10]:com=IDirect3DDevice8}, 0xb80:u32{=0}, 0xb90:ptr[0x20]:u32{=0}, 0xb98:u32{=0}}}}) -> i32; gfields={0x00a539bc:ptr[0x190]:{*bytes, 0x183:u8{=0,1}, 0x188:ptr[0x40]:{0x38:ptr[0x300]:f32}}}; allocfail=1")
