#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct FireDeviceHolder {
    uint8_t Unknown00[4];
    void* Device;
};
struct FireOwner {
    uint8_t Unknown00[4];
    FireDeviceHolder* Holder;
};
// One fire effect set (stride 0x24, table at 0x00a58b84).
struct FireSet {
    IDirect3DVertexBuffer8* VertexBuffer;
    IDirect3DIndexBuffer8* IndexBuffer;
    uint32_t VertexCount;
    uint32_t IndexCount;
    float TopRadius;
    float BottomRadius;
    uint32_t Segments;
    int Rows;
    float Height;
};
struct FireVertex {
    float X, Y, Z;
    uint32_t Colour;
    float U, V;
};
#pragma pack(pop)

// Builds the flame cylinder buffers of set 0 (every other set is only cleared).
// FUNCTION: GP4 0x004a5470
void __fastcall FUN_004a5470(FireOwner* self, void* /*edx*/, int index) {
    using namespace gp4::x87;
    FireSet* set = &GP4_ARRAY(FireSet, 0x00a58b84)[index];
    set->IndexBuffer = nullptr;
    set->IndexCount = 0;
    set->VertexCount = 0;
    set->VertexBuffer = nullptr;
    set->Height = 0.0f;
    set->BottomRadius = 0.0f;
    set->TopRadius = 0.0f;
    set->Rows = 0;
    set->Segments = 0;
    if (index != 0) {
        return;
    }
    set->Rows = 2;
    set->Segments = 10;
    set->BottomRadius = 0.5f;
    set->TopRadius = 0.2f;
    set->Height = 1.0f;
    set->VertexCount = 0x14;
    set->IndexCount = 0x14;
    if (gp4::thiscall_<0x0044f0a0, int>(self->Holder->Device, 0x1e0, 0x208, 0x142, 0, &set->VertexBuffer,
                                        GP4_ARRAY(const char, 0x0064ab18)) >= 0) {
        if (gp4::thiscall_<0x0044f220, int>(self->Holder->Device, set->IndexCount * 6, 0x208, 0x65, 0,
                                            &set->IndexBuffer, GP4_ARRAY(const char, 0x0064ab18)) < 0) {
            gp4::thiscall_<0x0044f350, void>(self->Holder->Device, &set->VertexBuffer);
            set->VertexBuffer = nullptr;
        }
    }

    const Ext count = ext_i64(static_cast<int64_t>(static_cast<uint64_t>(set->Segments)));
    const Ext half = ext_f32(GP4_GLOBAL(float, 0x005f0428));
    const Ext q = half / (count - half);
    const float angleStep = narrow_f32(ext_f32(GP4_GLOBAL(float, 0x005f042c)) * q);
    const float uStep = narrow_f32(q);
    if (set->VertexBuffer == nullptr) {
        return;
    }
    uint8_t* vertexData;
    if (set->VertexBuffer->Lock(0, 0, &vertexData, 0x2000) < 0) {
        return;
    }
    uint8_t* indexData;
    if (set->IndexBuffer->Lock(0, set->IndexCount * 6, &indexData, 0x2000) >= 0) {
        int i = 0;
        const Ext segments = ext_i64(static_cast<int64_t>(static_cast<uint64_t>(set->Segments)));
        if ((fcom(segments, ext_f32(GP4_GLOBAL(float, 0x005f0420))) & 0x4100) == 0) {
            Ext t = ext_f32(GP4_GLOBAL(float, 0x005f0420));
            int offset = 0;
            unsigned status;
            do {
                const Ext angle = ext_f32(angleStep) * t + ext_f32(GP4_GLOBAL(float, 0x005f042c));
                offset += 0x30;
                ++i;
                const Ext c = fcos(angle);
                const float cosine = narrow_f32(c);
                const Ext x = c * ext_f32(set[0].TopRadius);
                const Ext s = fsin(angle);
                const float sine = narrow_f32(s);
                const float zs = narrow_f32(s * ext_f32(set[0].TopRadius));
                FireVertex* v = reinterpret_cast<FireVertex*>(vertexData + offset - 0x30);
                v[0].X = narrow_f32(x);
                v[0].Y = narrow_f32(ext_f32(set->Height));
                v[0].Z = narrow_f32(ext_f32(set->TopRadius) * ext_f32(GP4_GLOBAL(float, 0x005f0424)) + ext_f32(zs));
                const Ext u = t * ext_f32(uStep);
                v[0].Colour = 0xffffffff;
                v[0].V = 0.0f;
                v[0].U = narrow_f32(u);
                const Ext bx = ext_f32(cosine) * ext_f32(set->BottomRadius);
                const Ext bz = ext_f32(sine) * ext_f32(set->BottomRadius);
                v[1].X = narrow_f32(bx);
                v[1].Y = 0.0f;
                v[1].Z = narrow_f32(ext_f32(set->BottomRadius) * ext_f32(GP4_GLOBAL(float, 0x005f0424)) + bz);
                v[1].Colour = 0xffffffff;
                v[1].U = narrow_f32(u);
                t = ext_i32(i);
                v[1].V = 1.0f;
                status = fcom(t, ext_i64(static_cast<int64_t>(static_cast<uint64_t>(set->Segments))));
            } while ((status & 0x500) == 0x100);
        }
        int j = 0;
        if (set->Rows * static_cast<int>(set->Segments) - 2 > 0) {
            int offset = 0;
            do {
                const int16_t base = static_cast<int16_t>(j);
                *reinterpret_cast<int16_t*>(indexData + offset) = base;
                *reinterpret_cast<int16_t*>(indexData + offset + 2) = static_cast<int16_t>(base + 3);
                *reinterpret_cast<int16_t*>(indexData + offset + 4) = static_cast<int16_t>(base + 1);
                *reinterpret_cast<int16_t*>(indexData + offset + 6) = base;
                j += 2;
                *reinterpret_cast<int16_t*>(indexData + offset + 8) = static_cast<int16_t>(base + 2);
                *reinterpret_cast<int16_t*>(indexData + offset + 10) = static_cast<int16_t>(base + 3);
                offset += 12;
            } while (j < set->Rows * static_cast<int>(set->Segments) - 2);
        }
        set->IndexBuffer->Unlock();
    }
    set->VertexBuffer->Unlock();
}
GP4_IMPL(0x004a5470, FUN_004a5470, "thiscall(ptr[0x10]:{4:ptr[0x10]:{4:ptr[0xbb0]:{4:ptr[0xc]:{8:ptr[0x10]:com=IDirect3DDevice8},0xb80:u32{=2},0xb84:u32{=2},0xb90:ptr[0x18]:{8:u32{=0},0x14:u32{=0,1}}@heap,0xb94:ptr[0x18]:{8:u32{=0,1},0x14:u32{=0,1}}@heap,0xb98:i32{=-1,0,1},0xb9c:i32{=-1,0,1}}}}, i32{=0,0,0,0,1,2,5}) -> void")
