#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Unknown_00488c60_Renderer {
    uint8_t Unknown00[8];
    IDirect3DDevice8* Device;
    uint8_t Unknown0c[0x534 - 0x0c];
    int32_t Light0Enabled534;
    uint8_t Unknown538[0x20d8 - 0x538];
    uint8_t LightCached20d8;
    uint8_t Unknown20d9[7];
    D3DLIGHT8 Light20e0;
};
struct Unknown_00488c60_Source {
    uint8_t Unknown00[0x24];
    D3DVECTOR Direction24;
    uint32_t AmbientColor30;
    uint32_t DiffuseColor34;
};
#pragma pack(pop)

#define g_Renderer GP4_GLOBAL(Unknown_00488c60_Renderer*, 0x00a4dc28)
#define g_Light0 GP4_GLOBAL(D3DLIGHT8, 0x00a4c998)
#define g_LightMode GP4_GLOBAL(int32_t, 0x00644ba8)

static inline int32_t FloatToInt(const gp4::x87::Ext& value) {
    gp4::Regs c = {};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, value);
    gp4::call_regs(0x005daabc, c);
    return static_cast<int32_t>(c.eax);
}

// The body. levelSlot is the original's first-argument slot: it holds the source pointer and, when
// there is no usable source, is overwritten with the default diffuse level (the mode slot is untouched).
static __declspec(noinline) void FUN_00488c60_Body(uint32_t* levelSlot, int32_t mode) {
    Unknown_00488c60_Source* src = reinterpret_cast<Unknown_00488c60_Source*>(*levelSlot);
    uint32_t ambient = 0;
    uint32_t diffuse = 0;
    D3DVECTOR* direction = nullptr;
    float ambientLevel;
    if (src == nullptr || gp4::cdecl_<0x004a2a90, uint8_t>(src) != 0 || src->AmbientColor30 == 0) {
        if (mode == 0x14 || mode == 0x12 || mode == 0x16 || mode == 0x18) {
            ambientLevel = GP4_GLOBAL(float, 0x0064b294);
            *levelSlot = GP4_GLOBAL(uint32_t, 0x0064b298);
        } else {
            ambientLevel = GP4_GLOBAL(float, 0x0064b29c);
            *levelSlot = GP4_GLOBAL(uint32_t, 0x0064b2a0);
        }
    } else {
        diffuse = src->DiffuseColor34;
        direction = &src->Direction24;
        ambient = src->AmbientColor30;
    }
    Unknown_00488c60_Renderer* renderer = g_Renderer;
    if (renderer->LightCached20d8 != 0) {
        g_Light0 = renderer->Light20e0;
    }
    if (g_LightMode == 0x19) {
        GP4_GLOBAL(float, 0x00a4d4c4) = g_Light0.Diffuse.r;
        GP4_GLOBAL(float, 0x00a4caf0) = g_Light0.Diffuse.g;
        GP4_GLOBAL(float, 0x00a4caec) = g_Light0.Diffuse.b;
        GP4_GLOBAL(D3DVECTOR, 0x00a4ca00) = g_Light0.Direction;
        gp4::thiscall_<0x0044d3b0, int32_t>(renderer, 0x8b, GP4_ARRAY(uint32_t, 0x00a4d518));
        g_LightMode = mode;
    }
    if (direction != nullptr) {
        g_Light0.Direction = *direction;
    }
    if (diffuse == 0) {
        const uint32_t level = *levelSlot;
        GP4_GLOBAL(uint32_t, 0x00a4c99c) = level;
        GP4_GLOBAL(uint32_t, 0x00a4c9a0) = level;
        GP4_GLOBAL(uint32_t, 0x00a4c9a4) = level;
    } else {
        using namespace gp4::x87;
        g_Light0.Diffuse.r = narrow_f32(ext_i32(static_cast<int32_t>((diffuse >> 16) & 0xff)) * ext_f32(GP4_GLOBAL(float, 0x005f0514)));
        g_Light0.Diffuse.g = narrow_f32(ext_i32(static_cast<int32_t>((diffuse >> 8) & 0xff)) * ext_f32(GP4_GLOBAL(float, 0x005f0514)));
        g_Light0.Diffuse.b = narrow_f32(ext_i32(static_cast<int32_t>(diffuse & 0xff)) * ext_f32(GP4_GLOBAL(float, 0x005f0514)));
    }
    if (ambient == 0) {
        const uint32_t v = static_cast<uint32_t>(FloatToInt(gp4::x87::ext_f32(ambientLevel) * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0448))));
        ambient = ((v << 8) | v) << 8 | v;
    }
    gp4::thiscall_<0x0044d290, int32_t>(g_Renderer, 0x8b, ambient);
    renderer = g_Renderer;
    if (renderer->Device->SetLight(0, &g_Light0) >= 0) {
        renderer->LightCached20d8 = 1;
        renderer->Light20e0 = g_Light0;
    }
    gp4::thiscall_<0x0044d290, int32_t>(g_Renderer, 0x89, 1);
    renderer = g_Renderer;
    if (renderer->Device->LightEnable(0, 1) >= 0) {
        renderer->Light0Enabled534 = 1;
    }
}

// Sets light 0 (direction and diffuse colour) and the ambient render state (0x8b) from a source
// object, or from default intensities chosen by `mode` when there is no usable source; enables light 0.
// FUNCTION: GP4 0x00488c60
void __cdecl RenderState_SelectDiffuseSource(uint32_t source, int32_t mode) { FUN_00488c60_Body(&source, mode); }
GP4_IMPL(0x00488c60, RenderState_SelectDiffuseSource, "cdecl(nptr[0x40]:{*bytes, 0x24:f32, 0x28:f32, 0x2c:f32, 0x30:u32{=0,0x404040,0x7f}, 0x34:u32{=0,0x00ff8040,0x123456}}, i32{=0x14,0x12,0x16,0x18,0x19,3}) -> void; gfields={0x00a4dc28:ptr[0x2150]:{*bytes, 8:ptr[16]:com=IDirect3DDevice8, 0x20d8:u8{=0,1}}, 0x00644ba8:i32{=0x19,0x14}, 0x00a4c998*26/4:u32}")
