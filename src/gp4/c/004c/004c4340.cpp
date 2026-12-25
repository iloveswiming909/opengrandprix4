#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct OverlayVertex { float x; float y; float z; float rhw; uint32_t colour; float u; float v; };
#pragma pack(pop)

// Binds a texture in the engine's state cache (dirty flags set when it changes).
static __forceinline void SetCachedTexture(uint8_t* engine, uint32_t texture) {
    if ((*(engine + 0x1f9c) & 0x80) != 0 || *reinterpret_cast<uint32_t*>(engine + 0x1f7c) != texture) {
        *reinterpret_cast<uint32_t*>(engine + 0x1f7c) = texture;
        *(engine + 0x1f9c) = 1;
        *(engine + 0x1fa4) = 1;
    }
}

// FUNCTION: GP4 0x004c4340
void __fastcall FUN_004c4340(uint8_t* self, void* /*edx*/, float offsetY, float offsetX) {
    using namespace gp4::x87;
    gp4::thiscall_<0x0044d310, int>(*reinterpret_cast<uint8_t**>(self), 0, 4, 2);
    gp4::thiscall_<0x0044d310, int>(*reinterpret_cast<uint8_t**>(self), 0, 5, 2);
    gp4::thiscall_<0x0044d310, int>(*reinterpret_cast<uint8_t**>(self), 0, 6, 0);
    gp4::thiscall_<0x0044d310, int>(*reinterpret_cast<uint8_t**>(self), 0, 1, 2);
    gp4::thiscall_<0x0044d310, int>(*reinterpret_cast<uint8_t**>(self), 0, 2, 2);
    gp4::thiscall_<0x0044d310, int>(*reinterpret_cast<uint8_t**>(self), 0, 3, 0);

    float width = narrow_f32(ext_i64(static_cast<int64_t>(static_cast<uint64_t>(GP4_GLOBAL(uint32_t, 0x00a532c0)))) *
                             ext_f32(GP4_GLOBAL(float, 0x005f0c5c)));
    IDirect3DVertexBuffer8* buffer = *reinterpret_cast<IDirect3DVertexBuffer8**>(self + 0x3c);
    *reinterpret_cast<int*>(self + 0xe48) = 2;
    float height = narrow_f32(ext_i64(static_cast<int64_t>(static_cast<uint64_t>(GP4_GLOBAL(uint32_t, 0x00a532bc)))) *
                              ext_f32(GP4_GLOBAL(float, 0x005f0c5c)) * ext_f32(*reinterpret_cast<float*>(self + 0x68)));
    float y = narrow_f32(ext_i64(static_cast<int64_t>(static_cast<uint64_t>(GP4_GLOBAL(uint32_t, 0x00a532b8)))) +
                         ext_f32(offsetX) - ext_f32(width) * ext_f32(GP4_GLOBAL(float, 0x005f0424)));
    float x = narrow_f32(ext_i64(static_cast<int64_t>(static_cast<uint64_t>(GP4_GLOBAL(uint32_t, 0x00a532b4)))) +
                         ext_f32(offsetY) - ext_f32(height) * ext_f32(GP4_GLOBAL(float, 0x005f0424)));
    buffer->Lock(0, 0, reinterpret_cast<uint8_t**>(self + 0x64), 0x2000);

    *(self + 0xe43) = 0;
    uint32_t colour = (*reinterpret_cast<uint32_t*>(self + 0xe44) << 24) | *reinterpret_cast<uint32_t*>(self + 0xe40);
    SetCachedTexture(*reinterpret_cast<uint8_t**>(self), *reinterpret_cast<uint32_t*>(self + 0x2c));

    float y1 = narrow_f32(ext_f32(y) + ext_f32(width));
    float x1 = narrow_f32(ext_f32(x) + ext_f32(height));
    OverlayVertex*& out = *reinterpret_cast<OverlayVertex**>(self + 0x64);
    OverlayVertex vertex;
    vertex.z = 0.0f;
    vertex.rhw = 1.0f;
    vertex.colour = colour;

    vertex.x = x;  vertex.y = y1; vertex.u = 0.0f; vertex.v = 1.0f; *out = vertex; out++;
    vertex.x = x;  vertex.y = y;  vertex.u = 0.0f; vertex.v = 0.0f; *out = vertex; out++;
    vertex.x = x1; vertex.y = y1; vertex.u = 1.0f; vertex.v = 1.0f; *out = vertex; out++;
    vertex.x = x1; vertex.y = y;  vertex.u = 1.0f; vertex.v = 0.0f; *out = vertex; out++;
    vertex.x = x1; vertex.y = y1; vertex.u = 1.0f; vertex.v = 1.0f; *out = vertex; out++;
    vertex.x = x;  vertex.y = y;  vertex.u = 0.0f; vertex.v = 0.0f; *out = vertex; out++;

    buffer = *reinterpret_cast<IDirect3DVertexBuffer8**>(self + 0x3c);
    buffer->Unlock();

    uint8_t* engine = *reinterpret_cast<uint8_t**>(self);
    int primitives = *reinterpret_cast<int*>(self + 0xe48);
    gp4::thiscall_<0x0044d440, void>(engine);
    IDirect3DDevice8* device = *reinterpret_cast<IDirect3DDevice8**>(engine + 8);
    device->DrawPrimitive(4, 0, primitives);

    SetCachedTexture(*reinterpret_cast<uint8_t**>(self), *reinterpret_cast<uint32_t*>(self + 0x24));
}
GP4_IMPL(0x004c4340, FUN_004c4340, "thiscall(ptr[0xe50]:{0:ptr[0x2000]:{8:ptr[16]:com=IDirect3DDevice8, 0x34*256/4:u32{=0,1}, 0x674*256/8:u32{=0,1}, 0xe78*256/4:u32{=0,1}, 0x1378*256/4:u32{=0xffffffff,0,1,2}, 0x1778*256/8:u32{=0,1}, 0x1f7c:u32{=0,1,2}, 0x1f9c:u8{=0,1,0x80}}, 0x24:u32{=0,1,2}, 0x2c:u32{=0,1,2}, 0x3c:ptr[16]:com=IDirect3DVertexBuffer8, 0x64:ptr[0x100]:bytes, 0x68:f32{=1.0,0.5,0.3,1.7}, 0xe40:u32, 0xe44:u32}, f32{=0.0,1.0,0.3,640.0,17.25}, f32{=0.0,1.0,0.7,480.0,33.125}) -> void; gfields={0x00a532b4:u32[0..2000], 0x00a532b8:u32[0..2000], 0x00a532bc:u32[0..2000], 0x00a532c0:u32[0..2000]}")
