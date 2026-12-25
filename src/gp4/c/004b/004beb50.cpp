#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Unknown_004beb50_Engine {
    uint8_t Unknown00[8];
    IDirect3DDevice8* Device;
    uint8_t Unknown0c[0x1f74];
    int32_t Field1f80;
    uint8_t Unknown1f84[0x19];
    int8_t Field1f9d;
    uint8_t Unknown1f9e[6];
    uint8_t Field1fa4;
    uint8_t Unknown1fa5[3];
    void* Material;
    int8_t MaterialDirty;
    uint8_t Unknown1fad[3];
    IDirect3DVertexBuffer8* StreamSource;
    uint8_t Unknown1fb4[0xc];
    uint32_t StreamStride;
};

struct Unknown_004beb50 {
    Unknown_004beb50_Engine* Engine;
    uint8_t Unknown04[0x38];
    IDirect3DVertexBuffer8* VertexBuffer;
    uint8_t Unknown40[0xdf4];
    uint32_t SavedState0e34;
    uint32_t SavedState0e38;
    uint32_t SavedState0e3c;
    uint8_t Unknown0e40[0xc];
    uint8_t Flag0e4c;
};
#pragma pack(pop)

#define SET_RENDER_STATE(state, value) gp4::thiscall_<0x0044d290, int>(self->Engine, state, value)
#define SET_STAGE_STATE(stage, state, value) gp4::thiscall_<0x0044d310, int>(self->Engine, stage, state, value)

// Sets the device up for drawing the TV overlay: saves some states, binds the overlay vertex buffer and a
// white material, then selects the blend mode and the texture filtering.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004beb50
void __fastcall CGP4TVOverlay_SetupRenderStates(Unknown_004beb50* self, void* /*edx*/, int32_t filtered) {
    SET_RENDER_STATE(0x2f, 0);
    gp4::thiscall_<0x0044d3b0, int>(self->Engine, 0x89, &self->SavedState0e34);
    SET_RENDER_STATE(0x1d, 0);
    self->Engine->Device->SetVertexShader(0x144);
    {
        Unknown_004beb50_Engine* engine = self->Engine;
        IDirect3DVertexBuffer8* buffer = self->VertexBuffer;
        if (buffer != engine->StreamSource || engine->StreamStride != 0x1c) {
            engine->StreamSource = buffer;
            engine->StreamStride = 0x1c;
            engine->Device->SetStreamSource(0, buffer, 0x1c);
        }
    }
    SET_RENDER_STATE(0x1b, 1);
    SET_RENDER_STATE(0x13, 5);
    SET_RENDER_STATE(0x14, 6);
    SET_RENDER_STATE(0xf, 1);
    SET_RENDER_STATE(0x18, GP4_GLOBAL(int32_t, 0x009fa994) == 0 ? 0x50 : 8);
    SET_RENDER_STATE(0x19, 7);
    SET_RENDER_STATE(7, 0);
    SET_RENDER_STATE(0x8d, 1);
    SET_RENDER_STATE(0x1c, 0);
    SET_RENDER_STATE(0x89, 0);
    SET_STAGE_STATE(0, 0xb, 0);
    SET_STAGE_STATE(0, 1, 3);
    SET_STAGE_STATE(0, 2, 2);
    SET_STAGE_STATE(0, 3, 0);
    SET_STAGE_STATE(0, 0x18, 0);
    SET_RENDER_STATE(0x91, 1);
    gp4::thiscall_<0x0044cb50, int>(self->Engine);
    {
        Unknown_004beb50_Engine* engine = self->Engine;
        if (engine->Field1f9d < 0 || engine->Field1f80 != 0) {
            engine->Field1f80 = 0;
            engine->Field1f9d = 1;
            engine->Field1fa4 = 1;
        }
    }
    SET_STAGE_STATE(1, 0xb, 1);
    SET_STAGE_STATE(1, 1, 1);
    SET_STAGE_STATE(1, 4, 1);
    float* material = GP4_ARRAY(float, 0x00a67868);
    material[3] = 1.0f;
    material[2] = 1.0f;
    material[1] = 1.0f;
    material[0] = 1.0f;
    material[7] = 1.0f;
    material[6] = 1.0f;
    material[5] = 1.0f;
    material[4] = 1.0f;
    material[11] = 0.0f;
    material[10] = 0.0f;
    material[9] = 0.0f;
    material[8] = 0.0f;
    material[15] = 0.0f;
    material[14] = 0.0f;
    material[13] = 0.0f;
    material[12] = 0.0f;
    material[16] = 0.0f;
    {
        Unknown_004beb50_Engine* engine = self->Engine;
        if (engine->MaterialDirty < 0 || engine->Material != material) {
            engine->Material = material;
            engine->MaterialDirty = 1;
        }
    }
    if (self->Flag0e4c != 0) {
        SET_RENDER_STATE(0x13, 6);
        SET_RENDER_STATE(0x14, 5);
    } else {
        SET_RENDER_STATE(0x13, 5);
        SET_RENDER_STATE(0x14, 6);
    }
    gp4::thiscall_<0x0044d3f0, int>(self->Engine, 0, 0x11, &self->SavedState0e38);
    gp4::thiscall_<0x0044d3f0, int>(self->Engine, 0, 0x10, &self->SavedState0e3c);
    if (static_cast<uint8_t>(filtered) != 0) {
        SET_STAGE_STATE(0, 0x11, 2);
        SET_STAGE_STATE(0, 0x10, 2);
    } else {
        SET_STAGE_STATE(0, 0x11, 1);
        SET_STAGE_STATE(0, 0x10, 1);
    }
}
GP4_IMPL(0x004beb50, CGP4TVOverlay_SetupRenderStates,
         "thiscall(ptr[0xe50]:{*bytes, 0:ptr[0x2000]:{0x8c:i32{=0,1,2,3}, 0x44a:u8{=0,0x80}, 0x554:u32{=0,1,2,3}, 0x56c:u8{=0,1}, 0x56d:u8{=0,1}, 0x58a:u8{=0xff,3}, 0xe74:u32[0..200], 0xe78*256/4:u32{=0,1,2}, 0x1378*256/4:u32{=0xffffffff,0,1,2}, 8:ptr[8]:com=IDirect3DDevice8, 0x1f80:u32{=0,1}, 0x1f9d:u8{=0,1,0xff}, 0x1fa8:u32{=0,0x00a67868}, 0x1fac:u8{=0,1,0xff}, 0x1fb0:u32{=0,0x1000}, 0x1fc0:u32{=0x1c,0x20}}, 0x3c:u32{=0,0x1000}, 0xe4c:u8{=0,1}}, i32{=0,1}) -> void; gfields={0x009fa994:u32{=0,1}}")
