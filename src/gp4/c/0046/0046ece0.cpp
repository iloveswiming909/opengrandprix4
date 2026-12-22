#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>


#pragma pack(push, 1)
struct SkyCache_0046ece0 {          // render-state cache at this+0x2c
    uint8_t  Pad00[8];
    IDirect3DDevice8* Device08;     // +0x08
    uint8_t  Pad0c[0x1f70];
    uint32_t Cur1f7c;               // +0x1f7c cached stage-0 texture
    uint32_t Cur1f80;               // +0x1f80 cached value, reset to 0
    uint32_t Cur1f84;               // +0x1f84 cached value, reset to 0
    uint8_t  Pad1f88[0x14];
    int8_t   Dirty1f9c;             // +0x1f9c negative = force refresh
    int8_t   Dirty1f9d;             // +0x1f9d negative = force refresh
    int8_t   Dirty1f9e;             // +0x1f9e negative = force refresh
    uint8_t  Pad1f9f[5];
    uint8_t  Dirty1fa4;             // +0x1fa4 set to 1 on any refresh
    uint8_t  Pad1fa5[3];
    void*    Cur1fa8;               // +0x1fa8 cached material pointer (0x00a49a80)
    int8_t   Dirty1fac;             // +0x1fac
    uint8_t  Pad1fad[3];
    IDirect3DVertexBuffer8* CurVb1fb0;  // +0x1fb0 cached stream source
    uint8_t  Pad1fb4[0xc];
    uint32_t CurStride1fc0;         // +0x1fc0 cached stream stride
    uint8_t  Pad1fc4[0x54];
    float    Matrix2018[16];        // +0x2018 transform copy used for the box cull
    uint8_t  Pad2058[0x448];
    uint32_t Flags24a0;             // +0x24a0 cleared before and after the draw loop
};

struct CSkyDome_0046ece0 {
    uint8_t  Pad00[0x28];
    uint32_t Init28;                // +0x28 nonzero once initialised
    SkyCache_0046ece0* Cache2c;     // +0x2c render-state cache
    uint32_t Tex30[16];             // +0x30 texture handles, one per chunk slot
};

struct SkyVec_0046ece0 { float x, y, z; };
#pragma pack(pop)

typedef void(__stdcall* OutputDebugStringA_t)(const char* text);

// Converts the value on the x87 stack to an int with the CRT truncation routine 0x005daabc.
static int32_t Ftol_0046ece0(const gp4::x87::Ext& v) {
    gp4::Regs c = {};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, v);
    gp4::call_regs(0x005daabc, c);
    return (int32_t)c.eax;
}

// CSkyDome::Render: fills the material state block at 0x00a49a80 (ambient/emissive = arg2 in
// all four channels), queues the sky render and texture-stage states, then draws the dome in
// chunks of the stream table at 0x00a49ad4/0x00a49ad8, culling each chunk's transformed bound
// pair (0x00a49778/0x00a49470, through the D3DX thunk 0x0055bdef) against the optional plane
// set arg0. arg3 selects the untextured/detail pass (bl == 0).
// FUNCTION: GP4 0x0046ece0
int __fastcall CSkyDome_Render(CSkyDome_0046ece0* self, void* /*edx*/,
                            const uint8_t* planes, float grey, uint32_t colour, char detail) {
    if (self->Init28 == 0) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x006412cc));
        return 0;
    }
    GP4_GLOBAL(uint32_t, 0x00a49aac) = 0;
    GP4_GLOBAL(uint32_t, 0x00a49a9c) = colour;
    GP4_GLOBAL(uint32_t, 0x00a49a98) = colour;
    GP4_GLOBAL(uint32_t, 0x00a49a94) = colour;
    GP4_GLOBAL(uint32_t, 0x00a49a90) = colour;
    GP4_GLOBAL(uint32_t, 0x00a49abc) = colour;
    GP4_GLOBAL(uint32_t, 0x00a49ab8) = colour;
    GP4_GLOBAL(uint32_t, 0x00a49ab4) = colour;
    GP4_GLOBAL(uint32_t, 0x00a49ab0) = colour;
    GP4_GLOBAL(uint32_t, 0x00a49aa8) = 0;
    GP4_GLOBAL(uint32_t, 0x00a49aa4) = 0;
    GP4_GLOBAL(uint32_t, 0x00a49aa0) = 0;
    GP4_GLOBAL(uint32_t, 0x00a49ac0) = 0;

    SkyCache_0046ece0* c = self->Cache2c;
    void* const material = GP4_ARRAY(void, 0x00a49a80);
    if (c->Dirty1fac < 0 || c->Cur1fa8 != material) {
        c->Cur1fa8 = material;
        c->Dirty1fac = 1;
    }

    gp4::thiscall_<0x0044d290, int>(c, 0x8d, detail == 0 ? 1 : 0);
    gp4::thiscall_<0x0044d290, int>(c, 0x91, 1);
    gp4::thiscall_<0x0044d290, int>(c, 0x91, 0);
    gp4::thiscall_<0x0044d290, int>(c, 0x93, 0);
    gp4::thiscall_<0x0044d290, int>(c, 0x92, 0);
    gp4::thiscall_<0x0044d290, int>(c, 0x94, 0);

    if (c->Dirty1f9d < 0 || c->Cur1f80 != 0) {
        c->Cur1f80 = 0;
        c->Dirty1f9d = 1;
        c->Dirty1fa4 = 1;
    }

    gp4::Regs r = {};
    r.ecx = reinterpret_cast<uint32_t>(c);
    r.eax = r.ecx;
    gp4::call_regs_stdcall(0x44d310, r, {1, 0xb, 1});
    gp4::call_regs_stdcall(0x44d310, r, {1, 1, 1});
    gp4::call_regs_stdcall(0x44d310, r, {1, 4, 1});

    gp4::thiscall_<0x0044d290, int>(c, 0x89, 0);
    gp4::thiscall_<0x0044d290, int>(c, 0x18, 1);
    gp4::thiscall_<0x0044d290, int>(c, 0x0f, 0);
    gp4::thiscall_<0x0044d290, int>(c, 0x19, 7);
    gp4::thiscall_<0x0044d290, int>(c, 0x1b, 0);
    gp4::thiscall_<0x0044cb50, int>(c);
    gp4::thiscall_<0x0044d290, int>(c, 0x2f, 0);
    gp4::thiscall_<0x0044d290, int>(c, 0x1d, 0);

    gp4::call_regs_stdcall(0x44d310, r, {0, 0xb, 0});
    gp4::call_regs_stdcall(0x44d310, r, {0, 4, 2});

    const int32_t b = Ftol_0046ece0(
        gp4::x87::ext_f32(grey) * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0448)));
    const uint32_t g = static_cast<uint32_t>(b);
    gp4::thiscall_<0x0044d290, int>(c, 0x3c, (((g << 8) | g) << 8 | g) << 8 | g);

    gp4::call_regs_stdcall(0x44d310, r, {0, 0x18, 0});
    gp4::call_regs_stdcall(0x44d310, r, {1, 0x18, 0});

    if (detail == 0) {
        if (GP4_GLOBAL(uint32_t, 0x009fa980) == 0) {
            gp4::call_regs_stdcall(0x44d310, r, {0, 2, 2});
            gp4::call_regs_stdcall(0x44d310, r, {0, 1, 2});
            gp4::call_regs_stdcall(0x44d310, r, {0, 3, 2});
            gp4::call_regs_stdcall(0x44d310, r, {0, 5, 2});
            gp4::call_regs_stdcall(0x44d310, r, {0, 4, 2});
            gp4::call_regs_stdcall(0x44d310, r, {0, 6, 0});
            gp4::call_regs_stdcall(0x44d310, r, {1, 5, 1});
            gp4::call_regs_stdcall(0x44d310, r, {1, 4, 4});
            gp4::call_regs_stdcall(0x44d310, r, {1, 6, 3});
            gp4::call_regs_stdcall(0x44d310, r, {1, 2, 1});
            gp4::call_regs_stdcall(0x44d310, r, {1, 1, 7});
            gp4::call_regs_stdcall(0x44d310, r, {1, 3, 0});
        } else {
            gp4::call_regs_stdcall(0x44d310, r, {0, 2, 2});
            gp4::call_regs_stdcall(0x44d310, r, {0, 1, 0xd});
            gp4::call_regs_stdcall(0x44d310, r, {0, 3, 0});
            gp4::call_regs_stdcall(0x44d310, r, {0, 5, 2});
            gp4::call_regs_stdcall(0x44d310, r, {0, 4, 2});
            gp4::call_regs_stdcall(0x44d310, r, {0, 6, 0});
            gp4::call_regs_stdcall(0x44d310, r, {1, 5, 1});
            gp4::call_regs_stdcall(0x44d310, r, {1, 4, 4});
            gp4::call_regs_stdcall(0x44d310, r, {1, 6, 3});
            gp4::call_regs_stdcall(0x44d310, r, {1, 2, 1});
            gp4::call_regs_stdcall(0x44d310, r, {1, 1, 4});
            gp4::call_regs_stdcall(0x44d310, r, {1, 3, 3});
        }
        gp4::call_regs_stdcall(0x44d310, r, {2, 1, 1});
        gp4::call_regs_stdcall(0x44d310, r, {2, 4, 1});
    } else {
        gp4::thiscall_<0x0044d290, int>(c, 0x18, 1);
        gp4::thiscall_<0x0044d290, int>(c, 0x0f, 1);
        gp4::thiscall_<0x0044d290, int>(c, 0x19, 7);
        gp4::thiscall_<0x0044d290, int>(c, 0x1b, 1);
        gp4::call_regs_stdcall(0x44d310, r, {0, 2, 2});
        gp4::call_regs_stdcall(0x44d310, r, {0, 1, 4});
        gp4::call_regs_stdcall(0x44d310, r, {0, 3, 3});
        gp4::call_regs_stdcall(0x44d310, r, {0, 5, 2});
        gp4::call_regs_stdcall(0x44d310, r, {0, 4, 4});
        gp4::call_regs_stdcall(0x44d310, r, {0, 6, 3});
        gp4::call_regs_stdcall(0x44d310, r, {1, 1, 1});
        gp4::call_regs_stdcall(0x44d310, r, {1, 4, 1});
        if (c->Dirty1f9d < 0 || c->Cur1f80 != 0) {
            c->Cur1f80 = 0;
            c->Dirty1f9d = 1;
            c->Dirty1fa4 = 1;
        }
        gp4::call_regs_stdcall(0x44d310, r, {2, 1, 1});
        gp4::call_regs_stdcall(0x44d310, r, {2, 4, 1});
        if (c->Dirty1f9e < 0 || c->Cur1f84 != 0) {
            c->Cur1f84 = 0;
            c->Dirty1f9e = 1;
            c->Dirty1fa4 = 1;
        }
    }

    gp4::thiscall_<0x0044d290, int>(c, 0x13, 5);
    gp4::thiscall_<0x0044d290, int>(c, 0x14, 6);
    c->Flags24a0 = 0;
    c->Device08->SetVertexShader(0x142);

    const SkyVec_0046ece0* t1 = GP4_ARRAY(const SkyVec_0046ece0, 0x00a49778);
    const SkyVec_0046ece0* t2 = GP4_ARRAY(const SkyVec_0046ece0, 0x00a49470);
    int level = 0;
    for (uint32_t* p = GP4_ARRAY(uint32_t, 0x00a49ad8); ; ) {
        IDirect3DVertexBuffer8* vb = reinterpret_cast<IDirect3DVertexBuffer8*>(p[-1]);
        const int32_t count = static_cast<int32_t>(p[0]);
        if (c->CurVb1fb0 != vb || c->CurStride1fc0 != 0x18) {
            c->CurVb1fb0 = vb;
            c->CurStride1fc0 = 0x18;
            const HRESULT_ hr = c->Device08->SetStreamSource(0, vb, 0x18);
            if (hr < 0) {
                char buf[128];
                gp4::cdecl_<0x005db088, int>(buf, GP4_ARRAY(const char, 0x00641280), level);
                GP4_IAT(OutputDebugStringA_t, 0x005f0290)(buf);
                return 0;
            }
        }
        float m[16];
        for (int k = 0; k < 16; ++k)
            m[k] = c->Matrix2018[k];
        int texSlot = 7;
        uint32_t texBase = 0;
        uint32_t vertOff = 0;
        uint32_t k = 0;
        for (int32_t i = 0; i < count; i += 2, ++k) {
            SkyVec_0046ece0 v1 = t1[k];
            SkyVec_0046ece0 v2 = t2[k];
            gp4::stdcall_<0x0055bdef, void*>(&v1, &v1, m);
            gp4::stdcall_<0x0055bdef, void*>(&v2, &v2, m);
            int draw = 1;
            if (planes != nullptr)
                draw = gp4::cdecl_<0x004468a0, int>(planes, &v1, &v2) != 0;
            if (draw) {
                const uint32_t tex = self->Tex30[texBase + static_cast<uint32_t>(texSlot)];
                if (c->Dirty1f9c < 0 || c->Cur1f7c != tex) {
                    c->Cur1f7c = tex;
                    c->Dirty1f9c = 1;
                    c->Dirty1fa4 = 1;
                }
            }
            uint32_t eaxFlush = reinterpret_cast<uint32_t>(c);
            if (texSlot == 0) {
                texBase += 8;
                texSlot = 8;
                eaxFlush = texBase;
            }
            --texSlot;
            if (draw) {
                gp4::Regs f = {};
                f.ecx = reinterpret_cast<uint32_t>(c);
                f.eax = eaxFlush;
                gp4::call_regs(0x0044d440, f);
                c->Device08->DrawPrimitive(4, vertOff, 2);
            }
            vertOff += 6;
        }
        p += 2;
        ++level;
        if (p >= GP4_ARRAY(uint32_t, 0x00a49ae0))
            break;
    }

    self->Cache2c->Flags24a0 = 0;
    return 1;
}
GP4_IMPL(0x0046ece0, CSkyDome_Render,
    "thiscall(ptr[0x100]:{0x28:u32{0,1},0x2c:ptr[0x24b0]:{*bytes,8:ptr[16]:com=IDirect3DDevice8,0x34*0x100/4:u32{=0,1},0x8c:u32{=0,1,2,3},0x434*0x100/1:i8,0x44a:u8{0,0x80},0x554:u32{=0,1,2,3},0x56c:u8{=0,1},0x56d:u8{=0,1},0x574*0x100/1:u8{0xff,0,1,2},0x58a:u8{0xff,3},0x674*0x100/8:u32{=0,1},0xe74:u8{=0,1,2},0xe78*0x100/4:u32{=0,1,2},0x1278*0x100/1:i8,0x1378*0x100/4:u32{=0xffffffff,0,1,2},0x1778*0x100/8:u32{=0,1},0x177c*0x100/8:u8{=0,1,2},0x177d*0x100/8:u8{=0,1,2,3},0x1f78:u8{=0,1,2},0x1f7c:u32{0,1,0x1234},0x1f80:u32{0,1},0x1f84:u32{0,1},0x1f9c:u8{0,1,0x80,0xff},0x1f9d:u8{0,1,0x80,0xff},0x1f9e:u8{0,1,0x80,0xff},0x1fa4:u8{0,1},0x1fa8:u32{0x00a49a80},0x1fac:u8{0,1,0x80,0xff},0x1fb0:u32{0x11111111,0x22222222},0x1fc0:u32{0x18,0x20},0x2018*16/4:f32,0x24a0:u32},0x30*16/4:u32{0,1,0x1234}},nptr[0x88]:{0*20/4:f32[-10..10],0x60*10/4:i32[0..7]},f32[-4..4],i32,i32{=0,1,2}) -> i32; gfields={0x009fa980:u32{=0,1},0x00a49ad4:u32{0x11111111,0x22222222},0x00a49ad8:u32{0,2,4,6,8,16,32},0x00a49470*48/4:f32,0x00a49778*48/4:f32}")
