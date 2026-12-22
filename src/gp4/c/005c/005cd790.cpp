#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

struct Unknown_005cd790;
typedef void(__stdcall* OutputDebugStringA_fn)(const char*);
extern "C" void* __cdecl memcpy(void*, const void*, size_t);

#pragma pack(push, 1)
struct QuadUV_005cd790 {            // the 0x10-byte texture rect Buffer1c points at
    float VTop;                     // +0x0
    float ULeft;                    // +0x4
    float VBottom;                  // +0x8
    float URight;                   // +0xc
};
struct Vertex_005cd790 {            // FVF 0x142 = XYZ|DIFFUSE|TEX1
    float x, y, z;
    uint32_t diffuse;
    float u, v;
};
struct Unknown_005cd790 {
    IDirect3DVertexBuffer8* Vertices00; // +0x00
    int32_t Unknown04;                  // +0x04
    float Width08;                      // +0x08
    float Height0c;                     // +0x0c
    uint8_t Unknown10[4];               // +0x10
    int32_t Texture14;                  // +0x14
    uint32_t Colour18;                  // +0x18
    QuadUV_005cd790* Buffer1c;          // +0x1c
    float ScaleU20;                     // +0x20
    float ScaleV24;                     // +0x24
    int32_t Border28;                   // +0x28: 0 = plain quad, else border strip size
};
#pragma pack(pop)

// Builds (or rebuilds) an image's vertex buffer: a 4-vertex quad when Border28
// is 0, otherwise a 24-vertex two-strip border grid inset by Border28 texels.
// FUNCTION: GP4 0x005cd790
int32_t __fastcall Image_RebuildVB(Unknown_005cd790* self, void* /*edx*/) {
    int newBuffer = 0;
    if (self->Vertices00 != nullptr) {
        GP4_D3D_DEVICE->SetStreamSource(0, nullptr, 0);
        if (self->Vertices00->Release() != 0) {
            GP4_IAT(OutputDebugStringA_fn, 0x5f0290)(GP4_ARRAY(const char, 0x009eda8c));
        }
        self->Vertices00 = nullptr;
    }
    if (self->Buffer1c == nullptr) {
        newBuffer = 1;
        self->Buffer1c = reinterpret_cast<QuadUV_005cd790*>(gp4::cdecl_<0x00446a40, int32_t>(0x10));
        self->Buffer1c->VTop = 0.0f;
        self->Buffer1c->ULeft = 0.0f;
        self->Buffer1c->VBottom = 0.0f;
        self->Buffer1c->URight = 0.0f;
    }
    const QuadUV_005cd790* uv = self->Buffer1c;
    uint8_t* locked;
    if (self->Border28 == 0) {
        GP4_D3D_DEVICE->CreateVertexBuffer(0x60, 8, 0x142, 1, &self->Vertices00);
        if (self->Vertices00 != nullptr) {
            const float uMax = uv->URight * self->ScaleU20;
            const float vMax = uv->VBottom * self->ScaleV24;
            const uint32_t col = self->Colour18;
            const Vertex_005cd790 v[4] = {
                {0.0f,           self->Height0c, 0.5f, col, uv->ULeft, vMax},
                {0.0f,           0.0f,           0.5f, col, uv->ULeft, uv->VTop},
                {self->Width08,  self->Height0c, 0.5f, col, uMax,      vMax},
                {self->Width08,  0.0f,           0.5f, col, uMax,      uv->VTop},
            };
            self->Vertices00->Lock(0, 0x60, &locked, 0);
            memcpy(locked, v, 0x60);
            self->Vertices00->Unlock();
        } else {
            GP4_IAT(OutputDebugStringA_fn, 0x5f0290)(GP4_ARRAY(const char, 0x009edadc));
        }
    } else {
        using gp4::x87::ext_i32;
        using gp4::x87::ext_f32;
        using gp4::x87::fcom;
        using gp4::x87::narrow_f32;
        float s1 = narrow_f32(ext_i32(self->Border28) / ext_i32(GP4_GLOBAL(int32_t, 0x009ed5b8)));
        float s2 = narrow_f32(ext_i32(self->Border28) / ext_i32(GP4_GLOBAL(int32_t, 0x009ed5bc)));
        const float edgeScale = GP4_GLOBAL(float, 0x005fa0cc);
        if ((fcom(ext_f32(s1) + ext_f32(s1), ext_f32(self->Width08)) & 0x4100) == 0) {
            s1 = self->Width08 * edgeScale;
        }
        if ((fcom(ext_f32(s2) + ext_f32(s2), ext_f32(self->Height0c)) & 0x4100) == 0) {
            s2 = self->Height0c * edgeScale;
        }
        const int dim1 = gp4::thiscall_<0x005b81a0, int32_t>((void*)0x00b2e5b0, self->Texture14);
        const int dim2 = gp4::thiscall_<0x005b8180, int32_t>((void*)0x00b2e5b0, self->Texture14);
        const int maxDim = (dim2 > dim1)
            ? gp4::thiscall_<0x005b8180, int32_t>((void*)0x00b2e5b0, self->Texture14)
            : gp4::thiscall_<0x005b81a0, int32_t>((void*)0x00b2e5b0, self->Texture14);
        int t = maxDim - 1;
        int sh = 1;
        while (t != 1) {
            t >>= 1;
            ++sh;
        }
        const int pow2 = 1 << sh;
        const float ts = narrow_f32(ext_i32(self->Border28) / ext_i32(pow2));
        GP4_D3D_DEVICE->CreateVertexBuffer(0x240, 8, 0x142, 1, &self->Vertices00);
        if (self->Vertices00 != nullptr) {
            const float A = ts + uv->VTop;
            const float B = ts + uv->ULeft;
            const float C = self->Width08 - s1;
            const float D = uv->URight - ts;
            const float E = self->Height0c - s2;
            const float F = uv->VBottom - ts;
            const uint32_t col = self->Colour18;
            const Vertex_005cd790 v[24] = {
                {0.0f,          s2,            0.5f, col, uv->ULeft,  A},
                {0.0f,          0.0f,          0.5f, col, uv->ULeft,  uv->VTop},
                {s1,            s2,            0.5f, col, B,          A},
                {s1,            0.0f,          0.5f, col, B,          uv->VTop},
                {C,             s2,            0.5f, col, D,          A},
                {C,             0.0f,          0.5f, col, D,          uv->VTop},
                {self->Width08, s2,            0.5f, col, uv->URight, A},
                {self->Width08, 0.0f,          0.5f, col, uv->URight, uv->VTop},
                {0.0f,          E,             0.5f, col, uv->ULeft,  F},
                {0.0f,          s2,            0.5f, col, uv->ULeft,  A},
                {s1,            E,             0.5f, col, B,          F},
                {s1,            s2,            0.5f, col, B,          A},
                {C,             E,             0.5f, col, D,          F},
                {C,             s2,            0.5f, col, D,          A},
                {self->Width08, E,             0.5f, col, uv->URight, F},
                {self->Width08, s2,            0.5f, col, uv->URight, A},
                {0.0f,          self->Height0c, 0.5f, col, uv->ULeft,  uv->VBottom},
                {0.0f,          E,             0.5f, col, uv->ULeft,  F},
                {s1,            self->Height0c, 0.5f, col, B,          uv->VBottom},
                {s1,            E,             0.5f, col, B,          F},
                {C,             self->Height0c, 0.5f, col, D,          uv->VBottom},
                {C,             E,             0.5f, col, D,          F},
                {self->Width08, self->Height0c, 0.5f, col, uv->URight, uv->VBottom},
                {self->Width08, E,             0.5f, col, uv->URight, F},
            };
            self->Vertices00->Lock(0, 0x240, &locked, 0);
            memcpy(locked, v, 0x240);
            self->Vertices00->Unlock();
        } else {
            GP4_IAT(OutputDebugStringA_fn, 0x5f0290)(GP4_ARRAY(const char, 0x009edadc));
        }
    }
    int32_t result = (int32_t)(uintptr_t)self->Vertices00;
    if (result == 0) {
        GP4_IAT(OutputDebugStringA_fn, 0x5f0290)(GP4_ARRAY(const char, 0x009edaac));
    }
    if (newBuffer) {
        result = gp4::cdecl_<0x00446a60, int32_t>(self->Buffer1c);
        self->Buffer1c = nullptr;
    }
    return result;
}
GP4_IMPL(0x005cd790, Image_RebuildVB, "thiscall(ptr[0x100]:{0*4/4:nptr[16]:com=IDirect3DVertexBuffer8, 0x8:f32{=-1.0,0.5,1.0,10.0}, 0xc:f32{=-1.0,0.5,1.0,10.0}, 0x14:i32[-2..5], 0x18:u32{0,0xff000000,0xffffffff}, 0x1c:nptr[0x10]:f32, 0x20:f32{=0.25,0.5,1.0}, 0x24:f32{=0.25,0.5,1.0}, 0x28:i32{=0,64,128,512}}) -> i32; globals=layout=d3ddev_00b2e808; gfields={0x009ed5b8:i32[64..4096], 0x009ed5bc:i32[64..4096], 0x00b2e7c0:ptr[0x300]+0x80:i32[2..2048]}; comfail=off:IDirect3DVertexBuffer8::Lock")
