#include <gp4/gp4.h>
#include <gp4/d3d8.h>
#include <gp4/types/Class_005f04b8.h>

typedef void (__stdcall *OutputDebugStringA_t)(const char* text);

#pragma pack(push, 1)
struct Unknown_00481c30 {
    uint8_t Unknown00[0x28];
    IDirect3DVertexBuffer8* VertexBuffer28;
};
#pragma pack(pop)

// FUNCTION: GP4 0x00481c30
void __fastcall FUN_00481c30(Unknown_00481c30* self, void* /*edx*/) {
    self->VertexBuffer28 = nullptr;
    Class_005f0504* handles = GP4_GLOBAL(Class_005f04b8*, 0x00a4dc28)->handles_004;
    const int32_t hr = gp4::thiscall_<0x0044f0a0, int32_t>(
        handles, 0x50, 8, 0x102, 1,
        (int32_t)(uint32_t)&self->VertexBuffer28,
        (int32_t)(uint32_t)GP4_ARRAY(const char, 0x00643924));
    if (hr < 0) {
        GP4_IAT(OutputDebugStringA_t, 0x5f0290)(GP4_ARRAY(const char, 0x0064390c));
        return;
    }

    IDirect3DVertexBuffer8* vertexBuffer = self->VertexBuffer28;
    uint8_t* data;
    vertexBuffer->Lock(0, 0, &data, 0);
    uint32_t* vertex = reinterpret_cast<uint32_t*>(data);
    vertex[0x00] = 0xbe5f3b64;
    vertex[0x01] = 0xbe010625;
    vertex[0x02] = 0x3a83126f;
    vertex[0x03] = 0;
    vertex[0x04] = 0x3f800000;
    vertex[0x05] = 0xbe5f3b64;
    vertex[0x06] = 0x3e23d70b;
    vertex[0x07] = 0x3a83126f;
    vertex[0x08] = 0;
    vertex[0x09] = 0;
    vertex[0x0a] = 0x3e5f3b64;
    vertex[0x0b] = 0xbe010625;
    vertex[0x0c] = 0x3a83126f;
    vertex[0x0d] = 0x3f800000;
    vertex[0x0e] = 0x3f800000;
    vertex[0x0f] = 0x3e5f3b64;
    vertex[0x10] = 0x3e23d70b;
    vertex[0x11] = 0x3a83126f;
    vertex[0x12] = 0x3f800000;
    vertex[0x13] = 0;
    vertexBuffer->Unlock();
}
GP4_IMPL(0x00481c30, FUN_00481c30,
    "thiscall(ptr[0x100]:bytes) -> void; "
    "gfields={0x00a4dc28:ptr[0xc]:{4:ptr[0xbb0]:{4:ptr[0xc]:{8:ptr[16]:com=IDirect3DDevice8}, "
    "0xb80:u32{=1}, 0xb90:ptr[0x3000]:{8:u32{=0}}, 0xb98:u32{=0xffffffff}}}}; "
    "comfail=off:IDirect3DVertexBuffer8::Lock")
