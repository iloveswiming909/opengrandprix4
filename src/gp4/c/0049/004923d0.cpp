#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct TexTable_004923d0 {            // object at dev+0x04; +0x24 -> row table
    uint8_t Pad00[0x24];
    uint32_t* Rows24;                 // rows of 0x4c bytes; texture id at row+0x38
};
struct Cache_004923d0 {               // render-state cache object at this+0x0c
    uint8_t  Pad00[4];
    TexTable_004923d0* Table04;       // +0x04
    IDirect3DDevice8* Dev08;          // +0x08
    uint8_t  Pad0c[0x1f70];
    uint32_t CurTex1f7c;              // +0x1f7c cached stage-0 texture
    uint32_t Cur1f80;                 // +0x1f80 cached value, reset to 0
    uint8_t  Pad1f84[0x18];
    int8_t   Dirty1f9c;               // +0x1f9c negative = force refresh
    int8_t   Dirty1f9d;               // +0x1f9d negative = force refresh
    uint8_t  Pad1f9e[6];
    uint8_t  Dirty1fa4;               // +0x1fa4 set to 1 on any refresh
    uint8_t  Pad1fa5[3];
    void*    CurDecl1fa8;             // +0x1fa8 cached decl block (0x00a4db90)
    int8_t   Dirty1fac;               // +0x1fac
    uint8_t  Pad1fad[3];
    IDirect3DVertexBuffer8* CurVb1fb0;// +0x1fb0 cached stream source
    uint8_t  Pad1fb4[0xc];
    uint32_t CurStride1fc0;           // +0x1fc0 cached stream stride
    uint8_t  Pad1fc4[0x54];
    D3DMATRIX World2018;              // +0x2018
    D3DMATRIX View2058;               // +0x2058 saved/restored view
    D3DMATRIX Proj2098;               // +0x2098 saved/restored projection
    int8_t   HasCam20d8;              // +0x20d8 block-present flag
    uint8_t  Pad20d9[7];
    float    Cam20e0[0x1a];           // +0x20e0 camera/orientation block
    uint8_t  Pad2148[0x2d8];
    D3DMATRIX TexMat2420;             // +0x2420 gets inverse(saved view)
    D3DMATRIX TexMat2460;             // +0x2460 gets scale * inv(view) * rot * base
    uint32_t Flags24a0;               // +0x24a0 cleared at entry
};
struct This_004923d0 {
    uint8_t Pad00[0xc];
    Cache_004923d0* Cache0c;          // +0x0c
};
struct Rec_004923d0 {                 // this+0x8b38 records, count at this+0x9950
    uint32_t First;                   // +0x00 first vertex
    uint32_t Last;                    // +0x04 one past last vertex
    int32_t  TexIdx;                  // +0x08 texture row index, -1 = none
};
#pragma pack(pop)

// Every GP4 callee goes through one rolling register file so the incidental
// eax/edx the original leaves at each call site match what the regs callees
// (0x44d310, 0x44d440) actually consume.
static void Call2(gp4::Regs& c, uint32_t a, uint32_t x, uint32_t y) {
    gp4::call_regs_stdcall<2>(a, c, {x, y});
}
static void Call3(gp4::Regs& c, uint32_t a, uint32_t x, uint32_t y, uint32_t z) {
    gp4::call_regs_stdcall<3>(a, c, {x, y, z});
}

// Converts the value on the x87 stack to an int with the CRT truncation routine 0x005daabc.
static int32_t Ftol_004923d0(const gp4::x87::Ext& v) {
    gp4::Regs f = {};
    f.st_in = 1;
    gp4::x87::set_in_st(f, 0, v);
    gp4::call_regs(0x005daabc, f);
    return (int32_t)f.eax;
}

// Renders the recorded strip list (VB at this+0x8b34, records at this+0x8b38 of
// this+0x9950 entries) under an identity world transform with a faded
// texture-factor alpha (clamped fade[0]-fade[2], blended by scale through the
// 0x5f042x globals), then restores the saved view/projection and writes the
// derived texture matrices (inverse view at dev+0x2420, scaled rotated inverse
// at dev+0x2460).
// FUNCTION: GP4 0x004923d0
void __fastcall FUN_004923d0(This_004923d0* self, void* /*edx*/,
                             const float* fade, float scale, int pass) {
    Cache_004923d0* const dev = self->Cache0c;
    const uint32_t devp = reinterpret_cast<uint32_t>(dev);
    const D3DMATRIX world = { {{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}} };
    D3DMATRIX view = dev->View2058;
    D3DMATRIX proj = dev->Proj2098;
    dev->Flags24a0 = 0;
    dev->World2018 = world;

    gp4::Regs c = {};
    c.eax = static_cast<uint32_t>(dev->Dev08->SetTransform(0x100, &world));
    c.ecx = devp; Call2(c, 0x0044d290, 0xe, 0);
    c.ecx = devp; Call2(c, 0x0044d290, 7, 1);
    c.ecx = devp; Call2(c, 0x0044d290, 0x17, 4);

    IDirect3DVertexBuffer8* vb = GP4_FIELD(IDirect3DVertexBuffer8*, self, 0x8b34);
    const int32_t n = GP4_FIELD(int32_t, self, 0x9950);
    uint8_t didLabel = 0;
    if (vb != nullptr && n > 0) {
        // alpha = ftol((C3 - V * (C3 - scale * C4)) * C5), V = min(max(d, C_lo), C_hi)
        const float gloLo = GP4_GLOBAL(float, 0x0064534c);
        const float gloHi = GP4_GLOBAL(float, 0x00645348);
        gp4::x87::Ext d = gp4::x87::ext_f32(fade[0]) - gp4::x87::ext_f32(fade[2]);
        gp4::x87::Ext hi = (gp4::x87::fcom(gp4::x87::ext_f32(gloLo), d) & 0x4100)
            ? d : gp4::x87::ext_f32(gloLo);                    // max(d, gloLo)
        gp4::x87::Ext v;
        const uint32_t m = gp4::x87::fcom(gp4::x87::ext_f32(gloHi), hi) & 0x500;
        if (m == 0x100 || m == 0x400) {                      // test ah,5; jp not taken
            v = gp4::x87::ext_f32(gloHi);                    // gloHi < hi
        } else {
            v = (gp4::x87::fcom(gp4::x87::ext_f32(gloLo), d) & 0x4100)
                ? d : gp4::x87::ext_f32(gloLo);              // recompute max(d, gloLo)
        }
        const int32_t a = Ftol_004923d0(
            (gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0428))
             - v * (gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0428))
                    - gp4::x87::ext_f32(scale) * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0424))))
            * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0448)));
        uint32_t col = ((static_cast<uint32_t>(a) | 0xffffff00u) << 8) | static_cast<uint32_t>(a);
        col = (col << 8) | static_cast<uint32_t>(a);
        c.eax = col;
        c.ecx = devp; Call2(c, 0x0044d290, 0x3c, col);
        c.ecx = devp; Call2(c, 0x0044d290, 0x17, 4);
        if (pass) {
            const float va = GP4_GLOBAL(float, 0x00a4f5a4) + GP4_GLOBAL(float, 0x00a4dc20);
            const float vc = GP4_GLOBAL(float, 0x00a51fc0) + GP4_GLOBAL(float, 0x00645350);
            gp4::cdecl_<0x004939e0, void>(vc, va,
                GP4_GLOBAL(float, 0x00a4fd50), GP4_GLOBAL(float, 0x00a4fccc));
            didLabel = 1;
        }
        c.ecx = devp; Call2(c, 0x0044d290, 7, 1);

        if (dev->CurVb1fb0 != vb || dev->CurStride1fc0 != 0x14) {
            dev->CurVb1fb0 = vb;
            dev->CurStride1fc0 = 0x14;
            c.eax = static_cast<uint32_t>(dev->Dev08->SetStreamSource(0, vb, 0x14));
        }
        c.ecx = devp; Call2(c, 0x0044d290, 0x1b, 1);
        c.ecx = devp; Call2(c, 0x0044d290, 0xf, 0);
        c.ecx = devp; Call2(c, 0x0044d290, 0x1d, 0);
        c.ecx = devp; Call2(c, 0x0044d290, 0x1c, 0);
        c.ecx = devp; Call2(c, 0x0044d290, 0x30, 0);
        c.eax = static_cast<uint32_t>(dev->Dev08->SetVertexShader(0x102));
        c.ecx = devp; Call2(c, 0x0044d290, 0x8d, 0);
        c.ecx = devp; Call2(c, 0x0044d290, 0x89, 0);
        c.ecx = devp; Call2(c, 0x0044d290, 0x91, 0);
        c.ecx = devp; Call2(c, 0x0044d290, 0x92, 0);
        c.ecx = devp; Call2(c, 0x0044d290, 0x93, 0);
        c.ecx = devp; Call2(c, 0x0044d290, 0x94, 0);
        c.ecx = devp; Call3(c, 0x0044d310, 0, 0x18, 0);
        c.ecx = devp; Call3(c, 0x0044d310, 0, 2, 2);
        c.ecx = devp; Call3(c, 0x0044d310, 0, 1, 7);
        c.ecx = devp; Call3(c, 0x0044d310, 0, 3, 3);
        c.ecx = devp; Call3(c, 0x0044d310, 0, 5, 2);
        c.ecx = devp; Call3(c, 0x0044d310, 0, 4, 2);
        c.ecx = devp; Call3(c, 0x0044d310, 0, 6, 0);
        c.ecx = devp; Call3(c, 0x0044d310, 0, 0xb, 0);
        c.ecx = devp; Call3(c, 0x0044d310, 1, 1, 1);
        c.ecx = devp; Call3(c, 0x0044d310, 1, 4, 1);
        if (dev->Dirty1f9d < 0 || dev->Cur1f80 != 0) {
            dev->Cur1f80 = 0;
            dev->Dirty1f9d = 1;
            dev->Dirty1fa4 = 1;
        }
        c.ecx = devp; Call2(c, 0x0044d290, 0x13, 1);
        c.ecx = devp; Call2(c, 0x0044d290, 0x14, 3);
        uint32_t* const decl = GP4_ARRAY(uint32_t, 0x00a4db90);
        for (int k = 0; k < 12; ++k) decl[k] = 0x3f800000;
        for (int k = 12; k < 17; ++k) decl[k] = 0;
        if (dev->Dirty1fac < 0 || dev->CurDecl1fa8 != decl) {
            dev->CurDecl1fa8 = decl;
            dev->Dirty1fac = 1;
        }
        c.ecx = devp; Call3(c, 0x0044d310, 0, 0x18, 0);
        c.ecx = devp; Call3(c, 0x0044d310, 0, 0xd, 3);
        c.ecx = devp; Call3(c, 0x0044d310, 0, 0xe, 3);
        c.ecx = devp; Call3(c, 0x0044d310, 0, 0x19, 3);
        c.ecx = devp; Call2(c, 0x0044d290, 0x80, 0);
        c.ecx = devp; Call2(c, 0x0044d290, 0x81, 0);
        c.ecx = devp; Call2(c, 0x0044d290, 0x82, 0);
        c.ecx = devp; Call3(c, 0x0044d310, 1, 0xd, 3);
        c.ecx = devp; Call3(c, 0x0044d310, 1, 0xe, 3);
        c.ecx = devp; Call3(c, 0x0044d310, 1, 0x19, 3);

        Rec_004923d0* rec = reinterpret_cast<Rec_004923d0*>(
            reinterpret_cast<uint8_t*>(self) + 0x8b38);
        for (int32_t i = 0; i < n; ++i, ++rec) {
            const uint32_t len = rec->Last - rec->First;
            if (len == 0) continue;
            uint32_t tex = 0;
            if (rec->TexIdx != -1) {
                tex = dev->Table04->Rows24[static_cast<uint32_t>(rec->TexIdx) * 19 + 0xe];
            }
            if (dev->Dirty1f9c < 0 || dev->CurTex1f7c != tex) {
                dev->CurTex1f7c = tex;
                dev->Dirty1f9c = 1;
                dev->Dirty1fa4 = 1;
            }
            c.eax = devp;
            c.ecx = devp;
            gp4::call_regs(0x0044d440, c);
            c.eax = static_cast<uint32_t>(dev->Dev08->DrawPrimitive(4, rec->First, len / 3));
        }
        c.ecx = devp; Call2(c, 0x0044d290, 7, 1);
        if (didLabel) {
            gp4::cdecl_<0x004939e0, void>(
                GP4_GLOBAL(float, 0x00a51fc0), GP4_GLOBAL(float, 0x00a4f5a4),
                GP4_GLOBAL(float, 0x00a4fd50), GP4_GLOBAL(float, 0x00a4fccc));
        }
    }

    c.ecx = devp; Call2(c, 0x0044d290, 0xe, 1);
    c.ecx = devp; Call2(c, 0x0044d290, 0x1d, 0);
    c.ecx = devp; Call2(c, 0x0044d290, 0x2f, 0);

    dev->View2058 = view;
    D3DMATRIX inv = view;
    gp4::stdcall_<0x0055c8fa, void*>(&inv, (float*)0, &inv);      // D3DXMatrixInverse
    dev->TexMat2420 = inv;
    inv.m[3][0] = 0;
    inv.m[3][1] = 0;
    inv.m[3][2] = 0;

    float blk[0x1a];
    if (dev->HasCam20d8) {
        for (int k = 0; k < 0x1a; ++k) blk[k] = dev->Cam20e0[k];
    }
    const float ang = gp4::x87::narrow_f32(gp4::x87::fpatan(
        gp4::x87::fchs(gp4::x87::ext_f32(blk[16])),
        gp4::x87::fchs(gp4::x87::ext_f32(blk[18]))));
    D3DMATRIX rot;
    gp4::stdcall_<0x0055ce65, void*>(&rot, ang);                  // D3DXMatrixRotationY
    gp4::stdcall_<0x0055c3ee, void*>(&inv, &inv, &rot);           // inv = inv * rot

    D3DMATRIX base = { {{0.5f, 0, 0, 0}, {0, 0, 0, 0},
                        {0, 0.5f, 1.0f, 0}, {0.5f, 0, 0, 1.0f}} };
    D3DMATRIX scl;
    gp4::stdcall_<0x0055ccbb, void*>(&scl, 0.85f, 0.85f, 0.85f);  // D3DXMatrixScaling
    gp4::stdcall_<0x0055c3ee, void*>(&base, &inv, &base);         // base = inv * base
    gp4::stdcall_<0x0055c3ee, void*>(&base, &scl, &base);         // base = scl * base
    dev->TexMat2460 = base;

    c.eax = static_cast<uint32_t>(dev->Dev08->SetTransform(2, &view));
    dev->Proj2098 = proj;
    c.eax = static_cast<uint32_t>(dev->Dev08->SetTransform(3, &proj));
}
GP4_IMPL(0x004923d0, FUN_004923d0,
    "thiscall(ptr[0x9960]:{*bytes,0xc:ptr[0x24a8]:{*bytes,4:ptr[0x28]:{0x24:ptr[0xa0]:{0x38*2/0x4c:u32{=0x40,0x9999,0x1234}}},8:ptr[16]:com=IDirect3DDevice8,0x34*0x100/4:u32{=0,1},0x8c:u32{=0,1,2,3},0x434*0x100/1:i8,0x44a:u8{0,0x80},0x554:u32{=0,1,2,3},0x56c:u8{=0,1},0x56d:u8{=0,1},0x574*0x100/1:u8{0xff,0,1,2},0x58a:u8{0xff,3},0x674*0x100/8:u32{=0,1},0xe74:u8{=0,1,2},0xe78*0x100/4:u32{=0,1,2},0x1278*0x100/1:i8,0x1378*0x100/4:u32{=0xffffffff,0,1,2},0x1778*0x100/8:u32{=0,1},0x177c*0x100/8:u8{=0,1,2},0x177d*0x100/8:u8{=0,1,2,3},0x1f78:u8{=0,1,2},0x1f7c:u32{0x40,0x9999,0},0x1f80:u32{0,1},0x1f9c:u8{0,1,0x80,0xff},0x1f9d:u8{0,1,0x80,0xff},0x1fa4:u8{0,1},0x1fa8:u32{0x00a4db90,0x1234},0x1fac:u8{0,1,0x80,0xff},0x1fb0:u32{0x11111111,0x22222222},0x1fc0:u32{0x14,0x20},0x2018*16/4:f32,0x2058*16/4:f32,0x2098*16/4:f32,0x20d8:u8{=1},0x20e0*26/4:f32,0x2420*16/4:f32,0x2460*16/4:f32,0x24a0:u32},0x8b34:nptr[16]:com=IDirect3DVertexBuffer8,0x8b38*4/0xc:u32{0,3},0x8b3c*4/0xc:u32{3,6,60},0x8b40*4/0xc:i32{=0xffffffff,0,1},0x9950:i32[0..4]},ptr[0x10]:{0:f32[-2..2],8:f32[-2..2]},f32[-1..3],i32{=0,1}) -> void; gfields={0x00a4dc28:ptr[0x20e0]:{*bytes,8:ptr[16]:com=IDirect3DDevice8}}")
