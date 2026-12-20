#include <gp4/gp4.h>
#include <gp4/d3d8.h>

typedef void(__stdcall* OutputDebugStringA_t)(const char*);

#define DAT_00a4a218 GP4_GLOBAL(uint32_t, 0x00a4a218)
#define DAT_009fa9e0 GP4_GLOBAL(uint32_t, 0x009fa9e0)

#pragma pack(push, 1)
struct FontSub_00474d90 {
    uint32_t StartVertex;   // +0x00 written here, read back for DrawPrimitive
    uint32_t PrimCount;     // +0x04
    uint8_t  Unknown08[4];
    uint8_t  Blend0c;       // +0x0c -> texture-stage states 0x10/0x11
    uint8_t  Blend0d;       // +0x0d -> render states 0x13/0x14
    uint8_t  Skip0e;        // +0x0e (1 = inactive)
    uint8_t  Unknown0f;
};
struct FontEntry_00474d90 {
    FontSub_00474d90 Subs[20];  // +0x000
    int32_t  SubLast;           // +0x140 (records 0..SubLast inclusive; <0 = none)
    uint32_t VertCount;         // +0x144
    uint32_t Value148;
    uint8_t* SrcVerts;          // +0x14c
    uint8_t  Unknown150[4];
};
struct FontDev_00474d90 {
    uint8_t Unknown00[8];
    IDirect3DDevice8* Device;   // +0x08
    uint8_t Unknown0c[0x1f70];
    uint32_t Tex0;              // +0x1f7c cached stage-0 texture
    uint32_t Val1f80;
    uint8_t Unknown1f84[0x18];
    int8_t  Dirty1f9c;
    int8_t  Dirty1f9d;
    uint8_t Unknown1f9e[6];
    uint8_t Dirty1fa4;
    uint8_t Unknown1fa5[3];
    uint32_t VertDecl;          // +0x1fa8 points at the DAT_00a4a218 block
    int8_t  Dirty1fac;
    uint8_t Unknown1fad[3];
    uint32_t StreamVB;          // +0x1fb0
    uint8_t Unknown1fb4[0xc];
    uint32_t StreamStride;      // +0x1fc0
    uint8_t Unknown1fc4[0x54];
    uint32_t Matrix[16];        // +0x2018 cached transform
};
struct CGP4Font_00474d90 {
    uint32_t Textures[4];       // +0x00 (Textures[i-1] for entry i >= 1)
    uint8_t Unknown10[0x458];
    int32_t Last468;            // +0x468
    uint8_t Unknown46c[4];
    IDirect3DVertexBuffer8* VB; // +0x470
    FontDev_00474d90* Dev;      // +0x474
    uint8_t Unknown478[0x14];
    FontEntry_00474d90 Entries[4]; // +0x48c, stride 0x154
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

// Flushes the queued font vertex data to the dynamic VB: restores/saves render
// and texture-stage state, streams each used entry's vertices, issues the
// DrawPrimitive calls, then puts the saved state back. The matrix argument's
// stack slot is reused as the vertex-index accumulator and a blend tracker.
// FUNCTION: GP4 0x00474d90
void __cdecl CGP4Font_EndScene(gp4::Regs* r) {
    CGP4Font_00474d90* self = reinterpret_cast<CGP4Font_00474d90*>(r->ecx);
    uint8_t* matrix = GP4_REGS_ARG(0, uint8_t*);
    FontDev_00474d90* dev = self->Dev;
    const uint32_t devp = reinterpret_cast<uint32_t>(dev);
    uint32_t saved89, saved0e, savedTss11, savedTss10;
    gp4::Regs c = *r;

    c.ecx = devp;
    Call2(c, 0x0044d3b0, 0x89, reinterpret_cast<uint32_t>(&saved89));
    c.ecx = devp;
    Call3(c, 0x0044d3f0, 0, 0x11, reinterpret_cast<uint32_t>(&savedTss11));
    c.ecx = devp;
    Call3(c, 0x0044d3f0, 0, 0x10, reinterpret_cast<uint32_t>(&savedTss10));
    c.ecx = devp;
    Call2(c, 0x0044d3b0, 0xe, reinterpret_cast<uint32_t>(&saved0e));
    c.ecx = devp;
    Call2(c, 0x0044d290, 0xe, 0);
    c.ecx = devp;
    Call2(c, 0x0044d290, 0x1d, 0);
    c.ecx = devp;
    Call2(c, 0x0044d290, 0x89, 0);

    c.eax = static_cast<uint32_t>(dev->Device->SetVertexShader(0x152));
    IDirect3DVertexBuffer8* vb = self->VB;
    if (reinterpret_cast<uint32_t>(vb) != dev->StreamVB || dev->StreamStride != 0x24) {
        dev->StreamVB = reinterpret_cast<uint32_t>(vb);
        dev->StreamStride = 0x24;
        c.eax = static_cast<uint32_t>(dev->Device->SetStreamSource(0, vb, 0x24));
    }

    c.ecx = devp;
    Call2(c, 0x0044d290, 0x1b, 1);
    c.ecx = devp;
    Call2(c, 0x0044d290, 0xf, 1);
    c.ecx = devp;
    Call2(c, 0x0044d290, 0x18, 0);
    c.ecx = devp;
    Call2(c, 0x0044d290, 0x19, 7);
    c.ecx = devp;
    Call2(c, 0x0044d290, 8, 3);

    if (dev->Dirty1f9d < 0 || dev->Val1f80 != 0) {
        dev->Val1f80 = 0;
        dev->Dirty1f9d = 1;
        dev->Dirty1fa4 = 1;
    }

    c.ecx = devp;
    Call2(c, 0x0044d290, 0x8d, 1);
    c.ecx = devp;
    Call2(c, 0x0044d290, 7, 0);
    c.ecx = devp;
    Call3(c, 0x0044d310, 0, 0xb, 0);
    c.ecx = devp;
    gp4::call_regs(0x0044cb50, c);
    c.ecx = devp;
    Call3(c, 0x0044d310, 0, 0x18, 0);
    c.ecx = devp;
    Call3(c, 0x0044d310, 1, 0x18, 0);
    c.ecx = devp;
    Call3(c, 0x0044d310, 0, 0xb, 0);
    c.ecx = devp;
    Call2(c, 0x0044d290, 0x91, 1);
    c.ecx = devp;
    Call2(c, 0x0044d290, 0x93, 0);
    c.ecx = devp;
    Call2(c, 0x0044d290, 0x92, 0);
    c.ecx = devp;
    Call2(c, 0x0044d290, 0x94, 0);

    c.eax = DAT_009fa9e0;
    if (DAT_009fa9e0 == 1) {
        c.ecx = devp;
        Call3(c, 0x0044d310, 0, 2, 0);
        c.ecx = devp;
        Call3(c, 0x0044d310, 0, 1, 2);
        c.ecx = devp;
        Call3(c, 0x0044d310, 0, 3, 2);
    } else {
        c.ecx = devp;
        Call3(c, 0x0044d310, 0, 2, 2);
        c.ecx = devp;
        Call3(c, 0x0044d310, 0, 1, 2);
        c.ecx = devp;
        Call3(c, 0x0044d310, 0, 3, 0);
    }
    c.ecx = devp;
    Call3(c, 0x0044d310, 0, 5, 2);
    c.ecx = devp;
    Call3(c, 0x0044d310, 0, 4, 2);
    c.ecx = devp;
    Call3(c, 0x0044d310, 0, 6, 0);
    c.ecx = devp;
    Call3(c, 0x0044d310, 1, 1, 1);
    c.ecx = devp;
    Call3(c, 0x0044d310, 1, 4, 1);

    GP4_GLOBAL(uint32_t, 0x00a4a224) = 0x3f800000;
    GP4_GLOBAL(uint32_t, 0x00a4a220) = 0x3f800000;
    GP4_GLOBAL(uint32_t, 0x00a4a21c) = 0x3f800000;
    DAT_00a4a218 = 0x3f800000;
    GP4_GLOBAL(uint32_t, 0x00a4a234) = 0x3f800000;
    GP4_GLOBAL(uint32_t, 0x00a4a230) = 0x3f800000;
    GP4_GLOBAL(uint32_t, 0x00a4a22c) = 0x3f800000;
    GP4_GLOBAL(uint32_t, 0x00a4a228) = 0x3f800000;
    GP4_GLOBAL(uint32_t, 0x00a4a244) = 0;
    GP4_GLOBAL(uint32_t, 0x00a4a240) = 0;
    GP4_GLOBAL(uint32_t, 0x00a4a23c) = 0;
    GP4_GLOBAL(uint32_t, 0x00a4a238) = 0;
    GP4_GLOBAL(uint32_t, 0x00a4a254) = 0;
    GP4_GLOBAL(uint32_t, 0x00a4a250) = 0;
    GP4_GLOBAL(uint32_t, 0x00a4a24c) = 0;
    GP4_GLOBAL(uint32_t, 0x00a4a248) = 0;
    GP4_GLOBAL(uint32_t, 0x00a4a258) = 0;

    if (dev->Dirty1fac < 0 || dev->VertDecl != reinterpret_cast<uint32_t>(&DAT_00a4a218)) {
        dev->VertDecl = reinterpret_cast<uint32_t>(&DAT_00a4a218);
        dev->Dirty1fac = 1;
    }

    const uint32_t* m32 = reinterpret_cast<const uint32_t*>(matrix);
    for (int k = 0; k < 16; k++)
        dev->Matrix[k] = m32[k];
    c.eax = static_cast<uint32_t>(
        dev->Device->SetTransform(0x100, reinterpret_cast<const D3DMATRIX*>(matrix)));

    uint8_t* vbData = nullptr;
    c.eax = static_cast<uint32_t>(vb->Lock(0, 0, &vbData, 0x2000));

    uint8_t* vbPos = vbData;
    uint8_t* vbEnd = vbData + 0x2f7600;
    uint32_t acc = 0;
    GP4_WRITE_REGS_ARG(0, uint32_t, 0);      // arg slot reused as vertex-index accumulator
    for (int i = 0; i < self->Last468 + 1; i++) {
        FontEntry_00474d90* e = reinterpret_cast<FontEntry_00474d90*>(
            reinterpret_cast<uint8_t*>(self) + 0x48c + i * 0x154);
        uint32_t count = e->VertCount;
        if (vbEnd <= vbPos + count * 0x510) {
            GP4_IAT(OutputDebugStringA_t, 0x5f0290)(GP4_ARRAY(const char, 0x00642b60));
            e->VertCount = 0;
        } else {
            const uint32_t* s32 = reinterpret_cast<const uint32_t*>(e->SrcVerts);
            uint32_t* d32 = reinterpret_cast<uint32_t*>(vbPos);
            for (uint32_t t = 0; t < count * 9; t++)
                d32[t] = s32[t];
            vbPos += count * 36;
            for (int k = 0; k <= e->SubLast; k++) {
                FontSub_00474d90* s = &e->Subs[k];
                if (s->Skip0e == 0) {
                    s->StartVertex = acc;
                    acc += s->PrimCount * 3;
                    GP4_WRITE_REGS_ARG(0, uint32_t, acc);
                }
            }
        }
    }
    c.eax = static_cast<uint32_t>(vb->Unlock());

    GP4_REGS_ARG(0, uint8_t) = 0;            // arg slot low byte: Blend0d tracker
    c.ecx = devp;
    Call2(c, 0x0044d290, 0x13, 5);
    c.ecx = devp;
    Call2(c, 0x0044d290, 0x14, 6);
    uint8_t trackerC = 1;                    // Blend0c tracker (stack local in the original)
    c.ecx = devp;
    Call3(c, 0x0044d310, 0, 0x11, 2);
    c.ecx = devp;
    Call3(c, 0x0044d310, 0, 0x10, 2);

    for (int i = 0; i < self->Last468 + 1; i++) {
        uint32_t tex;
        if (i == 0) {
            c.ecx = devp;
            Call3(c, 0x0044d310, 0, 4, 3);
            c.ecx = devp;
            Call3(c, 0x0044d310, 0, 5, 0);
            c.ecx = devp;
            Call3(c, 0x0044d310, 0, 6, 0);
            tex = 0;
        } else {
            if (i == 1) {
                c.ecx = devp;
                Call3(c, 0x0044d310, 0, 4, 2);
                c.ecx = devp;
                Call3(c, 0x0044d310, 0, 5, 2);
                c.ecx = devp;
                Call3(c, 0x0044d310, 0, 6, 1);
            }
            tex = self->Textures[i - 1];
        }
        if (dev->Dirty1f9c < 0 || dev->Tex0 != tex) {
            dev->Tex0 = tex;
            dev->Dirty1f9c = 1;
            dev->Dirty1fa4 = 1;
        }

        uint8_t* base = reinterpret_cast<uint8_t*>(self) + i * 0x154;
        c.eax = reinterpret_cast<uint32_t>(base);
        FontEntry_00474d90* e = reinterpret_cast<FontEntry_00474d90*>(base + 0x48c);
        if (e->VertCount == 0 || e->SubLast < 0)
            continue;
        for (int k = 0; k <= e->SubLast; k++) {
            FontSub_00474d90* s = &e->Subs[k];
            if (s->Skip0e == 1)
                continue;
            c.eax = (c.eax & 0xffffff00u) | s->Blend0d;
            if (s->Blend0d != GP4_REGS_ARG(0, uint8_t)) {
                GP4_REGS_ARG(0, uint8_t) = s->Blend0d;
                c.ecx = devp;
                Call2(c, 0x0044d290, 0x13, s->Blend0d ? 6 : 5);
                c.ecx = devp;
                Call2(c, 0x0044d290, 0x14, s->Blend0d ? 5 : 6);
            }
            c.eax = (c.eax & 0xffffff00u) | s->Blend0c;
            if (s->Blend0c != trackerC) {
                trackerC = s->Blend0c;
                c.ecx = devp;
                Call3(c, 0x0044d310, 0, 0x11, s->Blend0c ? 2 : 1);
                c.ecx = devp;
                Call3(c, 0x0044d310, 0, 0x10, s->Blend0c ? 2 : 1);
            }
            c.edx = s->StartVertex;
            c.ebx = s->PrimCount;
            c.ecx = devp;
            gp4::call_regs(0x0044d440, c);
            c.eax = static_cast<uint32_t>(
                dev->Device->DrawPrimitive(4, s->StartVertex, s->PrimCount));
        }
    }

    c.ecx = devp;
    Call2(c, 0x0044d290, 0x89, saved89);
    c.ecx = devp;
    Call2(c, 0x0044d290, 0xe, saved0e);
    c.edx = savedTss11;
    c.ecx = devp;
    Call3(c, 0x0044d310, 0, 0x11, savedTss11);
    c.eax = savedTss10;
    c.ecx = devp;
    Call3(c, 0x0044d310, 0, 0x10, savedTss10);

    r->eax = c.eax;
    r->edx = c.edx;
}
GP4_IMPL(0x00474d90, CGP4Font_EndScene,
    "regs(ecx:ptr[0x890]:{*bytes,0:nptr[16]:bytes,4:nptr[16]:bytes,8:nptr[16]:bytes,0xc:nptr[16]:bytes,0x468:i32{=-1,0,1,2},0x470:ptr[16]:com=IDirect3DVertexBuffer8,0x474:ptr[0x2060]:{*bytes,8:ptr[16]:com=IDirect3DDevice8,0x34*256/4:u32{=0,1},0x8c:i32{=0,1,2,3},0x434*256/1:u8{0,1,2,0xff},0x44a:u8{=0,0x80},0x554:u32{=0,1,2,3},0x56c:u8{=0,1},0x56d:u8{=0,1},0x574*8/1:u8{0xff,0,1,2},0x58a:u8{=0xff,0xff,3},0x674*256/8:u32{=0,1},0xe74:u8[0..3],0xe78*256/4:u32{=0,1,2},0x1278*256/1:i8[-2..2],0x1378*256/4:u32{=0xffffffff,0,1,2},0x1778*256/8:u32{=0,1},0x1f78:u8[0..3],0x1f7c:u32{=0,1},0x1f80:u32{=0,1},0x1f9c:u8{0x80,0x80,1},0x1f9d:u8{=0,1,0x80},0x1fa8:u32{0xa4a218,0x1234,0},0x1fac:u8{=1,0x81},0x1fb0:u32{=0},0x1fc0:u32{=0x24,0}},0x48c*4/0x10:u32,0x490*4/0x10:u32[0..8],0x498*4/0x10:u8{0,1},0x499*4/0x10:u8{0,1},0x49a*4/0x10:u8{0,1},0x5cc:i32{=-1,0,1,2,3},0x5d0:u32{=0,1,4,0x100,0x400},0x5d8:ptr[0x10000]:bytes,0x5e0*4/0x10:u32,0x5e4*4/0x10:u32[0..8],0x5ec*4/0x10:u8{0,1},0x5ed*4/0x10:u8{0,1},0x5ee*4/0x10:u8{0,1},0x720:i32{=-1,0,1,2,3},0x724:u32{=0,2,0x400,0x960},0x72c:ptr[0x10000]:bytes,0x734*4/0x10:u32,0x738*4/0x10:u32[0..8],0x740*4/0x10:u8{0,1},0x741*4/0x10:u8{0,1},0x742*4/0x10:u8{0,1},0x874:i32{=-1,0,1,2,3},0x878:u32{=0,1,0x400,0x960},0x880:ptr[0x10000]:bytes},arg0:ptr[0x40]:f32) -> (eax, edx); pop=4; gfields={0x009fa9e0:u32{=0,1}}; comfail=off; maxinsn=40000000; wall=1200")
