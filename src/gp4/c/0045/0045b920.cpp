#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

using gp4::x87::Ext;
using gp4::x87::ext_f32;
using gp4::x87::ext_i32;
using gp4::x87::ext_i64;
using gp4::x87::narrow_f32;

#pragma pack(push, 1)
struct Rec_0045b920 {                       // one 0x4c-byte record of the record table
    uint8_t  Pad00[0x18];
    uint32_t Field18;                       // +0x18 divisor for the x range (unsigned)
    uint32_t Field1c;                       // +0x1c divisor for the y range (unsigned)
    uint8_t  Pad20[0x2c];
};
struct Table_0045b920 {                     // object at *(*params) + 4
    uint8_t  Pad00[0x24];
    Rec_0045b920* Records24;                // +0x24 base of the 0x4c-stride record array
};
struct Root_0045b920 {                      // object at *params
    uint8_t  Pad00[4];
    Table_0045b920* Table04;                // +0x04
};
struct SpriteFill_0045b920 {
    Root_0045b920* Root00;                  // +0x00 chain to the record table
    int32_t  Index04;                       // +0x04 record index, -1 selects a null record
    int32_t  Pad08;
    IDirect3DVertexBuffer8* Buffer0c;       // +0x0c locked, filled with 6 vertices, unlocked
    int32_t  Left10, Top14, Right18, Bottom1c; // +0x10 quad corners, converted with FILD
    uint32_t Color20;                       // +0x20 raw dword (diffuse), copied verbatim
    uint8_t  Pad24, Pad25;
    uint8_t  Flag26;                        // +0x26 != 0: uv triplet transformed by DAT_005f0420
    uint8_t  Flag27;                        // +0x27 == 0: uvs normalised against the record
    float    F28, F2c;                      // +0x28/+0x2c uv pair 0
    uint8_t  Pad30[8];
    float    F38, F3c;                      // +0x38/+0x3c uv pair 1
    uint8_t  Pad40[8];
    float    F48, F4c;                      // +0x48/+0x4c uv pair 2
};
#pragma pack(pop)

// Locks Buffer0c and writes six {x, y, 1.0, 1.0, color, u, v} vertices (two triangles of a
// quad). Corner x/y come from the +0x10 int rect minus DAT_005f0424; x stays on the x87
// stack at full precision, y is stored through float temporaries. u/v default to
// DAT_005f0420, are replaced by the +0x28..+0x4c transform when Flag26 is set, then by
// record-normalised values when Flag27 is clear.
// FUNCTION: GP4 0x0045b920
void __cdecl RenderQuad_WriteSpriteVertices(SpriteFill_0045b920* p) {
    IDirect3DVertexBuffer8* vb = p->Buffer0c;
    if (vb == 0)
        return;
    SpriteFill_0045b920* s = p;
    vb->Lock(0, 0, reinterpret_cast<uint8_t**>(&p), 0x2000);   // out-pointer lands in the arg slot

    const float d420 = GP4_GLOBAL(float, 0x005f0420);
    const float d424 = GP4_GLOBAL(float, 0x005f0424);
    const float d428 = GP4_GLOBAL(float, 0x005f0428);

    Ext x0 = ext_i32(s->Left10) - ext_f32(d424);
    const float y0 = narrow_f32(ext_i32(s->Top14) - ext_f32(d424));
    Ext x1 = ext_i32(s->Right18) - ext_f32(d424);
    const float y1 = narrow_f32(ext_i32(s->Bottom1c) - ext_f32(d424));

    float f12 = 0.0f, f13 = 1.0f, f14 = 1.0f, f15 = 1.0f, fLast = 1.0f;
    Ext e7 = ext_f32(d420), e8 = ext_f32(d420), e9 = ext_f32(d420);
    const uint32_t color = s->Color20;

    if (s->Flag26 != 0) {
        const Ext sc = ext_f32(d420);
        const Ext a = ext_f32(s->F28), b = ext_f32(s->F2c);
        const Ext c = ext_f32(s->F38), d = ext_f32(s->F3c);
        const Ext e = ext_f32(s->F48), f = ext_f32(s->F4c);
        e8 = ext_f32(narrow_f32((d + b) * sc + f));
        e9 = ext_f32(narrow_f32((c + a) * sc + e));
        e7 = (d * sc + f) + b;
        f14 = narrow_f32((c * sc + e) + a);
        fLast = narrow_f32((f + d) + b);
        f15 = narrow_f32((e + c) + a);
        f13 = narrow_f32((b * sc + f) + d);
        f12 = narrow_f32((e + c) + (a * sc));
    }
    if (s->Flag27 == 0) {
        const Rec_0045b920* rec = 0;
        if (s->Index04 != -1)
            rec = s->Root00->Table04->Records24 + s->Index04;
        const Ext h = ext_i64(static_cast<int64_t>(rec->Field1c));
        const Ext vv = (ext_i32(s->Bottom1c - s->Top14) / h) / h;
        f13 = narrow_f32(ext_f32(d428) - vv);
        const Ext w = ext_i64(static_cast<int64_t>(rec->Field18));
        const Ext uu = (ext_i32(s->Right18 - s->Left10) / w) / w;
        const float uf = narrow_f32(uu);
        f15 = narrow_f32(ext_f32(d428) - ext_f32(uf));
        fLast = f13;
        e7 = vv;
        e8 = vv;
        e9 = ext_f32(uf);
        f12 = uf;
    }

    float* v = reinterpret_cast<float*>(p);   // p now holds the locked buffer pointer
    uint32_t* vi = reinterpret_cast<uint32_t*>(p);
    v[0] = narrow_f32(x0);  v[1] = y0;  v[2] = 1.0f; v[3] = 1.0f; vi[4] = color;
    v[5] = narrow_f32(e9);  v[6] = narrow_f32(e8);
    v[7] = narrow_f32(x1);  v[8] = y0;  v[9] = 1.0f; v[10] = 1.0f; vi[11] = color;
    v[12] = f14;            v[13] = narrow_f32(e7);
    v[14] = narrow_f32(x0); v[15] = y1; v[16] = 1.0f; v[17] = 1.0f; vi[18] = color;
    v[19] = f12;            v[20] = f13;
    v[21] = narrow_f32(x1); v[22] = y0; v[23] = 1.0f; v[24] = 1.0f; vi[25] = color;
    v[26] = f14;            v[27] = narrow_f32(e7);
    v[28] = narrow_f32(x1); v[29] = y1; v[30] = 1.0f; v[31] = 1.0f; vi[32] = color;
    v[33] = f15;            v[34] = fLast;
    v[35] = narrow_f32(x0); v[36] = y1; v[37] = 1.0f; v[38] = 1.0f; vi[39] = color;
    v[40] = f12;            v[41] = f13;
    vb->Unlock();
}
GP4_IMPL(0x0045b920, RenderQuad_WriteSpriteVertices,
    "cdecl(ptr[0x54]:{0:ptr[8]:{4:ptr[0x28]:{0x24:ptr[0x130]:{0x18*4/0x4c:u32{16,64,256,1024},0x1c*4/0x4c:u32{16,64,256,1024}}}},4:i32{=0,1,2,3},0xc:nptr[0xb0]:com=IDirect3DVertexBuffer8,0x10*4/4:i32[-200..800],0x20:u32,0x26:u8{0,1},0x27:u8{0,1},0x28*3/0x10:f32[-8.0..8.0],0x2c*3/0x10:f32[-8.0..8.0]}) -> void; comfail=off")
