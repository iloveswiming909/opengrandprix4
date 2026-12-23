// CGP4Font::DrawText - the immediate-mode text renderer: queues the render and
// texture-stage state set, optionally draws a single-quad background box, then
// streams a 6-vertex quad per glyph (plus a 1-texel-offset color-0 shadow quad
// when Shadow47e) into the dynamic VB, flushing through DrawPrimitive whenever
// the pending primitive count overflows. Returns 0x80004005 when Dev is null.
// The "CGP4Font::DrawText() - character > 256" debug string confirms the name.
// FUNCTION: GP4 0x00473b20
#include <gp4/gp4.h>
#include <gp4/d3d8.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005f04b8.h>

#define DAT_005f0424 GP4_GLOBAL(float, 0x005f0424)
#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)
#define DAT_005f06e4 GP4_GLOBAL(float, 0x005f06e4)
#define DAT_005f07d8 GP4_GLOBAL(float, 0x005f07d8)
#define DAT_009fa9e0 GP4_GLOBAL(uint32_t, 0x009fa9e0)
#define DAT_00a4a260 GP4_GLOBAL(D3DMATERIAL8, 0x00a4a260)

typedef void(__stdcall* OutputDebugStringA_t)(const char*);

using gp4::x87::Ext;
using gp4::x87::ext_f32;
using gp4::x87::ext_i32;
using gp4::x87::ext_i64;
using gp4::x87::narrow_f32;

#pragma pack(push, 1)
struct GlyphRec_00473b20 {
    uint8_t  Charset00;   // selects Textures[charset]
    uint8_t  Pad01[3];
    float    L04;
    float    B08;
    float    R0c;
    float    T10;
};
struct FontVert_00473b20 {
    float    X00;
    float    Y04;
    float    Z08;
    float    Rhw0c;
    uint32_t Color10;
    float    U14;
    float    V18;
};
struct CGP4Font_00473b20 {
    uint32_t Textures[4];               // +0x00 per-charset texture handle
    uint8_t  Unknown10[0x14];
    float    ScaleY24;                  // +0x24
    float    ScaleX28;                  // +0x28
    uint8_t  Unknown2c[4];
    int32_t  PrimCount30;               // +0x30 primitives pending in the VB batch
    uint8_t  Unknown34[0x34];
    GlyphRec_00473b20* Glyphs68[0x100]; // +0x68 glyph record per character
    int32_t  Last468;                   // +0x468
    uint8_t  Unknown46c[4];
    IDirect3DVertexBuffer8* VB;         // +0x470
    Class_005f04b8* Dev;                // +0x474 the device state cache
    uint8_t  Unknown478[4];
    uint8_t  CenterX47c;                // +0x47c centers the string on x
    uint8_t  Flag47d;                   // +0x47d swaps render states 0x13/0x14
    uint8_t  Shadow47e;                 // +0x47e emits the offset color-0 quad
    uint8_t  Unknown47f;
    uint32_t TextColor480;              // +0x480 glyph quad color
    uint32_t BoxColor484;               // +0x484 box color (top byte forced to 0)
    uint8_t  Alpha488;                  // +0x488 becomes the box quad's alpha
    uint8_t  DrawBox489;                // +0x489 draws the background box
};
#pragma pack(pop)

// Every GP4 callee goes through one rolling register file so the incidental
// eax/edx the original leaves at each call site match what the regs callees
// (0x44d310, 0x44d440) actually consume.
static void Call1(gp4::Regs& c, uint32_t a, uint32_t x) {
    gp4::call_regs_stdcall<1>(a, c, {x});
}
static void Call2(gp4::Regs& c, uint32_t a, uint32_t x, uint32_t y) {
    gp4::call_regs_stdcall<2>(a, c, {x, y});
}
static void Call3(gp4::Regs& c, uint32_t a, uint32_t x, uint32_t y, uint32_t z) {
    gp4::call_regs_stdcall<3>(a, c, {x, y, z});
}

// The original's fild qword idiom: a dword plus a zeroed high dword, i.e. the
// unsigned 32-bit value loaded as int64.
static Ext u32_ext(uint32_t v) { return ext_i64((int64_t)(uint64_t)v); }

// One 0x1c vertex {x, y, 0, 1.0f, color, u, v} into the locked VB.
static void EmitVert(uint8_t*& p, float x, float y, uint32_t col, float u, float v) {
    FontVert_00473b20* q = reinterpret_cast<FontVert_00473b20*>(p);
    q->X00 = x;
    q->Y04 = y;
    q->Z08 = 0.0f;
    q->Rhw0c = 1.0f;
    q->Color10 = col;
    q->U14 = u;
    q->V18 = v;
    p += 0x1c;
}

void __cdecl CGP4Font_DrawTextWide(gp4::Regs* r) {
    CGP4Font_00473b20* self = reinterpret_cast<CGP4Font_00473b20*>(r->ecx);
    const float x = GP4_REGS_ARG(0, float);
    const float y = GP4_REGS_ARG(1, float);
    const uint16_t* text = GP4_REGS_ARG(2, const uint16_t*);
    const uint32_t flags = GP4_REGS_ARG(3, uint32_t);
    Class_005f04b8* dev = self->Dev;
    const uint32_t devp = reinterpret_cast<uint32_t>(dev);
    IDirect3DVertexBuffer8* vb = self->VB;
    gp4::Regs c = *r;
    const uint8_t forceFlush = self->Last468 > 1;  // [esp+0x2f]/[esp+0x33] flag

    if (self->Last468 <= 1 &&
        (dev->textureFlags_1f9c[0] < 0 ||
         reinterpret_cast<uint32_t>(dev->stageTexture_1f7c[0]) != self->Textures[0])) {
        dev->stageTexture_1f7c[0] =
            reinterpret_cast<IDirect3DBaseTexture8*>(self->Textures[0]);
        dev->textureFlags_1f9c[0] = 1;
        dev->texturesDirty_1fa4 = 1;
    }
    if (dev == 0) {
        r->ecx = devp;
        r->eax = 0x80004005;
        return;
    }

    uint32_t saved89[2], saved11[2], saved10[2]; // callee outs are 8 bytes; restores read [1]
    c.ecx = devp;
    Call2(c, 0x0044d3b0, 0x89, reinterpret_cast<uint32_t>(saved89));
    c.ecx = devp;
    Call2(c, 0x0044d290, 0x1d, 0);
    c.eax = static_cast<uint32_t>(dev->device_008->SetVertexShader(0x144));
    if (reinterpret_cast<uint32_t>(vb) != dev->field_1fb0[0] ||
        dev->field_1fc0[0] != 0x1c) {
        dev->field_1fb0[0] = reinterpret_cast<uint32_t>(vb);
        dev->field_1fc0[0] = 0x1c;
        c.eax = static_cast<uint32_t>(dev->device_008->SetStreamSource(0, vb, 0x1c));
    }
    c.ecx = devp; Call2(c, 0x0044d290, 0x1b, 1);
    c.ecx = devp; Call2(c, 0x0044d290, 0xf, 1);
    c.ecx = devp; Call2(c, 0x0044d290, 0x18, 8);
    c.ecx = devp; Call2(c, 0x0044d290, 0x19, 7);
    c.ecx = devp; Call2(c, 0x0044d290, 7, 0);
    c.ecx = devp; Call2(c, 0x0044d290, 0x8d, 1);
    c.ecx = devp; Call3(c, 0x0044d310, 0, 0xb, 0);
    c.ecx = devp; Call2(c, 0x0044d290, 0x89, 0);
    if (DAT_009fa9e0 == 1) {
        c.ecx = devp; Call3(c, 0x0044d310, 0, 1, 2);
        c.ecx = devp; Call3(c, 0x0044d310, 0, 2, 0);
        c.ecx = devp; Call3(c, 0x0044d310, 0, 3, 2);
    } else {
        c.ecx = devp; Call3(c, 0x0044d310, 0, 2, 2);
        c.ecx = devp; Call3(c, 0x0044d310, 0, 1, 2);
        c.ecx = devp; Call3(c, 0x0044d310, 0, 3, 0);
    }
    c.ecx = devp; Call2(c, 0x0044d290, 0x91, 1);
    c.ecx = devp; Call3(c, 0x0044d310, 1, 1, 1);
    c.ecx = devp; Call3(c, 0x0044d310, 1, 4, 1);

    if (dev->textureFlags_1f9c[1] < 0 || dev->stageTexture_1f7c[1] != 0) {
        dev->stageTexture_1f7c[1] = 0;
        dev->textureFlags_1f9c[1] = 1;
        dev->texturesDirty_1fa4 = 1;
    }
    float* mat = reinterpret_cast<float*>(&DAT_00a4a260);
    mat[0] = mat[1] = mat[2] = mat[3] = 1.0f;
    mat[4] = mat[5] = mat[6] = mat[7] = 1.0f;
    mat[8] = mat[9] = mat[10] = mat[11] = 0.0f;
    mat[12] = mat[13] = mat[14] = mat[15] = 0.0f;
    mat[16] = 0.0f;
    if (dev->materialDirty_1fac < 0 ||
        reinterpret_cast<uint32_t>(dev->material_1fa8) != 0xa4a260) {
        dev->material_1fa8 = &DAT_00a4a260;
        dev->materialDirty_1fac = 1;
    }

    c.ecx = devp;
    if (self->Flag47d) {
        Call2(c, 0x0044d290, 0x13, 6);
        c.ecx = devp;
        Call2(c, 0x0044d290, 0x14, 5);
    } else {
        Call2(c, 0x0044d290, 0x13, 5);
        c.ecx = devp;
        Call2(c, 0x0044d290, 0x14, 6);
    }
    c.ecx = devp;
    Call3(c, 0x0044d3f0, 0, 0x11, reinterpret_cast<uint32_t>(saved11));
    c.ecx = devp;
    Call3(c, 0x0044d3f0, 0, 0x10, reinterpret_cast<uint32_t>(saved10));
    {
        const uint32_t op = (uint8_t)flags ? 2 : 1;
        c.ecx = devp; Call3(c, 0x0044d310, 0, 0x11, op);
        c.ecx = devp; Call3(c, 0x0044d310, 0, 0x10, op);
    }

    int32_t vp[6];
    c.ecx = devp;
    Call1(c, 0x0044cb00, reinterpret_cast<uint32_t>(vp));

    // cb00 writes the viewport to [esp+0x74] pre-push-ebx (S0+0x68), so after
    // push ebx the reads at [esp+0x78+4i] are vp[i]: vp[0]@[esp+0x78].
    float x0 = narrow_f32(u32_ext(vp[2]) * ext_f32(x) + ext_i32(vp[0]));
    float y0 = narrow_f32(u32_ext(vp[3]) * ext_f32(y) + ext_i32(vp[1]));

    // GetTextExtent leaves its outputs unwritten when the string starts with
    // character 0x100 and no glyph is found. The width slot then still holds the
    // last integer spilled for a fild (viewport y, or viewport width after
    // centering); the height slot is stale caller stack.
    float ew = *reinterpret_cast<const float*>(&vp[1]);
    float eh = 0.0f;

    if (self->CenterX47c) {
        c.ecx = reinterpret_cast<uint32_t>(self);
        Call3(c, 0x00472ee0, reinterpret_cast<uint32_t>(text),
              reinterpret_cast<uint32_t>(&ew), reinterpret_cast<uint32_t>(&eh));
        x0 = narrow_f32(ext_f32(x0) -
                        (ext_f32(ew) / ext_f32(self->ScaleX28)) * u32_ext(vp[2]) *
                            ext_f32(DAT_005f0424));
        ew = *reinterpret_cast<const float*>(&vp[2]);
    }

    uint8_t* wp = 0;
    if (self->DrawBox489) {
        c.ecx = reinterpret_cast<uint32_t>(self);
        Call3(c, 0x00472ee0, reinterpret_cast<uint32_t>(text),
              reinterpret_cast<uint32_t>(&ew), reinterpret_cast<uint32_t>(&eh));
        const Ext ax = ext_f32(DAT_005f0428) / ext_f32(self->ScaleX28);
        const float boxW = narrow_f32(ext_f32(ew) * ax * ext_i32(vp[2]) +
                                      ax * ext_f32(DAT_005f07d8));
        const Ext ay = ext_f32(DAT_005f0428) / ext_f32(self->ScaleY24);
        const float boxH = narrow_f32(ext_f32(eh) * ay * ext_i32(vp[3]) +
                                      ay * ext_f32(DAT_005f07d8));
        c.ecx = devp; Call3(c, 0x0044d310, 0, 4, 3);
        c.ecx = devp; Call3(c, 0x0044d310, 0, 5, 0);
        c.ecx = devp; Call3(c, 0x0044d310, 0, 6, 0);
        reinterpret_cast<uint8_t*>(&self->BoxColor484)[3] = 0;
        const uint32_t argb =
            (static_cast<uint32_t>(self->Alpha488) << 24) | self->BoxColor484;
        c.eax = static_cast<uint32_t>(
            vb->Lock(0, 0, &wp, 0x2000));
        const Ext bx0 = u32_ext(vp[0]) + ext_f32(x0) -
                        ext_f32(DAT_005f06e4) / ext_f32(self->ScaleX28);
        const Ext by0 = u32_ext(vp[1]) + ext_f32(y0) -
                        ext_f32(DAT_005f06e4) / ext_f32(self->ScaleY24);
        const float fbx0 = narrow_f32(bx0);
        const float fby0 = narrow_f32(by0);
        const float fbx1 = narrow_f32(bx0 + ext_f32(boxW));
        const float fby1 = narrow_f32(ext_f32(boxH) + by0);
        EmitVert(wp, fbx0, fby1, argb, 0.0f, 0.0f);
        EmitVert(wp, fbx0, fby0, argb, 0.0f, 0.0f);
        EmitVert(wp, fbx1, fby1, argb, 0.0f, 0.0f);
        EmitVert(wp, fbx1, fby0, argb, 0.0f, 0.0f);
        EmitVert(wp, fbx1, fby1, argb, 0.0f, 0.0f);
        EmitVert(wp, fbx0, fby0, argb, 0.0f, 0.0f);
        c.eax = static_cast<uint32_t>(vb->Unlock());
        c.ecx = devp;
        gp4::call_regs(0x0044d440, c);
        c.eax = static_cast<uint32_t>(dev->device_008->DrawPrimitive(4, 0, 2));
    }

    c.ecx = devp; Call3(c, 0x0044d310, 0, 4, 2);
    c.ecx = devp; Call3(c, 0x0044d310, 0, 5, 2);
    c.ecx = devp; Call3(c, 0x0044d310, 0, 6, 1);
    self->PrimCount30 = 0;
    c.eax = static_cast<uint32_t>(
        vb->Lock(0, 0, &wp, 0x2000));

    uint16_t ch = *text;
    while (ch != 0) {
        ++text;
        if (ch >= 0x100) {
            (GP4_IAT(OutputDebugStringA_t, 0x005f0290))(
                reinterpret_cast<const char*>(0x00642b00));
            ch = 0x20;
        }
        const GlyphRec_00473b20* g = self->Glyphs68[ch];
        if (g != 0) {
            const float gW = narrow_f32((ext_f32(g->R0c) - ext_f32(g->L04)) /
                                      ext_f32(self->ScaleX28) * ext_i32(vp[2]));
            const float gH = narrow_f32((ext_f32(g->T10) - ext_f32(g->B08)) /
                                      ext_f32(self->ScaleY24) * ext_i32(vp[3]));
            if (self->Shadow47e) {
                const Ext x1 = ext_f32(x0) + ext_f32(DAT_005f0428);
                const float y1 = narrow_f32(ext_f32(y0) + ext_f32(DAT_005f0428));
                const Ext yB = ext_f32(gH) + ext_f32(y1);
                const Ext xR = ext_f32(gW) + x1;
                const float fx1 = narrow_f32(x1);
                const float fyB = narrow_f32(yB);
                const float fxR = narrow_f32(xR);
                EmitVert(wp, fx1, fyB, 0, g->L04, g->T10);
                EmitVert(wp, fx1, y1, 0, g->L04, g->B08);
                EmitVert(wp, fxR, fyB, 0, g->R0c, g->T10);
                EmitVert(wp, fxR, y1, 0, g->R0c, g->B08);
                EmitVert(wp, fxR, fyB, 0, g->R0c, g->T10);
                EmitVert(wp, fx1, y1, 0, g->L04, g->B08);
                x0 = narrow_f32(x1 - ext_f32(DAT_005f0428));
                y0 = narrow_f32(ext_f32(y1) - ext_f32(DAT_005f0428));
                self->PrimCount30 += 2;
            }
            const float gY1 = narrow_f32(ext_f32(gH) + ext_f32(y0));
            const float xR = narrow_f32(ext_f32(gW) + ext_f32(x0));
            const uint32_t col = self->TextColor480;
            EmitVert(wp, x0, gY1, col, g->L04, g->T10);
            EmitVert(wp, x0, y0, col, g->L04, g->B08);
            EmitVert(wp, xR, gY1, col, g->R0c, g->T10);
            EmitVert(wp, xR, y0, col, g->R0c, g->B08);
            EmitVert(wp, xR, gY1, col, g->R0c, g->T10);
            EmitVert(wp, x0, y0, col, g->L04, g->B08);
            const int32_t n = self->PrimCount30 + 2;
            self->PrimCount30 = n;
            if (static_cast<uint32_t>(n * 3) > 0x95a || forceFlush == 1) {
                const uint32_t tex = self->Textures[g->Charset00];
                if (dev->textureFlags_1f9c[0] < 0 ||
                    reinterpret_cast<uint32_t>(dev->stageTexture_1f7c[0]) != tex) {
                    dev->stageTexture_1f7c[0] =
                        reinterpret_cast<IDirect3DBaseTexture8*>(tex);
                    dev->textureFlags_1f9c[0] = 1;
                    dev->texturesDirty_1fa4 = 1;
                }
                c.eax = static_cast<uint32_t>(vb->Unlock());
                c.ecx = devp;
                gp4::call_regs(0x0044d440, c);
                c.eax = static_cast<uint32_t>(dev->device_008->DrawPrimitive(4, 0, n));
                c.eax = static_cast<uint32_t>(
                    vb->Lock(0, 0, &wp, 0x2000));
                self->PrimCount30 = 0;
            }
            x0 = xR;
        }
        ch = *text;
    }

    c.eax = static_cast<uint32_t>(vb->Unlock());
    const uint32_t n = static_cast<uint32_t>(self->PrimCount30);
    if (n > 0) {
        c.ecx = devp;
        gp4::call_regs(0x0044d440, c);
        c.eax = static_cast<uint32_t>(dev->device_008->DrawPrimitive(4, 0, n));
    }
    // The restores read the out-buffers' low dwords: [esp+0x74]@4-pushes =
    // [esp+0x70]@3-pushes (d3b0's out), [esp+0x114]@4 = [esp+0x110]@3,
    // [esp+0xf0]@4 = [esp+0xec]@3.
    c.ecx = devp;
    Call2(c, 0x0044d290, 0x89, saved89[0]);
    c.ecx = devp;
    Call3(c, 0x0044d310, 0, 0x11, saved11[0]);
    c.ecx = devp;
    Call3(c, 0x0044d310, 0, 0x10, saved10[0]);

    r->eax = 0;
    r->ecx = c.ecx;
    r->edx = c.edx;
}
GP4_IMPL(0x00473b20, CGP4Font_DrawTextWide,"regs(ecx:ptr[0x4a0]:{*bytes,0:nptr[16]:bytes,4:nptr[16]:bytes,8:nptr[16]:bytes,0xc:nptr[16]:bytes,0x24:f32{=0.25,0.5,1.0,2.0},0x28:f32{=0.25,0.5,1.0,2.0},0x30:i32[0..0x960],0x68*0x100/4:ptr[0x14]:{0:u8[0..3],4:f32[-100..100],8:f32[-100..100],0xc:f32[-100..100],0x10:f32[-100..100]},0x468:nptr[0x14]:{0:u8[0..3],4:f32[-100..100],8:f32[-100..100],0xc:f32[-100..100],0x10:f32[-100..100]},0x470:ptr[16]:com=IDirect3DVertexBuffer8,0x474:ptr[0x2060]:{*bytes,8:ptr[16]:com=IDirect3DDevice8,0x1c*6/4:i32[0..0x400],0x34*256/4:u32{=0,1},0x8c:i32{=0,1,2,3},0x434*256/1:u8{0,1,2,0xff},0x44a:u8{=0,0x80},0x554:u32{=0,1,2,3},0x56c:u8{=0,1},0x56d:u8{=0,1},0x574*8/1:u8{0xff,0,1,2},0x58a:u8{=0xff,0xff,3},0x674*256/8:u32{=0,1},0xe74:u8[0..3],0xe78*256/4:u32{=0,1,2},0x1278*256/1:i8[-2..2],0x1378*256/4:u32{=0xffffffff,0,1,2},0x1778*256/8:u32{=0,1},0x1f78:u8[0..3],0x1f7c:u32{=0,1},0x1f80:u32{=0,1},0x1f9c:u8{0x80,0x80,1},0x1f9d:u8{=0,1,0x80},0x1fa4:u8{=0,1},0x1fa8:u32{0xa4a260,0x1234,0},0x1fac:u8{=1,0x81},0x1fb0:u32{=0},0x1fc0:u32{=0x1c,0}},0x47c:u8{=0,1},0x47d:u8{=0,1},0x47e:u8{=0,1},0x480:u32,0x484:u32,0x488:u8{0,0x80,0xff},0x489:u8{=0,1}},edx:u32,arg0:f32[-2..2],arg1:f32[-2..2],arg2:ptr[0x40]:{0x0*0x1f/0x2:u16{=0,0x20,0x41,0x61,0x62,0x63,0x64,0x100},0x3e:u16{=0}},arg3:i32{=0,1,2}) -> (eax, ecx, edx); pop=16; gfields={0x009fa9e0:u32{=0,1}}; comfail=off; maxinsn=40000000; wall=1200")
