#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#define DAT_005f0448 GP4_GLOBAL(float, 0x005f0448)
#define DAT_0063f404 GP4_GLOBAL(int32_t, 0x0063f404)
#define DAT_0063f408 GP4_GLOBAL(uint8_t, 0x0063f408)
#define DAT_009fa9ec GP4_GLOBAL(uint32_t, 0x009fa9ec)
#define DAT_009fb348 GP4_GLOBAL(uint8_t*, 0x009fb348)
#define DAT_009fb3e4 GP4_GLOBAL(uint8_t*, 0x009fb3e4)
#define DAT_009fb3ec GP4_GLOBAL(uint8_t*, 0x009fb3ec)
#define DAT_009fb448 GP4_GLOBAL(uint8_t*, 0x009fb448)
#define DAT_009fb4a4 GP4_GLOBAL(uint32_t, 0x009fb4a4)
#define DAT_009fb4a8 GP4_GLOBAL(uint32_t, 0x009fb4a8)
#define DAT_009fb4ac GP4_GLOBAL(uint32_t, 0x009fb4ac)

static int32_t QueueRS(uint8_t* eng, int32_t state, int32_t value) {
    return gp4::thiscall_<0x0044d290, int32_t>(eng, state, value);
}

static void SetTSS(uint8_t* eng, uint32_t stage, uint32_t type, uint32_t value) {
    gp4::Regs r{};
    r.ecx = reinterpret_cast<uint32_t>(eng);
    gp4::call_regs_stdcall(0x0044d310, r, {stage, type, value});
}

static uint32_t Gray(uint32_t v) {
    uint32_t g = (v << 8) | v;
    g = (g << 8) | v;
    return (g << 8) | v;
}

// Per-primitive render setup: rebinds the draw context, refreshes the matrix/texture
// cache entries for the job record, picks the alpha-blend state from the texture
// record flags, then flushes the state cache and issues one indexed draw covering
// the `count` records that follow the job.
// FUNCTION: GP4 0x0045fb70
int32_t __fastcall FUN_0045fb70(uint8_t* self, void* /*edx*/, uint8_t* job, int32_t count,
                               uint32_t flags) {
    if ((flags & 0xff) >= *reinterpret_cast<uint32_t*>(self + 0x5c))
        return static_cast<int32_t>(flags & 0xff);
    uint8_t* eng = DAT_009fb3e4;
    const bool changed = *reinterpret_cast<uint8_t**>(eng + 0x24a0) != self;
    *reinterpret_cast<uint8_t**>(eng + 0x24a0) = self;
    if (changed) {
        QueueRS(eng, 0x8d, 0);
        QueueRS(eng, 0x89, 0);
        QueueRS(eng, 0x1d, 0);
        QueueRS(eng, 0x18, 1);
        QueueRS(eng, 0x19, 7);
        QueueRS(eng, 0x1b, 1);
        SetTSS(eng, 0, 0xd, 1);
        SetTSS(eng, 0, 0xe, 1);
        QueueRS(eng, 0x80, 0);
        gp4::thiscall_<0x0044cb50, int32_t>(eng);
        SetTSS(eng, 0, 0xb, 0);
        SetTSS(eng, 1, 1, 1);
        SetTSS(eng, 1, 4, 1);
        if ((eng[0x1f9d] & 0x80) != 0 || *reinterpret_cast<int32_t*>(eng + 0x1f80) != 0) {
            *reinterpret_cast<int32_t*>(eng + 0x1f80) = 0;
            eng[0x1f9d] = 1;
            eng[0x1fa4] = 1;
        }
        QueueRS(eng, 0x2f, 8);
        SetTSS(eng, 0, 0x18, 0);
        DAT_0063f404 = 2;
    }
    DAT_009fb3ec = job;
    uint8_t* root = DAT_009fb448;
    const int32_t t0 = reinterpret_cast<int32_t*>(*reinterpret_cast<uint8_t**>(root + 0x204))[*reinterpret_cast<int32_t*>(job + 0x20)];
    const int32_t t1 = reinterpret_cast<int32_t*>(*reinterpret_cast<uint8_t**>(root + 0x20c))[*reinterpret_cast<int32_t*>(job)];
    uint32_t mat = 0;
    if (t0 != -1)
        mat = reinterpret_cast<uint32_t>(*reinterpret_cast<uint8_t**>(DAT_009fb348 + 0x28) + 4 + t0 * 0x54);
    if ((eng[0x1fac] & 0x80) != 0 || *reinterpret_cast<uint32_t*>(eng + 0x1fa8) != mat) {
        *reinterpret_cast<uint32_t*>(eng + 0x1fa8) = mat;
        eng[0x1fac] = 1;
    }
    int32_t tex = 0;
    if (t1 != -1)
        tex = *reinterpret_cast<int32_t*>(*reinterpret_cast<uint8_t**>(DAT_009fb348 + 0x24) + 0x38 + t1 * 0x4c);
    if ((eng[0x1f9c] & 0x80) != 0 || *reinterpret_cast<int32_t*>(eng + 0x1f7c) != tex) {
        *reinterpret_cast<int32_t*>(eng + 0x1f7c) = tex;
        eng[0x1f9c] = 1;
        eng[0x1fa4] = 1;
    }
    if (DAT_0063f408 != 0) {
        if (DAT_009fa9ec != 0)
            SetTSS(eng, 0, 0x14, DAT_009fb4a8);
        if ((DAT_0063f408 & 2) != 0 && DAT_009fa9ec != 0) {
            gp4::thiscall_<0x0044d3f0, int32_t>(eng, 0, 0x13, &DAT_009fb4ac);
            SetTSS(eng, 0, 0x13, DAT_009fb4a4);
        }
    }
    const uint32_t i9 = *reinterpret_cast<uint32_t*>(job + 0x24);
    uint8_t* p44 = nullptr;
    if (i9 < *reinterpret_cast<uint32_t*>(root + 0x1b0))
        p44 = *reinterpret_cast<uint8_t**>(root + 0x1b4) + i9 * 0x34;
    const int32_t v0 = *reinterpret_cast<int32_t*>(p44 + 0xc);
    const float* farr = *reinterpret_cast<float**>(*reinterpret_cast<uint8_t**>(p44 + 8));
    const float f = farr[v0 * 5 + 4];
    gp4::Regs c{};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, gp4::x87::ext_f32(f) *
                                gp4::x87::ext_f32(*reinterpret_cast<float*>(self + 0x64)) *
                                gp4::x87::ext_f32(DAT_005f0448));
    gp4::call_regs(0x005daabc, c);
    uint32_t alpha = c.eax;
    uint8_t* texrec = nullptr;
    if (t1 != -1)
        texrec = *reinterpret_cast<uint8_t**>(DAT_009fb348 + 0x24) + t1 * 0x4c;
    if (t1 == -1 || (texrec[0x20] == 0 && texrec[0x21] == 0)) {
        alpha = 0xff - alpha;
        QueueRS(eng, 0x3c, static_cast<int32_t>(Gray(alpha)));
        if (DAT_0063f404 != 1) {
            DAT_0063f404 = 1;
            QueueRS(eng, 0xf, 0);
            QueueRS(eng, 0x13, 1);
            QueueRS(eng, 0x14, 3);
            SetTSS(eng, 0, 2, 3);
            SetTSS(eng, 0, 1, 7);
            SetTSS(eng, 0, 3, 2);
            SetTSS(eng, 0, 5, 2);
            SetTSS(eng, 0, 4, 2);
            SetTSS(eng, 0, 6, 0);
            SetTSS(eng, 1, 1, 1);
            SetTSS(eng, 1, 4, 1);
        }
    } else {
        QueueRS(eng, 0x3c, static_cast<int32_t>(Gray(alpha)));
        if (DAT_0063f404 != 0) {
            DAT_0063f404 = 0;
            QueueRS(eng, 0xf, 1);
            QueueRS(eng, 0x13, 5);
            QueueRS(eng, 0x14, 6);
            SetTSS(eng, 0, 2, 2);
            SetTSS(eng, 0, 1, 2);
            SetTSS(eng, 0, 3, 0);
            SetTSS(eng, 0, 5, 2);
            SetTSS(eng, 0, 4, 4);
            SetTSS(eng, 0, 6, 3);
            SetTSS(eng, 1, 1, 1);
            SetTSS(eng, 1, 4, 1);
        }
    }
    int32_t result = 0;
    if (count != 0) {
        uint8_t* p = DAT_009fb3ec;
        const uint32_t start3 = *reinterpret_cast<uint32_t*>(p + 0x2c);
        uint32_t sum = 0;
        uint32_t mn = 0xffffffff;
        uint32_t mx = 0;
        int32_t n = count;
        do {
            sum += *reinterpret_cast<uint32_t*>(p + 0x30);
            const uint32_t y = *reinterpret_cast<uint32_t*>(p + 0x34);
            if (y < mn) mn = y;
            const uint32_t h = *reinterpret_cast<uint32_t*>(p + 0x38);
            if (y + h > mx) mx = y + h;
            p += 0x40;
            DAT_009fb3ec = p;
        } while (--n != 0);
        gp4::Regs fr{};
        fr.ecx = reinterpret_cast<uint32_t>(eng);
        gp4::call_regs(0x0044d440, fr);
        IDirect3DDevice8* dev = *reinterpret_cast<IDirect3DDevice8**>(eng + 8);
        result = dev->DrawIndexedPrimitive(4, mn, mx - mn, start3 * 3, sum);
    }
    if (DAT_0063f408 == 0)
        return static_cast<int32_t>(static_cast<uint32_t>(result) & 0xffffff00u);
    if ((DAT_0063f408 & 2) != 0 && DAT_009fa9ec != 0)
        SetTSS(eng, 0, 0x13, DAT_009fb4ac);
    SetTSS(eng, 0, 0x14, 0);
    return 0;
}
GP4_IMPL(0x0045fb70, FUN_0045fb70,
         "thiscall(ptr[0x100]:{0x5c:u32{=0,1,2,64,255,256}, 0x64:f32{=0.25,1.0,4.0}}, ptr[0x100]:{*bytes, 0:i32[0..2], 0x20:i32[0..2], 0x24:i32[0..3], 0x2c:u32[0..4], 0x30*3/0x40:u32[0..8], 0x34*3/0x40:u32[0..16], 0x38*3/0x40:u32[0..8]}, i32{=0,1,2,3}, i32[0..511]) -> i32; gfields={0x0063f404:i32{=0,1,2}, 0x0063f408:u8{0,1,2,3}, 0x009fa9ec:u32{=0,1}, 0x009fb348:ptr[0x160]:{0x24:ptr[0x100]:{0x20*3/0x4c:u8{=0,1}, 0x21*3/0x4c:u8{=0,1}, 0x38*3/0x4c:nptr[16]:com=IDirect3DTexture8}, 0x28:ptr[0x120]:bytes}, 0x009fb3e4:ptr[0x2500]:{8:ptr[16]:com=IDirect3DDevice8, 0x34*8/4:i32{=0,1,2}, 0x434*8/1:u8, 0x574*8/1:u8{0xff,0xff,0,1,2}, 0x674*8/8:i32{=0,1,2}, 0x678*8/8:u8[0..7], 0xe74:u8[0..64], 0xe78*0x40/4:u32{=0,1,2}, 0x1278*0x40/1:u8{=0,0x80}, 0x1378*0x40/4:i32{=0xffffffff,0,1,2}, 0x1778*4/8:i32{=0,1,2}, 0x177c*4/8:u8{=0,1}, 0x177d*4/8:u8[0..31], 0x1f78:u8{=0,1,2,3}, 0x1f7c*8/4:nptr[16]:com=IDirect3DTexture8, 0x1f80:i32{=0,1}, 0x1f9c*8/1:u8{=0,1,0x80}, 0x1f9d:u8{=0,1,0x80}, 0x1fa4:u8{=0,1}, 0x1fa8:nptr[0x44]:bytes, 0x1fac:u8{=0,1,0x80}, 0x24a0:u32{=0}}, 0x009fb448:ptr[0x220]:{0x1b0:u32{=4}, 0x1b4:ptr[0xd0]:{0x8*4/0x34:ptr[4]:{0:ptr[0x60]:f32}, 0xc*4/0x34:u32[0..3]}, 0x204:ptr[0x40]:{0*8/4:i32{=0xffffffff,0,1}}, 0x20c:ptr[0x40]:{0*8/4:i32{=0xffffffff,0,1}}}, 0x009fb4a4:u32{=0,1,2}, 0x009fb4a8:u32{=0,1,2}, 0x009fb4ac:u32{=0,1,2}}")
