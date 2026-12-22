#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#define DAT_009fb448 GP4_GLOBAL(uint8_t*, 0x009fb448)
#define DAT_009fb348 GP4_GLOBAL(uint8_t*, 0x009fb348)
#define DAT_009fb3e4 GP4_GLOBAL(uint8_t*, 0x009fb3e4)
#define DAT_009fb3ec GP4_GLOBAL(uint8_t*, 0x009fb3ec)
#define DAT_009fa97c GP4_GLOBAL(uint32_t, 0x009fa97c)
#define DAT_005f0448 GP4_GLOBAL(float, 0x005f0448)

static int32_t QueueRS(uint8_t* eng, int32_t state, int32_t value) {
    return gp4::thiscall_<0x0044d290, int32_t>(eng, state, value);
}

static void SetTSS(uint8_t* eng, uint32_t stage, uint32_t type, uint32_t value) {
    gp4::Regs r{};
    r.ecx = reinterpret_cast<uint32_t>(eng);
    gp4::call_regs_stdcall(0x0044d310, r, {stage, type, value});
}

// Per-primitive render-state setup: rebinds the draw context (self), queues the
// material/texture state for the job record at DAT_009fb3ec, then flushes the
// state cache and issues an indexed draw call when `count` primitives follow.
// FUNCTION: GP4 0x0044e7e0
int32_t __fastcall D3DEngine_BindJobAndDraw(uint8_t* self, void* /*edx*/, uint8_t* job, int32_t count, uint32_t flags) {
    if ((flags & 0xff) >= *reinterpret_cast<uint32_t*>(self + 0x5c))
        return flags & 0xff;
    DAT_009fb3ec = job;
    uint8_t* root = DAT_009fb448;
    int32_t* tblA = *reinterpret_cast<int32_t**>(root + 0x204);
    int32_t* tblB = *reinterpret_cast<int32_t**>(root + 0x20c);
    uint8_t* eng = DAT_009fb3e4;
    const bool changed = *reinterpret_cast<uint8_t**>(eng + 0x24a0) != self;
    *reinterpret_cast<uint8_t**>(eng + 0x24a0) = self;
    if (changed) {
        QueueRS(eng, 0x8d, 1);
        QueueRS(eng, 0x91, 1);
        QueueRS(eng, 0x93, 0);
        QueueRS(eng, 0x92, 0);
        QueueRS(eng, 0x94, 0);
        if ((eng[0x1f9d] & 0x80) != 0 || *reinterpret_cast<int32_t*>(eng + 0x1f80) != 0) {
            *reinterpret_cast<int32_t*>(eng + 0x1f80) = 0;
            eng[0x1f9d] = 1;
            eng[0x1fa4] = 1;
        }
        SetTSS(eng, 0, 0xb, 0);
        SetTSS(eng, 0, 2, 2);
        SetTSS(eng, 0, 1, 2);
        SetTSS(eng, 0, 3, 0);
        SetTSS(eng, 0, 5, 2);
        SetTSS(eng, 0, 4, 2);
        SetTSS(eng, 1, 1, 1);
        SetTSS(eng, 1, 4, 1);
        QueueRS(eng, 0x18, 1);
        QueueRS(eng, 0x19, 7);
        QueueRS(eng, 0x1b, 1);
        QueueRS(eng, 0x2f, 0);
        SetTSS(eng, 0, 0xd, 3);
        SetTSS(eng, 0, 0xe, 3);
        QueueRS(eng, 0x1d, 0);
        SetTSS(eng, 0, 0x18, 0);
        SetTSS(eng, 0, 0xd, 1);
        SetTSS(eng, 0, 0xe, 1);
        QueueRS(eng, 0x80, 0);
        QueueRS(eng, 0x89, 0);
        QueueRS(eng, 0x1c, 0);
    }
    QueueRS(eng, 0x89, 0);
    uint32_t bound = *reinterpret_cast<uint32_t*>(root + 0x1b0);
    uint32_t i9 = *reinterpret_cast<uint32_t*>(job + 0x24);
    uint8_t* p44 = nullptr;
    if (i9 < bound)
        p44 = *reinterpret_cast<uint8_t**>(root + 0x1b4) + i9 * 0x34;
    int32_t v0 = *reinterpret_cast<int32_t*>(p44 + 0xc);
    float* farr = *reinterpret_cast<float**>(*reinterpret_cast<uint8_t**>(p44 + 8));
    float f = farr[v0 * 5 + 4];
    gp4::Regs c{};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, gp4::x87::ext_f32(f) * gp4::x87::ext_f32(DAT_005f0448));
    gp4::call_regs(0x005daabc, c);
    uint32_t alpha = c.eax;
    int32_t t0 = tblA[*reinterpret_cast<int32_t*>(job + 0x20)];
    int32_t t1 = tblB[*reinterpret_cast<int32_t*>(job)];
    uint8_t* m348 = DAT_009fb348;
    uint32_t mat = 0;
    if (t0 != -1)
        mat = reinterpret_cast<uint32_t>(*reinterpret_cast<uint8_t**>(m348 + 0x28) + 4 + t0 * 0x54);
    if ((eng[0x1fac] & 0x80) != 0 || *reinterpret_cast<uint32_t*>(eng + 0x1fa8) != mat) {
        *reinterpret_cast<uint32_t*>(eng + 0x1fa8) = mat;
        eng[0x1fac] = 1;
    }
    int32_t tex = 0;
    if (t1 != -1)
        tex = *reinterpret_cast<int32_t*>(*reinterpret_cast<uint8_t**>(m348 + 0x24) + 0x38 + t1 * 0x4c);
    if ((eng[0x1f9c] & 0x80) != 0 || *reinterpret_cast<int32_t*>(eng + 0x1f7c) != tex) {
        *reinterpret_cast<int32_t*>(eng + 0x1f7c) = tex;
        eng[0x1f9c] = 1;
        eng[0x1fa4] = 1;
    }
    uint32_t packed = (alpha << 8) | alpha;
    packed = (packed << 8) | alpha;
    packed = (packed << 8) | alpha;
    QueueRS(eng, 0x3c, packed);
    uint8_t* base24 = *reinterpret_cast<uint8_t**>(m348 + 0x24);
    if (t1 == -1 || (base24[t1 * 0x4c + 0x20] == 0 && base24[t1 * 0x4c + 0x21] == 0)) {
        QueueRS(eng, 0xf, 0);
        QueueRS(eng, 0x13, 2);
        QueueRS(eng, 0x14, 2);
        SetTSS(eng, 0, 2, 2);
        SetTSS(eng, 0, 1, 4);
        SetTSS(eng, 0, 3, 3);
        SetTSS(eng, 0, 5, 2);
        SetTSS(eng, 0, 4, 2);
    } else {
        QueueRS(eng, 0xf, 1);
        QueueRS(eng, 0x13, 1);
        QueueRS(eng, 0x14, 6);
        SetTSS(eng, 0, 5, 2);
        uint32_t u8v;
        if (DAT_009fa97c == 0) {
            SetTSS(eng, 0, 4, 2);
            u8v = 0;
        } else {
            SetTSS(eng, 0, 4, 4);
            u8v = 3;
        }
        SetTSS(eng, 0, 6, u8v);
        SetTSS(eng, 0, 2, 2);
        SetTSS(eng, 0, 1, 2);
        SetTSS(eng, 0, 3, 0);
    }
    int32_t ret = gp4::thiscall_<0x0044cb50, int32_t>(eng);
    if (count == 0)
        return ret;
    uint8_t* r2 = DAT_009fb3ec;
    uint32_t cnt3 = *reinterpret_cast<uint32_t*>(r2 + 0x2c);
    uint32_t sum = 0, mn = 0xffffffff, mx = 0;
    int32_t n = count;
    do {
        sum += *reinterpret_cast<uint32_t*>(r2 + 0x30);
        uint32_t y = *reinterpret_cast<uint32_t*>(r2 + 0x34);
        if (y < mn) mn = y;
        uint32_t h = *reinterpret_cast<uint32_t*>(r2 + 0x38);
        if (y + h > mx) mx = y + h;
        r2 += 0x40;
        DAT_009fb3ec = r2;
    } while (--n);
    gp4::Regs fr{};
    fr.ecx = reinterpret_cast<uint32_t>(eng);
    gp4::call_regs(0x0044d440, fr);
    IDirect3DDevice8* dev = *reinterpret_cast<IDirect3DDevice8**>(eng + 8);
    return dev->DrawIndexedPrimitive(4, mn, mx - mn, cnt3 * 3, sum);
}
GP4_IMPL(0x0044e7e0, D3DEngine_BindJobAndDraw, "thiscall(ptr[0x100]:{0x5c:u32{=0,1,2,64,255,256}}, ptr[0x100]:{*bytes, 0:i32[0..2], 0x20:i32[0..2], 0x24:i32[0..3], 0x2c:u32[0..4], 0x30*3/0x40:u32[0..8], 0x34*3/0x40:u32[0..16], 0x38*3/0x40:u32[0..8]}, i32{=0,1,2,3}, i32[0..511]) -> i32; gfields={0x009fb448:ptr[0x220]:{0x1b0:u32{=4}, 0x1b4:ptr[0xd0]:{0x8*4/0x34:ptr[4]:{0:ptr[0x60]:f32}, 0xc*4/0x34:u32[0..3]}, 0x204:ptr[0x40]:{0*8/4:i32{=0xffffffff,0,1}}, 0x20c:ptr[0x40]:{0*8/4:i32{=0xffffffff,0,1}}}, 0x009fb348:ptr[0x160]:{0x24:ptr[0x100]:{0x20*3/0x4c:u8{=0,1}, 0x21*3/0x4c:u8{=0,1}, 0x38*3/0x4c:nptr[16]:com=IDirect3DTexture8}, 0x28:ptr[0x120]:bytes}, 0x009fb3e4:ptr[0x2500]:{8:ptr[16]:com=IDirect3DDevice8, 0x34*8/4:i32{=0,1,2}, 0x434*8/1:u8, 0x574*8/1:u8{0xff,0xff,0,1,2}, 0x674*8/8:i32{=0,1,2}, 0x678*8/8:u8[0..7], 0xe74:u8[0..64], 0xe78*0x40/4:u32{=0,1,2}, 0x1278*0x40/1:u8{=0,0x80}, 0x1378*0x40/4:i32{=0xffffffff,0,1,2}, 0x1778*4/8:i32{=0,1,2}, 0x177c*4/8:u8{=0,1}, 0x177d*4/8:u8[0..31], 0x1f78:u8{=0,1,2,3}, 0x1f7c*8/4:nptr[16]:com=IDirect3DTexture8, 0x1f80:i32{=0,1}, 0x1f9c*8/1:u8{=0,1}, 0x1f9d:u8{=0,1,0x80}, 0x1fa4:u8{=0,1}, 0x1fa8:nptr[0x44]:bytes, 0x1fac:u8{=0,1,0x80}, 0x24a0:u32{=0}}, 0x009fa97c:u32[0..1]}")
