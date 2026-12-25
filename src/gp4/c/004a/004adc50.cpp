#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#define DAT_VertexCount GP4_GLOBAL(int32_t, 0x00a66230)
#define DAT_VertsPerDrop GP4_GLOBAL(uint8_t, 0x00a6622c)
#define DAT_VBData GP4_GLOBAL(uint8_t*, 0x00a66238)
#define DAT_VB GP4_GLOBAL(IDirect3DVertexBuffer8*, 0x00a66234)
#define DAT_GrayIdx GP4_GLOBAL(uint32_t, 0x00a6623c)
#define F(a) GP4_GLOBAL(float, a)
#define VU(off) (*(uint32_t*)(DAT_VBData + DAT_VertexCount * 32 + (off)))
#define VF(off) (*(float*)(DAT_VBData + DAT_VertexCount * 32 + (off)))

static __forceinline uint32_t NextGray() {
    uint32_t i = DAT_GrayIdx;
    uint32_t g = GP4_ARRAY(uint32_t, 0x0064c230)[i];
    DAT_GrayIdx = (i + 1) & 7;
    return (((g << 8) | g) << 8) | g;
}

// Name: provisional, from gp4-decomp by deoka31 (MIT).
// FUNCTION: GP4 0x004adc50
void __cdecl RainStreak_EmitDropVertices(gp4::Regs* regs) {
    using namespace gp4::x87;
    if (DAT_VertexCount > 0x34c) { regs->eax = 1; return; }
    int level = GP4_GLOBAL(int8_t, 0x00a6c120);
    const uint8_t* cfg = GP4_GLOBAL(uint8_t*, 0x00a69878);
    uint8_t n;
    switch (level) {
    case 3: n = 2; break;
    case 4: n = 2; if (*(const uint32_t*)(cfg + 0x30) > 2) n = 4; break;
    case 5: n = 2; if (*(const uint32_t*)(cfg + 0x30) > 1) n = 4; break;
    default: n = 2; break;
    }
    DAT_VertsPerDrop = n;
    if (level == 4) regs->ecx = *(const uint32_t*)(cfg + 0x30);
    regs->eax = 0;
    if (!DAT_VBData) {
        if (!DAT_VB) return;
        DAT_VB->Lock(0, 0, &DAT_VBData, 0x2000);
        // ecx is what the Lock method leaves behind (0 in the COM model); it survives only when
        // Lock returns no data pointer.
        regs->ecx = 0;
        DAT_VertexCount = 0;
        if (!DAT_VBData) return;
    }
    float x = (float)*(const uint32_t*)(cfg + 0x1c);
    float y = (float)*(const uint32_t*)(cfg + 0x20);
    float width = (float)*(const uint8_t*)(cfg + 0x2f);
    float lookA, lookB;
    gp4::thiscall_<0x0046f5a0, int>(GP4_GLOBAL(void*, 0x00a4fcc8), 0, &lookA, &lookB);
    float look = narrow_f32(fabs(ext_f32(lookA)) + fabs(ext_f32(lookB)));
    float sy = (float)GP4_GLOBAL(int32_t, 0x00934ed0);
    float sx = (float)GP4_GLOBAL(int32_t, 0x00934ecc);
    gp4::cdecl_<0x00516667, int>();
    float speed = narrow_f32(ext_i32(GP4_GLOBAL(int32_t, 0x00a6987c)));
    Ext base;
    if (GP4_GLOBAL(uint8_t, 0x00a6e21c) != 0x80 &&
        !(fcom(ext_f32(speed), ext_f32(F(0x005f0948))) & 0x4100)) {
        Ext t = (ext_f32(speed) - ext_f32(F(0x005f0948))) * ext_f32(F(0x005f0988));
        float t32 = narrow_f32(t);
        base = t * ext_f32(F(0x005f0424)) + ext_f32(F(0x005f0424));
        Ext scale = ext_f32(F(0x005f0570)) - (ext_f32(t32) + ext_f32(t32));
        sy = narrow_f32(ext_f32(sy) * scale);
        sx = narrow_f32(scale * ext_f32(sx));
    } else {
        base = ext_f32(F(0x005f0424));
        sy = narrow_f32(ext_f32(sy) * ext_f32(F(0x005f0570)));
        sx = narrow_f32(ext_f32(sx) * ext_f32(F(0x005f0570)));
    }
    Ext v = ext_f32(F(0x005f0428)) - ext_f32(speed) * ext_f32(F(0x005f04d8)) * ext_f32(look);
    if (!(fcom(ext_f32(F(0x005f0420)), v) & 0x4100)) v = ext_f32(F(0x005f0420));
    Ext r = base * v * ext_f32(width);
    unsigned s = fcom(ext_f32(F(0x005f0448)), r) & 0x500;
    if (s == 0x100 || s == 0x400) r = ext_f32(F(0x005f0448));
    gp4::Regs c{};
    c.st_in = 1;
    set_in_st(c, 0, r);
    gp4::call_regs(0x005daabc, c);
    uint32_t color = (c.eax << 24) | 0xffffff;
    uint32_t tail = color >> 2;

    VF(0) = x;
    if (GP4_GLOBAL(uint32_t, 0x009fa960) != 0) {
        VF(4) = y;
        VU(8) = 0x3f6b851f;
        VU(0xc) = 0x3f800000;
        Ext a = ext_f32(sx) + ext_f32(x);
        VU(0x10) = tail;
        VU(0x14) = 0;
        VF(0x20) = narrow_f32(a);
        float b = narrow_f32(ext_f32(sy) + ext_f32(y));
        VF(0x24) = b;
        VU(0x28) = 0x3f6b851f;
        VU(0x2c) = 0x3f800000;
        VU(0x30) = color;
        uint32_t g = NextGray();
        VU(0x34) = g;
        if (DAT_VertsPerDrop == 4) {
            VF(0x40) = narrow_f32(ext_f32(x) - ext_f32(F(0x005f0428)));
            Ext w;
            if (!(fcom(ext_f32(sx), ext_f32(F(0x005f0420))) & 0x4100)) {
                w = ext_f32(y) - ext_f32(F(0x005f0428));
            } else {
                unsigned q = fcom(ext_f32(sx), ext_f32(F(0x005f0420))) & 0x500;
                w = ext_f32(y);
                if (q == 0x100 || q == 0x400) w = w + ext_f32(F(0x005f0428));
            }
            VF(0x44) = narrow_f32(w);
            a = a - ext_f32(F(0x005f0428));
            VU(0x50) = tail;
            VU(0x48) = 0x3f6b851f;
            VU(0x4c) = 0x3f800000;
            VU(0x54) = 0;
            VF(0x60) = narrow_f32(a);
            unsigned q = fcom(ext_f32(sx), ext_f32(F(0x005f0420))) & 0x500;
            Ext z = ext_f32(b);
            if (!(q == 0x100 || q == 0x400)) z = z - ext_f32(F(0x005f0428));
            VF(0x64) = narrow_f32(z);
            VU(0x68) = 0x3f6b851f;
            VU(0x6c) = 0x3f800000;
            VU(0x70) = color;
            uint32_t g2 = NextGray();
            VU(0x74) = g2;
        }
        regs->ecx = DAT_VertsPerDrop;
        DAT_VertexCount += DAT_VertsPerDrop;
        return;
    }
    VF(4) = y;
    VU(8) = 0x3f800000;
    VU(8) = 0x3f6b851f;
    VU(0xc) = 0x3f800000;
    Ext a = ext_f32(sx) + ext_f32(x);
    VU(0x14) = 0;
    VF(0x20) = narrow_f32(a);
    Ext b = ext_f32(sy) + ext_f32(y);
    VF(0x24) = narrow_f32(b);
    a = a - ext_f32(F(0x005f0428));
    VU(0x28) = 0x3f6b851f;
    VU(0x2c) = 0x3f800000;
    VU(0x30) = color;
    uint32_t g = NextGray();
    VU(0x34) = g;
    VF(0x40) = narrow_f32(a);
    VF(0x44) = narrow_f32(b - ext_f32(F(0x005f0428)));
    VU(0x48) = 0x3f6b851f;
    VU(0x4c) = 0x3f800000;
    VU(0x50) = color;
    uint32_t g2 = NextGray();
    VU(0x54) = g2;
    regs->ecx = g2;
    DAT_VertexCount += 3;
}
GP4_IMPL(0x004adc50, RainStreak_EmitDropVertices, "regs() -> (eax, ecx); gfields={0x00a66230:i32[0..860], 0x00a6c120:u8{=2,3,4,5,6}, 0x00a69878:ptr[0x40]:{*bytes,0x30:u32[0..4]}, 0x00a66238:nptr[0x6c00]:bytes, 0x00a66234:nptr[16]:com=IDirect3DVertexBuffer8, 0x00a6623c:u32[0..7], 0x00a4fcc8:ptr[0xc94]:{0xc84:f32[-3.0..3.0],0xc8c:f32[-3.0..3.0]}, 0x00934ed0:i32[-2000..2000], 0x00934ecc:i32[-2000..2000], 0x00679d30:ptr[0xa0]:bytes, 0x00a6e21c:u8{=0x80,0,1}, 0x009fa960:u32{=0,1}, 0x0064c230*8/4:u32}; globals=fuzz:i32")
