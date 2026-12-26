#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Params_0045bd20 {
    uint8_t* Engine00;        // render engine / state cache
    int32_t Index04;          // slot index, -1 = use Texture08
    uint32_t Texture08;
    uint32_t VertexBuffer0c;
    uint8_t Unknown10[0x14];
    uint8_t AlphaBlend24;
    uint8_t AdditiveBlend25;
    uint8_t Unknown26;
    uint8_t ClampAddress27;
};
struct Slot_0045bd20 {
    uint8_t Unknown00[0x38];
    uint32_t Texture38;
    uint8_t Unknown3c[0x4c - 0x3c];
};
struct SlotOwner_0045bd20 {
    uint8_t Unknown00[0x24];
    Slot_0045bd20* Slots24;
};
#pragma pack(pop)

#define DAT_009fb2d8 GP4_GLOBAL(float, 0x009fb2d8)
#define DAT_009fb2dc GP4_GLOBAL(float, 0x009fb2dc)
#define DAT_009fb2e0 GP4_GLOBAL(float, 0x009fb2e0)
#define DAT_009fb2e4 GP4_GLOBAL(float, 0x009fb2e4)
#define DAT_009fb2e8 GP4_GLOBAL(float, 0x009fb2e8)
#define DAT_009fb2ec GP4_GLOBAL(float, 0x009fb2ec)
#define DAT_009fb2f0 GP4_GLOBAL(float, 0x009fb2f0)
#define DAT_009fb2f4 GP4_GLOBAL(float, 0x009fb2f4)
#define DAT_009fb2f8 GP4_GLOBAL(float, 0x009fb2f8)
#define DAT_009fb2fc GP4_GLOBAL(float, 0x009fb2fc)
#define DAT_009fb300 GP4_GLOBAL(float, 0x009fb300)
#define DAT_009fb304 GP4_GLOBAL(float, 0x009fb304)
#define DAT_009fb308 GP4_GLOBAL(float, 0x009fb308)
#define DAT_009fb30c GP4_GLOBAL(float, 0x009fb30c)
#define DAT_009fb310 GP4_GLOBAL(float, 0x009fb310)
#define DAT_009fb314 GP4_GLOBAL(float, 0x009fb314)
#define DAT_009fb318 GP4_GLOBAL(float, 0x009fb318)

static void SetRS(uint8_t* engine, int state, int value) {
    gp4::thiscall_<0x0044d290, int>(engine, state, value);
}
static void SetTSS(uint8_t* engine, int stage, int type, int value) {
    gp4::thiscall_<0x0044d310, int>(engine, stage, type, value);
}

// Draws a two-triangle list from the parameter block's vertex buffer with a white material,
// saving and restoring render states 0x89 and 0x1c. eax on return: the incoming eax for a null
// block, 0 for a block without vertex buffer, else the last callee's result.
// FUNCTION: GP4 0x0045bd20
void __cdecl FUN_0045bd20(gp4::Regs* r) {
    Params_0045bd20* p = GP4_REGS_ARG(0, Params_0045bd20*);
    if (p == nullptr) {
        return;
    }
    if (p->VertexBuffer0c == 0) {
        r->eax = 0;
        return;
    }
    uint8_t* engine = p->Engine00;
    uint32_t lighting;
    uint32_t zfunc;
    gp4::thiscall_<0x0044d3b0, int>(engine, 0x89, &lighting);
    gp4::thiscall_<0x0044d3b0, int>(engine, 0x1c, &zfunc);
    // the original keeps the flag in its own argument slot (caller-visible byte)
    uint8_t& inScene = *reinterpret_cast<uint8_t*>(GP4_REGS_ARG_SLOT(0));
    inScene = engine[0x24b8];
    if (inScene == 0) {
        gp4::thiscall_<0x0044ad60, int>(engine, 1);
    }
    const uint32_t texture =
        p->Index04 != -1
            ? (*reinterpret_cast<SlotOwner_0045bd20**>(engine + 4))->Slots24[p->Index04].Texture38
            : p->Texture08;
    if (static_cast<int8_t>(engine[0x1f9c]) < 0 || *reinterpret_cast<uint32_t*>(engine + 0x1f7c) != texture) {
        *reinterpret_cast<uint32_t*>(engine + 0x1f7c) = texture;
        engine[0x1f9c] = 1;
        engine[0x1fa4] = 1;
    }
    if (static_cast<int8_t>(engine[0x1f9d]) < 0 || *reinterpret_cast<uint32_t*>(engine + 0x1f80) != 0) {
        *reinterpret_cast<uint32_t*>(engine + 0x1f80) = 0;
        engine[0x1f9d] = 1;
        engine[0x1fa4] = 1;
    }
    SetRS(engine, 0x89, 0);
    SetRS(engine, 0x1c, 0);
    SetRS(engine, 7, 0);
    (*reinterpret_cast<IDirect3DDevice8**>(engine + 8))->SetPixelShader(0);
    if (*reinterpret_cast<uint32_t*>(engine + 0x1fd0) != 0 || *reinterpret_cast<uint32_t*>(engine + 0x1fd4) != 0) {
        *reinterpret_cast<uint32_t*>(engine + 0x1fd0) = 0;
        *reinterpret_cast<uint32_t*>(engine + 0x1fd4) = 0;
        (*reinterpret_cast<IDirect3DDevice8**>(engine + 8))->SetIndices(nullptr, 0);
    }
    const uint32_t vb = p->VertexBuffer0c;
    if (vb != *reinterpret_cast<uint32_t*>(engine + 0x1fb0) || *reinterpret_cast<uint32_t*>(engine + 0x1fc0) != 0x1c) {
        *reinterpret_cast<uint32_t*>(engine + 0x1fb0) = vb;
        *reinterpret_cast<uint32_t*>(engine + 0x1fc0) = 0x1c;
        (*reinterpret_cast<IDirect3DDevice8**>(engine + 8))
            ->SetStreamSource(0, reinterpret_cast<IDirect3DVertexBuffer8*>(vb), 0x1c);
    }
    (*reinterpret_cast<IDirect3DDevice8**>(engine + 8))->SetVertexShader(0x144);
    SetRS(engine, 0x8d, 1);
    SetRS(engine, 0x91, 1);
    SetRS(engine, 0x93, 0);
    SetRS(engine, 0x92, 0);
    SetRS(engine, 0x94, 0);
    if (p->ClampAddress27 != 0) {
        SetTSS(engine, 0, 0xd, 1);
        SetTSS(engine, 0, 0xe, 1);
    } else {
        SetTSS(engine, 0, 0xd, 3);
        SetTSS(engine, 0, 0xe, 3);
    }
    SetTSS(engine, 0, 0xb, 0);
    SetTSS(engine, 0, 2, 2);
    SetTSS(engine, 0, 1, 4);
    SetTSS(engine, 0, 3, 0);
    SetTSS(engine, 0, 5, 2);
    SetTSS(engine, 0, 4, 4);
    SetTSS(engine, 0, 6, 0);
    SetTSS(engine, 1, 1, 1);
    SetTSS(engine, 1, 4, 1);
    if (p->AlphaBlend24 != 0) {
        SetRS(engine, 0x1b, 1);
        SetRS(engine, 0xf, 1);
        SetRS(engine, 0x19, 7);
        SetRS(engine, 0x18, 1);
    } else {
        SetRS(engine, 0x1b, 0);
        SetRS(engine, 0xf, 0);
    }
    SetRS(engine, 0x1d, 0);
    if (p->AdditiveBlend25 == 0) {
        SetRS(engine, 0x13, 5);
        SetRS(engine, 0x14, 6);
    } else {
        SetRS(engine, 0x13, 2);
        SetRS(engine, 0x14, 2);
    }
    // D3DMATERIAL8 at 0x009fb2d8: white diffuse and ambient, black specular and emissive
    DAT_009fb2e4 = 1.0f;
    DAT_009fb2e0 = 1.0f;
    DAT_009fb2dc = 1.0f;
    DAT_009fb2d8 = 1.0f;
    DAT_009fb2f4 = 1.0f;
    DAT_009fb2f0 = 1.0f;
    DAT_009fb2ec = 1.0f;
    DAT_009fb2e8 = 1.0f;
    DAT_009fb304 = 0.0f;
    DAT_009fb300 = 0.0f;
    DAT_009fb2fc = 0.0f;
    DAT_009fb2f8 = 0.0f;
    DAT_009fb314 = 0.0f;
    DAT_009fb310 = 0.0f;
    DAT_009fb30c = 0.0f;
    DAT_009fb308 = 0.0f;
    DAT_009fb318 = 0.0f;
    float* const material = &DAT_009fb2d8;
    if (static_cast<int8_t>(engine[0x1fac]) < 0 || *reinterpret_cast<float**>(engine + 0x1fa8) != material) {
        *reinterpret_cast<float**>(engine + 0x1fa8) = material;
        engine[0x1fac] = 1;
    }
    gp4::thiscall_<0x0044d440, int>(engine);
    (*reinterpret_cast<IDirect3DDevice8**>(engine + 8))->DrawPrimitive(4, 0, 2);
    if (inScene == 0) {
        gp4::thiscall_<0x0044c4c0, int>(engine, 1);
    }
    SetRS(engine, 7, 1);
    SetRS(engine, 0x89, static_cast<int>(lighting));
    r->eax = static_cast<uint32_t>(gp4::thiscall_<0x0044d290, int>(engine, 0x1c, static_cast<int>(zfunc)));
}
GP4_IMPL(0x0045bd20, FUN_0045bd20, "regs(eax:u32, arg0:nptr[0x28]:{0:ptr[0x2500]:{4:ptr[0x28]:{0x24:ptr[0xa0]:{0*2/0x4c:u32{=0,1,2}, 0x38*2/0x4c:u32{=0,1,2}}}, 8:ptr[16]:com=IDirect3DDevice8, 0x1f7c:u32{=0,1,2}, 0x1f80:u32{=0,1}, 0x1f9c:u8{0,1,0xff}, 0x1f9d:u8{0,1,0xff}, 0x1fa8:u32{=0,0x009fb2d8}, 0x1fac:u8{0,1,0xff}, 0x1fb0:u32{=0,0x00a80000}, 0x1fc0:u32{=0,0x1c}, 0x1fd0:u32{=0,1}, 0x1fd4:u32{=0,1}, 0x24b8:u8{0,1}}, 4:i32{=-1,0,1}, 8:u32{=0,1,2}, 0xc:u32{=0,0x00a80000}, 0x24:u8{0,1}, 0x25:u8{0,1}, 0x27:u8{0,1}}) -> eax")
