#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Unknown_004ed680_Matrix { uint32_t m[16]; };
struct Unknown_004ed680_Engine {
    uint8_t Unknown00[8];
    IDirect3DDevice8* device;
    uint8_t Unknown0c[0x534 - 0xc];
    uint32_t light534;
    uint8_t Unknown538[0x1f7c - 0x538];
    uint32_t texture1f7c;
    uint32_t value1f80;
    uint8_t Unknown1f84[0x1f9c - 0x1f84];
    uint8_t flag1f9c;
    uint8_t flag1f9d;
    uint8_t Unknown1f9e[0x1fa4 - 0x1f9e];
    uint8_t flag1fa4;
    uint8_t Unknown1fa5[3];
    void* pointer1fa8;
    uint8_t flag1fac;
    uint8_t Unknown1fad[3];
    uint32_t stream1fb0;
    uint8_t Unknown1fb4[0x1fc0 - 0x1fb4];
    uint32_t stride1fc0;
    uint8_t Unknown1fc4[0x1fd0 - 0x1fc4];
    uint32_t indices1fd0;
    uint32_t base1fd4;
    uint8_t Unknown1fd8[0x2018 - 0x1fd8];
    Unknown_004ed680_Matrix world2018;
};
struct Unknown_004ed680_Entry {
    uint8_t Flag00;
    uint8_t Flag01;
    uint8_t Unknown02;
    uint8_t Flag03;
    uint8_t Unknown04[4];
    Unknown_004ed680_Matrix matrix;
};
#pragma pack(pop)

typedef Unknown_004ed680_Engine Engine;
typedef Unknown_004ed680_Entry Entry;

#define FIELD(type, off) (*(type*)(self + (off)))

static inline void SetTexture0(Engine* eng, uint32_t texture) {
    if ((eng->flag1f9c & 0x80) || eng->texture1f7c != texture) {
        eng->texture1f7c = texture;
        eng->flag1f9c = 1;
        eng->flag1fa4 = 1;
    }
}

static inline void RenderState(uint8_t* self, int state, int value) {
    gp4::thiscall_<0x0044d290, int>(FIELD(Engine*, 0x20), state, value);
}

static inline void StageState(uint8_t* self, int a, int b, int c) {
    gp4::thiscall_<0x0044d310, int>(FIELD(Engine*, 0x20), a, b, c);
}

// FUNCTION: GP4 0x004ed680
int __fastcall FUN_004ed680(uint8_t* self, void* /*edx*/) {
    uint8_t blend = 0;
    uint32_t slot;
    Engine* eng;

    FIELD(Engine*, 0x20)->device->SetPixelShader(0);
    FIELD(Engine*, 0x20)->device->SetVertexShader(0x112);
    eng = FIELD(Engine*, 0x20);
    if ((eng->flag1fac & 0x80) || eng->pointer1fa8 != self + 0x8984) {
        eng->pointer1fa8 = self + 0x8984;
        eng->flag1fac = 1;
    }
    eng = FIELD(Engine*, 0x20);
    uint32_t stream = FIELD(uint32_t, 0x89e0);
    if (stream != eng->stream1fb0 || eng->stride1fc0 != 0x20) {
        eng->stream1fb0 = stream;
        eng->stride1fc0 = 0x20;
        eng->device->SetStreamSource(0, (IDirect3DVertexBuffer8*)stream, 0x20);
    }
    SetTexture0(FIELD(Engine*, 0x20), FIELD(uint32_t*, 0x28)[GP4_GLOBAL(int, 0x00a97bfc)]);
    eng = FIELD(Engine*, 0x20);
    if (eng->device->LightEnable(0, 1) >= 0)
        eng->light534 = 1;
    RenderState(self, 0x89, 1);
    RenderState(self, 0x8d, 1);
    RenderState(self, 0x91, 1);
    RenderState(self, 0x93, 0);
    RenderState(self, 0x92, 0);
    RenderState(self, 0x94, 0);
    eng = FIELD(Engine*, 0x20);
    if ((eng->flag1f9d & 0x80) || eng->value1f80 != 0) {
        eng->value1f80 = 0;
        eng->flag1f9d = 1;
        eng->flag1fa4 = 1;
    }
    StageState(self, 1, 1, 1);
    StageState(self, 1, 4, 1);
    StageState(self, 0, 0xb, 0);
    StageState(self, 0, 2, 2);
    StageState(self, 0, 1, 4);
    StageState(self, 0, 3, 0);
    StageState(self, 0, 5, 2);
    StageState(self, 0, 4, 2);
    StageState(self, 0, 6, 0);
    RenderState(self, 0x18, 0x80);
    RenderState(self, 0x19, 7);
    RenderState(self, 0x13, 2);
    RenderState(self, 0x14, 1);
    RenderState(self, 0x2f, 0);
    StageState(self, 0, 0x18, 0);
    StageState(self, 0, 0xd, 1);
    StageState(self, 0, 0xe, 1);
    RenderState(self, 0x80, 0);
    SetTexture0(FIELD(Engine*, 0x20), FIELD(uint32_t*, 0x28)[0]);

    for (int layer = 2; layer < FIELD(int, 4); layer++) {
        if (layer == 9 || layer == 10)
            continue;
        if (!blend) {
            if (layer == 2) {
                RenderState(self, 0x1b, 1);
                RenderState(self, 0xf, 1);
                blend = 1;
            }
        } else if (layer != 2) {
            RenderState(self, 0x1b, 0);
            RenderState(self, 0xf, 0);
            blend = 0;
        }
        uint32_t base = FIELD(uint32_t*, 0x89d0)[layer];
        eng = FIELD(Engine*, 0x20);
        uint32_t indices = FIELD(uint32_t, 0x89e4);
        if (eng->indices1fd0 != indices || base != eng->base1fd4) {
            eng->indices1fd0 = indices;
            eng->base1fd4 = base;
            eng->device->SetIndices((IDirect3DIndexBuffer8*)indices, base);
        }
        for (int i = 0; i < GP4_ARRAY(int, 0x006641f0)[layer]; i++) {
            int n = GP4_ARRAY(int, 0x00664224)[layer] + i;
            Entry* entry = (Entry*)(self + 0x26b0 + n * 0x48);
            if (entry->Flag00 && entry->Flag01 && entry->Flag03) {
                eng = FIELD(Engine*, 0x20);
                IDirect3DDevice8* device = eng->device;
                eng->world2018 = entry->matrix;
                device->SetTransform(0x100,(const D3DMATRIX*)&entry->matrix);
                uint32_t primitives = FIELD(uint32_t*, 0x896c)[layer];
                eng = FIELD(Engine*, 0x20);
                slot = FIELD(uint32_t*, 0x89d4)[layer];
                uint32_t vertices = FIELD(uint32_t*, 0x8968)[layer];
                gp4::thiscall_<0x0044d440, int>(eng);
                if (eng->device->DrawIndexedPrimitive(4,0, vertices, slot, primitives) != 0)
                    return (int)0x80004005;
            }
        }
    }

    for (int pass = 0; pass < 4; pass++) {
        for (int i = 0; i < GP4_ARRAY(int, 0x006641f0)[GP4_ARRAY(signed char, 0x006644b0)[pass]]; i++) {
            int layer = GP4_ARRAY(signed char, 0x006644b0)[pass];
            int n = GP4_ARRAY(int, 0x00664224)[layer] + i;
            Entry* entry = (Entry*)(self + 0x26b0 + n * 0x48);
            if (entry->Flag00 && entry->Flag01 && entry->Flag03) {
                int type = FIELD(int, 0x1c);
                int colour = GP4_ARRAY(int, 0x006644b4)[pass];
                *(uint8_t*)&slot = 0;
                int per = GP4_ARRAY(uint8_t, 0x00664258)[type * 13 + layer];
                int group = i / per;
                int rest = i % per;
                int car = *(int*)(*(uint8_t**)(GP4_GLOBAL(uint8_t*, 0x00a539c0) + 0x44) + group * 0x88 + 0x28);
                if (pass < 2) {
                    if (rest >= 2) {
                        if (pass == 0)
                            colour = GP4_GLOBAL(int, 0x006644c4);
                        else
                            colour = GP4_GLOBAL(int, 0x006644c8);
                    }
                } else if (pass == 2) {
                    int other = GP4_GLOBAL(signed char, 0x006644b2);
                    rest = i % (int)GP4_ARRAY(uint8_t, 0x00664258)[other + type * 13];
                    if (rest == 0)
                        *(uint8_t*)&slot = 1;
                } else if (rest == 1) {
                    *(uint8_t*)&slot = 1;
                }
                uint32_t track = GP4_ARRAY(uint8_t, 0x00664480)[GP4_GLOBAL(int, 0x007ad894)];
                gp4::thiscall_<0x00489620, int>(GP4_ARRAY(void*, 0x00a51fd8)[car], colour, entry->matrix, slot, track);
            }
        }
    }
    return 0;
}
GP4_IMPL(0x004ed680, FUN_004ed680, "thiscall(ptr[0x8a00]:{4:i32[2..12],0x1c:i32{=0,1}, 0x20:ptr[0x2100]:{8:ptr[16]:com=IDirect3DDevice8, 0x1f7c:u32{=0,5,6}, 0x1f80:u32{=0,1}, 0x1f9c:u8{=0,1,0x80}, 0x1f9d:u8{=0,1,0x80}, 0x1fac:u8{=0,0x80}, 0x1fb0:u32{=0,7}, 0x1fc0:u32{=0,0x20}, 0x1fd0:u32{=0,9}, 0x1fd4:u32{=0,1}}, 0x28:ptr[0x20]:u32{=0,5,6}, 0x26b0*16/72:u8{=1,1,1,0}, 0x26b1*16/72:u8{=1,1,1,0}, 0x26b3*16/72:u8{=1,1,1,0}, 0x26b8*16/72:u32, 0x26f4*16/72:u32, 0x8968:ptr[0x40]:u32[0..100], 0x896c:ptr[0x40]:u32[0..100], 0x89d0:ptr[0x40]:u32{=0,1}, 0x89d4:ptr[0x40]:u32[0..100], 0x89e0:u32{=0,7}, 0x89e4:u32{=0,9}}) -> i32; gfields={0x006641f0*13/4:u32[0..4], 0x00664224*13/4:u32[0..8], 0x00664258*26/1:u8{=1,2,3}, 0x006644b0*4/1:u8[0..5], 0x006644b4*4/4:u32{=0x19}, 0x006644c4:u32{=0x19}, 0x006644c8:u32{=0x19},0x00a4dc28:ptr[0x2100]:{8:ptr[16]:com=IDirect3DDevice8},0x00664480*17/1:u8{=1},0x007ad894:u32[0..16], 0x00a97bfc:u32[0..3], 0x00a539c0:ptr[0x80]:{0x44:ptr[0x500]:{0x28*8/0x88:u32[0..21]}}, 0x00a51fd8*22/4:ptr[0x5200]:{0xd4:u32{=0}, 0x168*25/0x2a0:u32{=0x19}, 0x16c*25/0x2a0:u32{=0x19}, 0x170*25/0x2a0:u32{=0x19}, 0x4320:u32{=0xffffffff}}}")
