#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)
#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)
#define DAT_005f0570 GP4_GLOBAL(float, 0x005f0570)
#define DAT_005f065c GP4_GLOBAL(float, 0x005f065c)
#define DAT_005f06ac GP4_GLOBAL(float, 0x005f06ac)
#define DAT_005f06d8 GP4_GLOBAL(float, 0x005f06d8)
#define DAT_005f06dc GP4_GLOBAL(float, 0x005f06dc)
#define DAT_005f06e0 GP4_GLOBAL(float, 0x005f06e0)
#define DAT_005f06e4 GP4_GLOBAL(float, 0x005f06e4)
#define DAT_005f06e8 GP4_GLOBAL(float, 0x005f06e8)
#define DAT_009fb548 GP4_GLOBAL(float, 0x009fb548)
#define DAT_009fb54c GP4_GLOBAL(float, 0x009fb54c)
#define DAT_009fb550 GP4_GLOBAL(float, 0x009fb550)
#define DAT_009fb554 GP4_GLOBAL(float, 0x009fb554)
#define DAT_009fb558 GP4_GLOBAL(int32_t, 0x009fb558)

#pragma pack(push, 1)
struct Node_00464270 {
    uint32_t colour;                 // 0x00
    float maximum;                   // 0x04
    float mark0;                     // 0x08
    float mark1;                     // 0x0c
    uint8_t Unknown10[8];
    float mark2;                     // 0x18
    float value;                     // 0x1c
    uint32_t changed;                // 0x20
    Node_00464270* next;             // 0x24
};
struct Renderer_00464270 {
    uint8_t Unknown00[4];
    void* pool;                      // 0x04
    IDirect3DDevice8* device;        // 0x08
    uint8_t Unknown0c[0x1f70];
    int32_t field1f7c;               // 0x1f7c
    uint8_t Unknown1f80[0x1c];
    int8_t field1f9c;                // 0x1f9c
    uint8_t Unknown1f9d[7];
    uint8_t field1fa4;               // 0x1fa4
    uint8_t Unknown1fa5[3];
    void* material;                  // 0x1fa8
    int8_t materialDirty;            // 0x1fac
    uint8_t Unknown1fad[3];
    IDirect3DVertexBuffer8* stream;  // 0x1fb0
    uint8_t Unknown1fb4[0xc];
    int32_t stride;                  // 0x1fc0
    uint8_t Unknown1fc4[0x4f4];
    uint8_t inScene;                 // 0x24b8
};
struct Gauge_00464270 {
    Node_00464270* head;             // 0x00
    uint32_t colour;                 // 0x04
    IDirect3DVertexBuffer8* buffer;  // 0x08
    Renderer_00464270* renderer;     // 0x0c
};
#pragma pack(pop)

static __forceinline void Rect_00464270(float*& out, float x0, float x1, float y0, float y1, uint32_t colour) {
    out = gp4::cdecl_<0x00464190, float*>(out, x0, x1, y0, y1, colour);
}

static __forceinline void Line_00464270(float*& out, gp4::x87::Ext v, float y0, float y1, uint32_t colour) {
    using namespace gp4::x87;
    float lo = narrow_f32(v - ext_f32(DAT_005f0428));
    float hi = narrow_f32(v + ext_f32(DAT_005f0428));
    Rect_00464270(out, lo, hi, y0, y1, colour);
}

// FUNCTION: GP4 0x00464270
void __fastcall FUN_00464270(Gauge_00464270* self, void* /*edx*/, float x, float y, float width, float height,
                             Renderer_00464270* renderer) {
    using namespace gp4::x87;
    bool moved = false;
    bool reset = false;
    if (DAT_009fb548 != x || DAT_009fb54c != y || DAT_009fb550 != width || DAT_009fb554 != height) {
        DAT_009fb548 = x;
        DAT_009fb54c = y;
        DAT_009fb550 = width;
        DAT_009fb554 = height;
        moved = true;
    }
    int32_t count = 0;
    for (Node_00464270* n = self->head; n; n = n->next) {
        if (n->changed) {
            n->changed = 0;
            reset = true;
        }
        count++;
    }
    if (count != DAT_009fb558) {
        DAT_009fb558 = count;
        if (self->buffer) {
            gp4::thiscall_<0x0044f350, void>(renderer->pool, &self->buffer);
            self->buffer = 0;
        }
    }
    if (!self->buffer) {
        self->renderer = renderer;
        gp4::thiscall_<0x0044f0a0, int>(renderer->pool, count * 0x1e0 + 0x528, 0x208, 0, 0, &self->buffer,
                                        GP4_ARRAY(const char, 0x0063f614));
        moved = true;
        if (!self->buffer) {
            return;
        }
    }
    uint32_t savedState89;
    uint32_t savedState1c[1];
    gp4::thiscall_<0x0044d3b0, int>(renderer, 0x89, &savedState89);
    gp4::thiscall_<0x0044d3b0, int>(renderer, 0x1c, &savedState1c[0]);
    gp4::thiscall_<0x0044d290, int>(renderer, 0x89, 0);
    gp4::thiscall_<0x0044d290, int>(renderer, 0x1c, 0);
    gp4::thiscall_<0x0044d290, int>(renderer, 7, 0);
    IDirect3DVertexBuffer8* vb = self->buffer;
    if (vb != renderer->stream || renderer->stride != 0x14) {
        renderer->stream = vb;
        renderer->stride = 0x14;
        renderer->device->SetStreamSource(0, vb, 0x14);
    }
    renderer->device->SetVertexShader(0x44);
    gp4::thiscall_<0x0044d290, int>(renderer, 0x8d, 1);
    gp4::thiscall_<0x0044d290, int>(renderer, 0x91, 1);
    gp4::thiscall_<0x0044d290, int>(renderer, 0x93, 0);
    gp4::thiscall_<0x0044d290, int>(renderer, 0x92, 0);
    gp4::thiscall_<0x0044d290, int>(renderer, 0x94, 0);
    if (renderer->field1f9c < 0 || renderer->field1f7c != 0) {
        renderer->field1f7c = 0;
        renderer->field1f9c = 1;
        renderer->field1fa4 = 1;
    }
    gp4::thiscall_<0x0044d310, int>(renderer, 0, 2, 0);
    gp4::thiscall_<0x0044d310, int>(renderer, 0, 1, 2);
    gp4::thiscall_<0x0044d310, int>(renderer, 0, 5, 0);
    gp4::thiscall_<0x0044d310, int>(renderer, 0, 4, 1);
    gp4::thiscall_<0x0044d310, int>(renderer, 1, 1, 1);
    gp4::thiscall_<0x0044d310, int>(renderer, 1, 4, 1);
    gp4::thiscall_<0x0044d290, int>(renderer, 0xf, 0);
    gp4::thiscall_<0x0044d290, int>(renderer, 0x1b, 0);
    gp4::thiscall_<0x0044d290, int>(renderer, 0x1d, 0);

    // D3DMATERIAL8 (white diffuse and ambient)
    GP4_GLOBAL(float, 0x009fb504) = 1.0f;
    GP4_GLOBAL(float, 0x009fb500) = 1.0f;
    GP4_GLOBAL(float, 0x009fb4fc) = 1.0f;
    GP4_GLOBAL(float, 0x009fb4f8) = 1.0f;
    GP4_GLOBAL(float, 0x009fb514) = 1.0f;
    GP4_GLOBAL(float, 0x009fb510) = 1.0f;
    GP4_GLOBAL(float, 0x009fb50c) = 1.0f;
    GP4_GLOBAL(float, 0x009fb508) = 1.0f;
    GP4_GLOBAL(float, 0x009fb524) = 0.0f;
    GP4_GLOBAL(float, 0x009fb520) = 0.0f;
    GP4_GLOBAL(float, 0x009fb51c) = 0.0f;
    GP4_GLOBAL(float, 0x009fb518) = 0.0f;
    GP4_GLOBAL(float, 0x009fb534) = 0.0f;
    GP4_GLOBAL(float, 0x009fb530) = 0.0f;
    GP4_GLOBAL(float, 0x009fb52c) = 0.0f;
    GP4_GLOBAL(float, 0x009fb528) = 0.0f;
    GP4_GLOBAL(float, 0x009fb538) = 0.0f;
    void* material = &GP4_GLOBAL(float, 0x009fb4f8);
    if (renderer->materialDirty < 0 || renderer->material != material) {
        renderer->material = material;
        renderer->materialDirty = 1;
    }

    float top = y - DAT_005f065c;
    bool began = false;
    if (!renderer->inScene) {
        gp4::thiscall_<0x0044ad60, int>(renderer, 1);
        began = true;
    }

    if (moved || reset) {
        float* out;
        self->buffer->Lock(0, 0, (uint8_t**)&out, 0x2000);
        for (Node_00464270* n = self->head; n; n = n->next) {
            if (n->maximum > DAT_005f0420) {
                float left = x + DAT_005f065c;
                float right = width / n->maximum * n->value + left;
                float low = top - height;
                Rect_00464270(out, left, right, low, top, n->colour);

                Ext v = ext_f32(width) / ext_f32(n->maximum) * ext_f32(n->mark0) + ext_f32(left);
                float x0 = narrow_f32(v - ext_f32(DAT_005f0428));
                float top2 = top + DAT_005f0428;
                float low2 = low + DAT_005f0428;
                float x1 = narrow_f32(v + ext_f32(DAT_005f0428));
                Rect_00464270(out, x0, x1, low2, top2, self->colour);

                v = ext_f32(width) / ext_f32(n->maximum) * ext_f32(n->mark1) + ext_f32(left);
                Line_00464270(out, v, low2, top2, self->colour);

                v = ext_f32(width) / ext_f32(n->maximum) * ext_f32(n->mark2) + ext_f32(left);
                Line_00464270(out, v, low2, top2, self->colour);

                top = narrow_f32(ext_f32(top) - (ext_f32(height) + ext_f32(DAT_005f06ac)));
            }
        }

        float y0 = y + DAT_005f06e8;
        float bottom = top - DAT_005f06ac;
        Rect_00464270(out, x, x + DAT_005f06ac, bottom, y0, self->colour);

        float edge = narrow_f32(ext_f32(width) + ext_f32(DAT_005f06e4) + ext_f32(x));
        Rect_00464270(out, edge, edge + DAT_005f06ac, bottom, y0, self->colour);
        Rect_00464270(out, x, edge, bottom, top, self->colour);
        Rect_00464270(out, x, edge, y - DAT_005f06ac, y, self->colour);

        Ext g = ext_f32(width) * ext_f32(DAT_005f06e0);
        float tick = narrow_f32(g);
        Ext v = g + ext_f32(DAT_005f065c) + ext_f32(x);
        float yTick = y + DAT_005f06ac;
        Line_00464270(out, v, y, yTick, self->colour);

        v = ext_f32(tick) + ext_f32(tick) + ext_f32(DAT_005f065c) + ext_f32(x);
        float yMid = y + DAT_005f065c;
        Line_00464270(out, v, y, yMid, self->colour);

        v = ext_f32(tick) * ext_f32(DAT_005f0570) + ext_f32(DAT_005f065c) + ext_f32(x);
        Line_00464270(out, v, y, yTick, self->colour);

        v = ext_f32(tick) * ext_f32(DAT_005f065c) + ext_f32(DAT_005f065c) + ext_f32(x);
        float yLong = y + DAT_005f06e4;
        Line_00464270(out, v, y, yLong, self->colour);

        v = ext_f32(tick) * ext_f32(DAT_005f06dc) + ext_f32(DAT_005f065c) + ext_f32(x);
        Line_00464270(out, v, y, yTick, self->colour);

        v = ext_f32(tick) * ext_f32(DAT_005f06e8) + ext_f32(DAT_005f065c) + ext_f32(x);
        Line_00464270(out, v, y, yMid, self->colour);

        v = ext_f32(tick) * ext_f32(DAT_005f06d8) + ext_f32(DAT_005f065c) + ext_f32(x);
        Line_00464270(out, v, y, yTick, self->colour);

        self->buffer->Unlock();
    }

    gp4::thiscall_<0x0044d440, void>(renderer);
    renderer->device->DrawPrimitive(4,0, count * 8 + 0x16);
    if (began) {
        gp4::thiscall_<0x0044c4c0, int>(renderer, 1);
    }
    gp4::thiscall_<0x0044d290, int>(renderer, 7, 1);
    gp4::thiscall_<0x0044d290, int>(renderer, 0x89, savedState89);
    gp4::thiscall_<0x0044d290, int>(renderer, 0x1c, savedState1c[0]);
}
GP4_IMPL(0x00464270, FUN_00464270, "thiscall(ptr[0x10]:{0:nptr[0x28]:{0:u32, 4:f32{=0.0,1.0,100.0}, 8:f32{=1.0,30.5}, 0xc:f32{=2.0,7.3}, 0x18:f32{=3.0,9.1}, 0x1c:f32{=0.5,55.7}, 0x20:u32{=0,1}, 0x24:nptr[0x28]:{4:f32{=0.0,3.0}, 0x1c:f32{=1.5}, 0x20:u32{=0,1}}}, 4:u32, 8:nptr[16]:com=IDirect3DVertexBuffer8}, f32{=10.0,20.3}, f32{=200.0,301.7}, f32{=200.0,99.9}, f32{=10.0,12.7}, ptr[0x24c0]:{4:ptr[0xba0]:{4:ptr[0x10]:{8:ptr[16]:com=IDirect3DDevice8}, 0xb80:u32{=1},0xb90:ptr[0x40]:{0:u32{=0}}, 0xb98:u32{=0xffffffff}}, 8:ptr[16]:com=IDirect3DDevice8, 0x34*256/4:u32{=0,1}, 0x674*256/8:u32{=0,1}, 0xe78*256/4:u32{=0,1}, 0x1778*256/8:u32{=0,1}, 0x434*256/1:i8[-1..1], 0x1278*256/1:i8[-1..1], 0x1f7c:u32{=0,1}, 0x1f9c:u8{=0,1,0xff}, 0x1fa4:u8[0..1], 0x1fac:u8{=0,1,0xff}, 0x1fc0:u32{=0x14,0}, 0x1fa8:u32{=0x009fb4f8,0},0xe74:u8[0..6], 0x1f78:u8[0..6], 0x177c*256/8:u8[0..7], 0x177d*256/8:u8[0..31], 0x24b8:u8{=0,1}}) -> void; comfail=off; gfields={0x009fb548:f32{=10.0,20.3}, 0x009fb54c:f32{=200.0,301.7}, 0x009fb550:f32{=200.0,99.9}, 0x009fb554:f32{=10.0,12.7}, 0x009fb558:u32{=0,1,2}}")
