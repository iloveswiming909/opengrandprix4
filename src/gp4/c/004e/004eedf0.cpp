#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct VertexBufferRecord_004eedf0 {
    uint32_t parent_00;
    uint32_t vertexBuffer_04;
    uint32_t length_08;
    uint32_t format_0c;
    uint8_t flag_10;
    uint8_t pad_11[3];
    uint32_t field_14;
    uint32_t field_18;
    uint32_t field_1c;
    uint32_t field_20;
    uint32_t field_24;
};
struct Object_004eedf0 {
    uint8_t pad_00[0x20];
    void* parent_20;
    uint8_t pad_24[0x89e8 - 0x24];
    VertexBufferRecord_004eedf0* record_89e8;
    IDirect3DIndexBuffer8* indexBuffer_89ec;
};
#pragma pack(pop)

typedef void* (__stdcall *GetProcessHeap_t)();
typedef void* (__stdcall *HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);

// FUNCTION: GP4 0x004eedf0
int32_t __fastcall FUN_004eedf0(Object_004eedf0* self, void* /*edx*/) {
    uint32_t* slot = GP4_ARRAY(uint32_t, 0x00a97c34);
    uint32_t* endSlot = GP4_ARRAY(uint32_t, 0x00a9eb70);
    do {
        reinterpret_cast<uint8_t*>(slot)[-4] = 0;
        *slot = 0xffffffffu;
        slot = reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(slot) + 0x54c);
    } while (slot < endSlot);

    void* heap = GP4_IAT(GetProcessHeap_t, 0x005f02a4)();
    VertexBufferRecord_004eedf0* record =
        static_cast<VertexBufferRecord_004eedf0*>(GP4_IAT(HeapAlloc_t, 0x005f02a8)(heap, 0, 0x28));
    if (record != nullptr) {
        void* deviceWrapper =
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->parent_20) + 4);
        record->length_08 = 0x4980;
        record->format_0c = 0x112;
        record->field_14 = 0x24c;
        record->field_18 = 0x20;
        record->flag_10 = 1;
        record->vertexBuffer_04 = 0;
        record->field_1c = 0;
        record->field_24 = 0;
        record->field_20 = 0;
        record->parent_00 = reinterpret_cast<uint32_t>(self->parent_20);
        gp4::thiscall_<0x0044f0a0, int32_t>(
            deviceWrapper, 0x4980, 0x208, 0x112, 0,
            reinterpret_cast<uint32_t>(&record->vertexBuffer_04),
            reinterpret_cast<uint32_t>(GP4_ARRAY(const char, 0x00664978)));
    }
    self->record_89e8 = record;

    {
        void* deviceWrapper =
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->parent_20) + 4);
        int32_t result = gp4::thiscall_<0x0044f220, int32_t>(
            deviceWrapper, 0x11b8, 8, 0x65, 0,
            reinterpret_cast<uint32_t>(&self->indexBuffer_89ec),
            reinterpret_cast<uint32_t>(GP4_ARRAY(const char, 0x00664cf8)));
        if (result != 0) {
            return -2147467259;
        }
    }

    IDirect3DIndexBuffer8* indexBuffer = self->indexBuffer_89ec;
    uint8_t* data = nullptr;
    indexBuffer->Lock(0, 0x11b8, reinterpret_cast<uint8_t**>(&data), 0);
    uint16_t* indices = reinterpret_cast<uint16_t*>(data);
    for (int32_t outer = 0; outer <= 20; ++outer) {
        for (int32_t middle = 0; middle <= 2; ++middle) {
            for (int32_t inner = 0; inner <= 5; ++inner) {
                int32_t value = middle + (inner + outer * 7) * 4;
                uint16_t* quad = indices + outer * 108 + middle * 36 + inner * 6;
                quad[0] = static_cast<uint16_t>(value);
                quad[1] = static_cast<uint16_t>(value + 1);
                quad[2] = static_cast<uint16_t>(value + 4);
                quad[3] = static_cast<uint16_t>(value + 4);
                quad[4] = static_cast<uint16_t>(value + 1);
                quad[5] = static_cast<uint16_t>(value + 5);
            }
        }
    }
    indexBuffer->Unlock();
    return 0;
}
GP4_IMPL(0x004eedf0, FUN_004eedf0, "thiscall(ptr[0x89f0]:{0x20:ptr[0x10]:{4:ptr[0xbb0]:{4:ptr[0xc]:{8:ptr[0x10]:com=IDirect3DDevice8},0xb80:u32{=2},0xb84:u32{=2},0xb90:ptr[0x18]:{8:u32{=0,1}}@heap,0xb94:ptr[0x18]:{8:u32{=0,1},0x14:u32{=0,1}}@heap,0xb98:i32{=-1,0,1},0xb9c:i32{=-1,0,1}}},0x89e8:u32[0..3],0x89ec:u32[0..3]}) -> i32; allocfail=1; comfail=off:IDirect3DIndexBuffer8::Lock")
