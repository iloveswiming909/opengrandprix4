#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct VbPool_004ef790 {          // vertex-buffer pool entry at this+0x89e8
    uint32_t Unknown00;
    IDirect3DVertexBuffer8* Vb;   // +0x04 locked, filled, unlocked
    uint32_t Unknown08[3];
    uint32_t Capacity14;          // +0x14 pool capacity, in units of 0x24c blocks
    uint32_t BlockBytes18;        // +0x18 per-block byte count (lock size multiplier)
    uint32_t Cur1c;               // +0x1c current block index
    uint32_t DataOff20;           // +0x20 data offset recorded for the stream
    uint32_t Depth24;             // +0x24 lock depth (bumped for the fill, dropped after unlock)
};

struct Source_004ef790 {          // this+0x28, only +4 is consumed here
    uint32_t Unknown00;
    uint32_t Value04;             // +0x04 compared against / cached into cache +0x1f7c
};

struct Cache_004ef790 {           // render-state cache at this+0x20
    uint8_t  Pad00[8];
    IDirect3DDevice8* Device08;   // +0x08
    uint8_t  Pad0c[0x528];
    uint32_t LightFlag534;        // +0x534 set to 1 when LightEnable succeeds
    uint8_t  Pad538[0x1a44];
    uint32_t Cur1f7c;             // +0x1f7c cached source value
    uint32_t Cur1f80;             // +0x1f80 cached value, reset to 0
    uint8_t  Pad1f84[0x18];
    int8_t   Dirty1f9c;           // +0x1f9c negative = force refresh
    int8_t   Dirty1f9d;           // +0x1f9d negative = force refresh
    uint8_t  Pad1f9e[6];
    uint8_t  Dirty1fa4;           // +0x1fa4 set to 1 on any refresh
    uint8_t  Pad1fa5[3];
    void*    Cur1fa8;             // +0x1fa8 cached vertex-declaration pointer
    int8_t   Dirty1fac;           // +0x1fac
    uint8_t  Pad1fad[3];
    IDirect3DVertexBuffer8* CurVb1fb0;    // +0x1fb0 cached stream source
    uint8_t  Pad1fb4[0xc];
    uint32_t CurStride1fc0;       // +0x1fc0 cached stream stride
    uint8_t  Pad1fc4[0xc];
    IDirect3DIndexBuffer8* CurIb1fd0;     // +0x1fd0 cached index buffer
    uint32_t CurIbBase1fd4;       // +0x1fd4 cached index base
    uint8_t  Pad1fd8[0x40];
    float    Matrix2018[16];      // +0x2018 copy of the transform sent to the device
};

struct Self_004ef790 {
    uint8_t  Pad00[0x20];
    Cache_004ef790* Cache20;      // +0x20 render-state cache
    uint8_t  Pad24[4];
    Source_004ef790* Source28;    // +0x28
    uint8_t  Pad2c[0x8958];
    uint32_t VertexDecl8984;      // +0x8984 its ADDRESS is cached at cache+0x1fa8
    uint8_t  Pad8988[0x60];
    VbPool_004ef790* Pool89e8;    // +0x89e8
    IDirect3DIndexBuffer8* Ib89ec;// +0x89ec index buffer for the batch
};

struct NameOffs_004ef790 {        // object at 0x00a539bc
    uint8_t  Pad00[0x20c];
    uint32_t Off20c;              // +0x20c byte offset of name field A inside a record tag
    uint8_t  Pad210[4];
    uint32_t Off214;              // +0x214 byte offset of name field B
};
#pragma pack(pop)

typedef void(__stdcall* OutputDebugStringA_t)(const char* text);

// FUNCTION: GP4 0x004ef790
int __fastcall Renderer_DrawPooledVB(Self_004ef790* self) {
    const NameOffs_004ef790* names = GP4_GLOBAL(NameOffs_004ef790* const, 0x00a539bc);
    uint8_t* recs = GP4_ARRAY(uint8_t, 0x00a97c30);
    uint8_t* recsEnd = GP4_ARRAY(uint8_t, 0x00a9eb6c);

    int count = 0;
    for (uint8_t* p = recs; p < recsEnd; p += 0x54c) {
        if (*p == 0) continue;
        const uint8_t* tag = *reinterpret_cast<const uint8_t* const*>(p + 4);
        if (tag == reinterpret_cast<const uint8_t*>(-1) ||
            tag[names->Off20c] == 0 || tag[names->Off214] == 0)
            *p = 0;
        else
            ++count;
    }
    if (count == 0)
        return 0;

    VbPool_004ef790* pool = self->Pool89e8;
    IDirect3DVertexBuffer8* vb = pool->Vb;
    const uint32_t n = pool->BlockBytes18;
    uint8_t* base = nullptr;
    if (pool->Cur1c + 0x24c <= pool->Capacity14) {
        if (vb->Lock(n * pool->Cur1c, n * 0x24c, &base, 0x1800) != 0)
            base = nullptr;
        pool->DataOff20 = pool->Cur1c;
        pool->Cur1c += 0x24c;
    } else {
        if (vb->Lock(0, n * 0x24c, &base, 0x2800) != 0)
            base = nullptr;
        pool->DataOff20 = 0;
        pool->Cur1c = 0x24c;
    }
    pool->Depth24 += 1;

    uint32_t* v = reinterpret_cast<uint32_t*>(base);
    int idx = 0;
    int left = count;
    while (left > 0) {
        if (idx < 0x15) {
            const uint8_t* p = recs + idx * 0x54c;
            for (;;) {
                if (*p != 0) break;
                p += 0x54c;
                ++idx;
                if (p >= recsEnd) break;
            }
        }
        const uint32_t off = static_cast<uint32_t>(idx) * 0x54c;
        const uint32_t* xyz = reinterpret_cast<const uint32_t*>(
            GP4_ARRAY(const uint8_t, 0x00a97c38) + off);
        const uint32_t* uv = reinterpret_cast<const uint32_t*>(
            GP4_ARRAY(const uint8_t, 0x00a9810c) + off);
        for (int k = 0; k < 0x1c; ++k) {
            v[0] = xyz[k * 3];
            v[1] = xyz[k * 3 + 1];
            v[2] = xyz[k * 3 + 2];
            v[3] = 0;
            v[4] = 0x3f800000u;
            v[5] = 0;
            v[6] = uv[k - 0x1c];
            v[7] = uv[k];
            v += 8;
        }
        ++idx;
        --left;
    }

    vb->Unlock();
    pool->Depth24 -= 1;

    Cache_004ef790* c = self->Cache20;
    IDirect3DDevice8* dev = c->Device08;
    dev->SetVertexShader(0x112);
    if (c->Dirty1fac < 0 || c->Cur1fa8 != &self->VertexDecl8984) {
        c->Cur1fa8 = &self->VertexDecl8984;
        c->Dirty1fac = 1;
    }
    if (c->CurVb1fb0 != vb || c->CurStride1fc0 != 0x20) {
        c->CurVb1fb0 = vb;
        c->CurStride1fc0 = 0x20;
        dev->SetStreamSource(0, vb, 0x20);
    }
    IDirect3DIndexBuffer8* ib = self->Ib89ec;
    if (c->CurIb1fd0 != ib || c->CurIbBase1fd4 != 0) {
        c->CurIb1fd0 = ib;
        c->CurIbBase1fd4 = 0;
        dev->SetIndices(ib, 0);
    }
    if (dev->LightEnable(0, 1) >= 0)
        c->LightFlag534 = 1;

    gp4::thiscall_<0x44d290, int>(c, 0x89, 1);
    gp4::thiscall_<0x44d290, int>(c, 0x8d, 1);
    gp4::thiscall_<0x44d290, int>(c, 0x91, 1);
    gp4::thiscall_<0x44d290, int>(c, 0x93, 0);
    gp4::thiscall_<0x44d290, int>(c, 0x92, 0);
    gp4::thiscall_<0x44d290, int>(c, 0x94, 0);

    if (c->Dirty1f9d < 0 || c->Cur1f80 != 0) {
        c->Cur1f80 = 0;
        c->Dirty1f9d = 1;
        c->Dirty1fa4 = 1;
    }

    gp4::Regs r = {};
    r.ecx = reinterpret_cast<uint32_t>(c);
    r.eax = r.ecx;
    gp4::call_regs_stdcall(0x44d310, r, {1, 1, 1});
    gp4::call_regs_stdcall(0x44d310, r, {1, 4, 1});
    gp4::call_regs_stdcall(0x44d310, r, {0, 0xb, 0});
    gp4::call_regs_stdcall(0x44d310, r, {0, 2, 2});
    gp4::call_regs_stdcall(0x44d310, r, {0, 1, 4});
    gp4::call_regs_stdcall(0x44d310, r, {0, 3, 0});
    gp4::call_regs_stdcall(0x44d310, r, {0, 5, 2});
    gp4::call_regs_stdcall(0x44d310, r, {0, 4, 2});
    gp4::call_regs_stdcall(0x44d310, r, {0, 6, 0});

    gp4::thiscall_<0x44d290, int>(c, 0x18, 0x80);
    gp4::thiscall_<0x44d290, int>(c, 0x19, 7);
    gp4::thiscall_<0x44d290, int>(c, 0x13, 2);
    gp4::thiscall_<0x44d290, int>(c, 0x14, 1);
    gp4::thiscall_<0x44d290, int>(c, 0x2f, 0);

    gp4::call_regs_stdcall(0x44d310, r, {0, 0x18, 0});
    gp4::call_regs_stdcall(0x44d310, r, {0, 0xd, 1});
    gp4::call_regs_stdcall(0x44d310, r, {0, 0xe, 1});

    gp4::thiscall_<0x44d290, int>(c, 0x80, 0);
    gp4::thiscall_<0x44d290, int>(c, 0x1b, 0);
    gp4::thiscall_<0x44d290, int>(c, 0xf, 0);

    const uint32_t src = self->Source28->Value04;
    if (c->Dirty1f9c < 0 || c->Cur1f7c != src) {
        c->Cur1f7c = src;
        c->Dirty1f9c = 1;
        c->Dirty1fa4 = 1;
    }

    D3DMATRIX ident = {};
    ident.m[0][0] = 1.0f;
    ident.m[1][1] = 1.0f;
    ident.m[2][2] = 1.0f;
    ident.m[3][3] = 1.0f;
    for (int i = 0; i < 16; ++i)
        c->Matrix2018[i] = (&ident.m[0][0])[i];
    dev->SetTransform(0x100, &ident);

    const int qret = gp4::thiscall_<0x44d290, int>(c, 0x16, 1);
    r.ecx = reinterpret_cast<uint32_t>(c);
    r.eax = static_cast<uint32_t>(qret);
    gp4::call_regs(0x44d440, r);

    const HRESULT_ hr =
        dev->DrawIndexedPrimitive(4, 0, static_cast<uint32_t>(count) * 28, 0,
                                  static_cast<uint32_t>(count) * 36);
    if (hr != 0) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x00664988));
        return static_cast<int>(0x80004005);
    }
    gp4::thiscall_<0x44d290, int>(c, 0x16, 3);
    return 0;
}

GP4_IMPL(0x004ef790, Renderer_DrawPooledVB,
    "thiscall(ptr[0x8a00]:{0x20:ptr[0x2060]:{*bytes,8:ptr[16]:com=IDirect3DDevice8,0x34*0x100/4:u32{=0,1},0x434*0x100/1:i8,0x574*8/1:u8{0xff,0xff,0,1,2},0x674*0x100/8:u32{=0,1},0xe74:u8,0xe78*0x100/4:u32{=0,1,2},0x1278*0x100/1:i8,0x1378*0x100/4:u32{=0xffffffff,0,1,2},0x1778*0x100/8:u32{=0,1},0x1f78:u8,0x1f7c:u32{=0,1,0x1234},0x1f80:u32{=0,1},0x1f9c:u8{0,1,0x80,0xff},0x1f9d:u8{0,1,0x80,0xff},0x1fa4:u8,0x1fa8:ptr[0x50]:bytes,0x1fac:u8{0,1,0x80,0xff},0x1fb0:nptr[16]:com=IDirect3DVertexBuffer8,0x1fc0:u32{0x20,0},0x1fd0:nptr[16]:com=IDirect3DIndexBuffer8,0x1fd4:u32{=0,1}},0x28:ptr[8]:{4:u32{=0,1,0x1234}},0x89e8:ptr[0x28]:{4:ptr[16]:com=IDirect3DVertexBuffer8,0x14:u32{=0x10000},0x18:u32{=0},0x1c:u32{=0,0x10000},0x20:u32,0x24:u32},0x89ec:nptr[16]:com=IDirect3DIndexBuffer8}) -> i32; gfields={0x00a539bc:ptr[0x220]:{0x20c:u32{=0x10},0x214:u32{=0x18}},0x00a97c30*21/0x54c:u8{0,1},0x00a97c34*21/0x54c:u32{=0xffffffff,0x00a97c30},0x00a97c38*84/4:f32,0x00a9809c*28/4:f32,0x00a9810c*28/4:f32,0x00a98184*84/4:f32,0x00a985e8*28/4:f32,0x00a98658*28/4:f32,0x00a986d0*84/4:f32,0x00a98b34*28/4:f32,0x00a98ba4*28/4:f32,0x00a98c1c*84/4:f32,0x00a99080*28/4:f32,0x00a990f0*28/4:f32,0x00a99168*84/4:f32,0x00a995cc*28/4:f32,0x00a9963c*28/4:f32,0x00a996b4*84/4:f32,0x00a99b18*28/4:f32,0x00a99b88*28/4:f32,0x00a99c00*84/4:f32,0x00a9a064*28/4:f32,0x00a9a0d4*28/4:f32,0x00a9a14c*84/4:f32,0x00a9a5b0*28/4:f32,0x00a9a620*28/4:f32,0x00a9a698*84/4:f32,0x00a9aafc*28/4:f32,0x00a9ab6c*28/4:f32,0x00a9abe4*84/4:f32,0x00a9b048*28/4:f32,0x00a9b0b8*28/4:f32,0x00a9b130*84/4:f32,0x00a9b594*28/4:f32,0x00a9b604*28/4:f32,0x00a9b67c*84/4:f32,0x00a9bae0*28/4:f32,0x00a9bb50*28/4:f32,0x00a9bbc8*84/4:f32,0x00a9c02c*28/4:f32,0x00a9c09c*28/4:f32,0x00a9c114*84/4:f32,0x00a9c578*28/4:f32,0x00a9c5e8*28/4:f32,0x00a9c660*84/4:f32,0x00a9cac4*28/4:f32,0x00a9cb34*28/4:f32,0x00a9cbac*84/4:f32,0x00a9d010*28/4:f32,0x00a9d080*28/4:f32,0x00a9d0f8*84/4:f32,0x00a9d55c*28/4:f32,0x00a9d5cc*28/4:f32,0x00a9d644*84/4:f32,0x00a9daa8*28/4:f32,0x00a9db18*28/4:f32,0x00a9db90*84/4:f32,0x00a9dff4*28/4:f32,0x00a9e064*28/4:f32,0x00a9e0dc*84/4:f32,0x00a9e540*28/4:f32,0x00a9e5b0*28/4:f32,0x00a9e628*84/4:f32,0x00a9ea8c*28/4:f32,0x00a9eafc*28/4:f32}; comfail=off:IDirect3DVertexBuffer8::Lock")
