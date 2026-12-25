#include <gp4/gp4.h>
#include <gp4/d3d8.h>

struct Unknown_00454010_Buffer {
    virtual int32_t __stdcall Slot00() = 0;
    virtual int32_t __stdcall Slot04() = 0;
    virtual int32_t __stdcall Slot08() = 0;
    virtual uint32_t* __stdcall GetBufferPointer() = 0;
};

#pragma pack(push, 1)
struct Unknown_00454010_Part {
    uint8_t Unknown00[0x24];
    int32_t Stride24;
    uint8_t Unknown28[0x10c];
    Unknown_00454010_Buffer* Remap134;
    uint8_t Unknown138[0x40];
    int32_t Count178;
    uint8_t Unknown17c[0x50];
};

struct Unknown_00454010_Vec {
    uint32_t x, y, z;
};

struct Unknown_00454010_Entry {
    uint32_t Colour;
    Unknown_00454010_Vec Normal;
};

struct Unknown_00454010_Vertex {
    Unknown_00454010_Vec Position;
    Unknown_00454010_Vec Normal;
    uint32_t Colour;
    uint32_t Unknown1c;
};

struct Unknown_00454010 {
    uint8_t Unknown00[0x1ec];
    uint32_t PartCount1ec;
    Unknown_00454010_Part* Parts1f0;
    uint32_t Total1f4;
    uint8_t Unknown1f8[0x44];
    uint8_t Dirty23c;
    uint8_t Unknown23d[3];
    int32_t Value240;
    Unknown_00454010_Vec Direction244;
    int32_t Value250;
    uint8_t Unknown254[0x4c];
    Unknown_00454010_Entry* Entries2a0;
    uint8_t Unknown2a4[4];
    int32_t FirstEntry2a8[1];
};
#pragma pack(pop)

// Recolours the vertex buffers of each part for one slice of the total vertex count. The optional
// remap buffer at part+0x134 is pinned to null in the spec, so that path is untested by emulation.
// FUNCTION: GP4 0x00454010
void __fastcall FUN_00454010(Unknown_00454010* self, void* /*edx*/, int value, const Unknown_00454010_Vec* direction,
                             int value250, uint32_t slices, int slice) {
    if (self->Dirty23c == 0) {
        return;
    }
    Unknown_00454010_Vec dir = *direction;
    self->Value240 = value;
    self->Dirty23c = 1;
    self->Direction244.x = dir.x;
    self->Value250 = value250;
    self->Direction244.y = dir.y;
    self->Direction244.z = dir.z;
    if (self->PartCount1ec != 0) {
        for (uint32_t i = 0; i < self->PartCount1ec; i++) {
            gp4::thiscall_<0x00464fb0, void>(&self->Parts1f0[i]);
        }
    }

    Unknown_00454010_Vertex vertex;
    gp4::thiscall_<0x00459730, uint32_t>(&vertex);
    int perSlice = self->Total1f4 / slices + slices;
    int first = perSlice * slice;
    int last = first + perSlice - 1;
    int base = 0;
    for (uint32_t i = 0; i < self->PartCount1ec; i++) {
        Unknown_00454010_Part* part = &self->Parts1f0[i];
        int count = part->Count178;
        int partLast = count + base - 1;
        if (first <= partLast && last >= base) {
            int lo = first > base ? first : base;
            int hi = last < partLast ? last : partLast;
            lo -= base;
            hi -= base;

            int colourOffset = 0;
            IDirect3DVertexBuffer8* vertexBuffer;
            void* indexBuffer;
            uint32_t fvf;
            uint32_t extra;
            gp4::thiscall_<0x00466410, void>(part, &vertexBuffer, &indexBuffer, &fvf, &extra);
            int stride = part->Stride24;
            if (fvf & 2) {
                colourOffset = 0xc;
            }
            if (fvf & 0x10) {
                colourOffset += 0xc;
            }
            int n = hi - lo + 1;
            uint8_t* data;
            if (vertexBuffer->Lock(stride * lo, n * stride, &data, 0x1000) >= 0) {
                data += colourOffset;
                int entryBase = self->FirstEntry2a8[i];
                for (; n != 0; n--) {
                    int index = part->Remap134 ? part->Remap134->GetBufferPointer()[lo] : lo;
                    Unknown_00454010_Entry* entry = &self->Entries2a0[index + entryBase];
                    vertex.Normal = entry->Normal;
                    vertex.Colour = entry->Colour;
                    gp4::thiscall_<0x004650e0, void>(part, &vertex);
                    *(uint32_t*)data = vertex.Colour;
                    data += stride;
                    lo++;
                }
                vertexBuffer->Unlock();
            }
            gp4::thiscall_<0x00466490, void>(part, &vertexBuffer, &indexBuffer);
        }
        base += count;
    }
}
GP4_IMPL(0x00454010, FUN_00454010,
         "thiscall(ptr[0x2b8]:{*bytes, 0x1ec:u32[0..3], 0x1f0:ptr[0x570]:{*bytes, 4*3/0x1cc:ptr[0x258]:{*bytes, 0x23c:u8{=0,1}, 0x244:f32, 0x248:f32, 0x24c:f32}, 0xc*3/0x1cc:u32{=0,2,0x10,0x12}, 0x24*3/0x1cc:u32{=4,8}, 0x130*3/0x1cc:u32{=0}, 0x134*3/0x1cc:u32{=0}, 0x13c*3/0x1cc:ptr[16]:com=IDirect3DVertexBuffer8, 0x140*3/0x1cc:ptr[16]:com=IDirect3DIndexBuffer8, 0x178*3/0x1cc:u32[0..4], 0x1a0*3/0x1cc:f32, 0x1a4*3/0x1cc:f32, 0x1a8*3/0x1cc:f32, 0x1ac*3/0x1cc:f32, 0x1b0*3/0x1cc:f32, 0x1b4*3/0x1cc:f32}, 0x1f4:u32[0..8], 0x23c:u8{=0,1,1,1}, 0x2a0:ptr[0x200]:bytes, 0x2a8*3/4:u32[0..4]}, i32, ptr[0x10]:bytes, i32, u32[1..4], u32[1..2]) -> void")
