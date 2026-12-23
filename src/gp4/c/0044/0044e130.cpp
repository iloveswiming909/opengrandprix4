#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Self_0044e130 {
    uint8_t  Pad00[0x5c];
    uint32_t Count5c;       // pass count; param_4 >= this -> early out
    float    Scale60;
};
#pragma pack(pop)

#define DAT_005f0424 GP4_GLOBAL(float,    0x005f0424)
#define DAT_005f0448 GP4_GLOBAL(float,    0x005f0448)
#define DAT_005f04d8 GP4_GLOBAL(float,    0x005f04d8)
#define DAT_005f04dc GP4_GLOBAL(float,    0x005f04dc)
#define DAT_005f04e0 GP4_GLOBAL(float,    0x005f04e0)
#define DAT_005f04e4 GP4_GLOBAL(float,    0x005f04e4)
#define DAT_0063e804 GP4_GLOBAL(uint8_t,  0x0063e804)
#define NOISE_009fafb0 GP4_ARRAY(float,   0x009fafb0)
#define DAT_009fb030 GP4_GLOBAL(uint8_t,  0x009fb030)
#define DAT_009fb031 GP4_GLOBAL(uint8_t,  0x009fb031)
#define DAT_009fb348 GP4_GLOBAL(uint32_t, 0x009fb348)
#define DAT_009fb3e4 GP4_GLOBAL(uint32_t, 0x009fb3e4)
#define DAT_009fb3ec GP4_GLOBAL(uint32_t, 0x009fb3ec)
#define DAT_009fb448 GP4_GLOBAL(uint32_t, 0x009fb448)

typedef unsigned long (__stdcall *TimeGetTime_0044e130)();

// ecx = render-state cache block (DAT_009fb3e4) for every queueing callee.
static void QRS_0044e130(uint32_t idx, uint32_t val) {
    gp4::thiscall_<0x0044d290, int>(reinterpret_cast<void*>(DAT_009fb3e4), idx, val);
}
static void TSS_0044e130(uint32_t grp, uint32_t idx, uint32_t val) {
    gp4::thiscall_<0x0044d310, int>(reinterpret_cast<void*>(DAT_009fb3e4), grp, idx, val);
}
static int32_t Ftol_0044e130(const gp4::x87::Ext& v) {
    gp4::Regs f = {};
    f.st_in = 1;
    gp4::x87::set_in_st(f, 0, v);
    gp4::call_regs(0x005daabc, f);
    return static_cast<int32_t>(f.eax);
}
// -1 index -> 0; else texture pointer field of record idx in the +0x24 table.
static uint32_t TexOf_0044e130(int32_t idx) {
    if (idx == -1) {
        return 0;
    }
    return *(uint32_t*)(*(uint32_t*)(DAT_009fb348 + 0x24) + (uint32_t)idx * 0x4c + 0x38);
}
// Texture-slot cache at (block+voff, block+foff); also marks block+0x1fa4.
static void TexCache_0044e130(uint32_t foff, uint32_t voff, uint32_t v) {
    uint32_t b = DAT_009fb3e4;
    if (*(int8_t*)(b + foff) < 0 || *(uint32_t*)(b + voff) != v) {
        *(uint32_t*)(b + voff) = v;
        *(uint8_t*)(b + foff) = 1;
        *(uint8_t*)(b + 0x1fa4) = 1;
    }
}

// FUNCTION: GP4 0x0044e130
void __fastcall FUN_0044e130(Self_0044e130* self, void* /*edx*/, int32_t* batch, int32_t batchCount,
                             int32_t pass) {
    using namespace gp4::x87;
    if (self->Count5c <= (static_cast<uint32_t>(pass) & 0xff)) {
        return;
    }
    int32_t* tab2 = *reinterpret_cast<int32_t**>(DAT_009fb448 + 0x204);
    int32_t* tab1 = *reinterpret_cast<int32_t**>(DAT_009fb448 + 0x20c);
    DAT_009fb3ec = reinterpret_cast<uint32_t>(batch);
    uint32_t rec = 0;
    if (static_cast<uint32_t>(batch[9]) < *(uint32_t*)(DAT_009fb448 + 0x1b0)) {
        rec = *(uint32_t*)(DAT_009fb448 + 0x1b4) + static_cast<uint32_t>(batch[9]) * 0x34;
    }
    const float depth =
        *(float*)(**(uint32_t**)(rec + 8) + *(uint32_t*)(rec + 0xc) * 0x14 + 0x10);
    if (depth <= DAT_005f04e4) {
        DAT_0063e804 = 0;
        return;
    }
    const uint32_t previous = *(uint32_t*)(DAT_009fb3e4 + 0x24a0);
    *(uint32_t*)(DAT_009fb3e4 + 0x24a0) = reinterpret_cast<uint32_t>(self);
    if (previous != reinterpret_cast<uint32_t>(self)) {
        QRS_0044e130(0x8d, 1);
        QRS_0044e130(0x91, 1);
        QRS_0044e130(0x93, 0);
        QRS_0044e130(0x92, 0);
        QRS_0044e130(0x94, 0);
        TSS_0044e130(0, 0xb, 0);
        TSS_0044e130(0, 2, 2);
        TSS_0044e130(0, 1, 4);
        TSS_0044e130(0, 3, 3);
        TSS_0044e130(0, 0xd, 1);
        TSS_0044e130(0, 0xe, 1);
        TSS_0044e130(0, 5, 2);
        TSS_0044e130(0, 4, 4);
        TSS_0044e130(0, 6, 3);
        TSS_0044e130(1, 0xb, 0);
        TSS_0044e130(1, 2, 0);
        TSS_0044e130(1, 1, 3);
        TSS_0044e130(1, 3, 1);
        TSS_0044e130(1, 5, 2);
        TSS_0044e130(1, 4, 4);
        TSS_0044e130(1, 6, 3);
        float m[16];
        m[14] = 0.0f;
        m[13] = 0.0f;
        m[12] = 0.0f;
        m[11] = 0.0f;
        m[9] = 0.0f;
        m[8] = 0.0f;
        m[7] = 0.0f;
        m[6] = 0.0f;
        m[4] = 0.0f;
        m[3] = 0.0f;
        m[2] = 0.0f;
        m[1] = 0.0f;
        m[15] = 1.0f;
        m[10] = 1.0f;
        m[5] = 1.0f;
        m[0] = 1.0f;
        if (DAT_009fb031 == 0) {
            float* p = NOISE_009fafb0;
            do {
                const int r = gp4::cdecl_<0x005db0e7, int>();
                *p = narrow_f32(ext_i32(r) * ext_f32(DAT_005f04e0));
                p++;
            } while (reinterpret_cast<int32_t>(p) < 0x009fb030);
            DAT_009fb031 = 1;
        }
        const uint32_t t = (GP4_IAT(TimeGetTime_0044e130, 0x005f036c)() >> 3) & 0x1f;
        m[9] = narrow_f32(ext_f32(NOISE_009fafb0[t]) * ext_f32(DAT_005f04dc) - ext_f32(DAT_005f04d8));
        const Ext v = ext_f32(NOISE_009fafb0[(t + 8) & 0x1f]) * ext_f32(DAT_005f04dc) -
                      ext_f32(DAT_005f04d8);
        m[0] = narrow_f32((ext_f32(m[0]) - ext_f32(self->Scale60) * ext_f32(DAT_005f0424)) +
                          ext_f32(DAT_005f0424));
        m[8] = narrow_f32(v - ext_f32(self->Scale60));
        IDirect3DDevice8* dev = *reinterpret_cast<IDirect3DDevice8**>(DAT_009fb3e4 + 8);
        dev->SetTransform(0x10, reinterpret_cast<const D3DMATRIX*>(m));
        TSS_0044e130(0, 0x18, 2);
        QRS_0044e130(0x2f, 8);
        QRS_0044e130(0x1d, 0);
        gp4::thiscall_<0x0044cb50, int>(reinterpret_cast<void*>(DAT_009fb3e4));
        TSS_0044e130(2, 1, 1);
        TSS_0044e130(2, 4, 1);
        QRS_0044e130(0xf, 0);
        TSS_0044e130(1, 0x18, 0);
        QRS_0044e130(0x13, 5);
        QRS_0044e130(0x14, 6);
        const uint32_t b = DAT_009fb3e4;
        if (*(int8_t*)(b + 0x1f9e) < 0 || *(uint32_t*)(b + 0x1f84) != 0) {
            *(uint32_t*)(b + 0x1f84) = 0;
            *(uint8_t*)(b + 0x1f9e) = 1;
            *(uint8_t*)(b + 0x1fa4) = 1;
        }
    }
    {
        const uint32_t f =
            static_cast<uint32_t>(Ftol_0044e130(ext_f32(depth) * ext_f32(DAT_005f0448)));
        QRS_0044e130(0x3c, (((f << 8 | f) << 8) | f) << 8 | f);
    }
    int32_t mi = tab2[batch[8]];
    uint32_t mat = 0;
    if (mi != -1) {
        mat = *(uint32_t*)(DAT_009fb348 + 0x28) + 4 + static_cast<uint32_t>(mi) * 0x54;
    }
    {
        const uint32_t b = DAT_009fb3e4;
        if (*(int8_t*)(b + 0x1fac) < 0 || *(uint32_t*)(b + 0x1fa8) != mat) {
            *(uint32_t*)(b + 0x1fa8) = mat;
            *(uint8_t*)(b + 0x1fac) = 1;
        }
    }
    QRS_0044e130(0x1b, 1);
    QRS_0044e130(0x13, 5);
    QRS_0044e130(0x14, 6);
    TexCache_0044e130(0x1f9c, 0x1f7c, TexOf_0044e130(tab1[batch[0]]));
    TexCache_0044e130(0x1f9d, 0x1f80, TexOf_0044e130(tab1[batch[0]]));
    DAT_0063e804 = 1;
    DAT_009fb030 = 1;
    if (batchCount != 0) {
        int32_t* p = reinterpret_cast<int32_t*>(DAT_009fb3ec);
        uint32_t total = 0;
        uint32_t mn = 0xffffffff;
        uint32_t mx = 0;
        const int32_t first = p[0xb];
        int32_t n = batchCount;
        do {
            total += static_cast<uint32_t>(p[0xc]);
            const uint32_t v = static_cast<uint32_t>(p[0xd]);
            if (v < mn) {
                mn = v;
            }
            const uint32_t endv = v + static_cast<uint32_t>(p[0xe]);
            if (endv > mx) {
                mx = endv;
            }
            p += 0x10;
            DAT_009fb3ec = reinterpret_cast<uint32_t>(p);
            n = n - 1;
        } while (n != 0);
        const uint32_t engine = DAT_009fb3e4;
        gp4::thiscall_<0x0044d440, int>(reinterpret_cast<void*>(engine));
        IDirect3DDevice8* dev = *reinterpret_cast<IDirect3DDevice8**>(engine + 8);
        dev->DrawIndexedPrimitive(4, mn, mx - mn, static_cast<uint32_t>(first) * 3, total);
    }
}
GP4_IMPL(0x0044e130, FUN_0044e130,
         "thiscall(ptr[0x70]:{0x5c:u32{=0,1,2,3}, 0x60:f32[0..1]}, ptr[0x100]:{0:i32{=0,1}, 0x20:u32[0..1], 0x24:u32[0..3], 0x2c:i32[0..4], 0x30*2/0x40:i32[0..300], 0x34*2/0x40:i32[0..300], 0x38*2/0x40:i32[0..300]}, i32{=0,1,2}, i32{=0,1,2,3}) -> void; cases=1500; comfail=off; gfields={0x009fb3e4:ptr[0x24a4]:{8:ptr[0x10]:com=IDirect3DDevice8, 0x1f7c:nptr[0x50]:bytes, 0x1f80:nptr[0x50]:bytes, 0x1f84:nptr[0x50]:bytes, 0x1f9c:u8{=0,1,0x80}, 0x1f9d:u8{=0,1,0x80}, 0x1f9e:u8{=0,1,0x80}, 0x1fa4:u8{=0,1,0x80}, 0x1fa8:nptr[0x50]:bytes, 0x1fac:u8{=0,1,0x80}, 0x24a0:u32}, 0x009fb448:ptr[0x210]:{0x1b0:u32{=4,6}, 0x1b4:ptr[0x120]:{8*4/0x34:ptr[0x10]:{0:ptr[0x60]:{0x10*4/0x14:f32[-1..3]}}, 0xc*4/0x34:i32[0..3]}, 0x204:ptr[0x10]:{0*4/4:i32{=-1,0,1,2}}, 0x20c:ptr[0x10]:{0*4/4:i32{=-1,0,1,2}}}, 0x009fb348:ptr[0x2c]:{0x24:ptr[0x140]:{0x38*4/0x4c:nptr[0x50]:bytes}, 0x28:ptr[0xe0]:bytes}, 0x009fafb0*32/4:f32[0..1], 0x009fb031:u8{=0,1}}")
