#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct RevVertex { float x, y, z, rhw; uint32_t diffuse; float u, v; };
struct RevOverlay {
    uint8_t* engine;
    uint8_t Unknown04[0x24];
    int32_t textureId;       // 0x28
    uint8_t Unknown2c[0x38];
    RevVertex* cursor;       // 0x64
    float widthScale;        // 0x68
    uint8_t Unknown6c[0xddc];
    int32_t triangles;       // 0xe48
};
#pragma pack(pop)

#define SCREEN_X GP4_GLOBAL(uint32_t, 0x00a532b4)
#define SCREEN_Y GP4_GLOBAL(uint32_t, 0x00a532b8)
#define SCREEN_SCALE GP4_GLOBAL(uint32_t, 0x00a532bc)
#define SCREEN_RADIUS GP4_GLOBAL(uint32_t, 0x00a532c0)
#define ASPECT GP4_GLOBAL(float, 0x00a678ac)

using gp4::x87::Ext;

static Ext F(float v) { return gp4::x87::ext_f32(v); }
static Ext U(uint32_t v) { return gp4::x87::ext_i64((int64_t)v); }
static float N(Ext v) { return gp4::x87::narrow_f32(v); }
static bool Below(Ext a, float b) { return (gp4::x87::fcom(a, F(b)) & 0x100) != 0; }
static float TexCoord(Ext t) {
    return N((t * gp4::x87::ext(GP4_GLOBAL(double, 0x005f0c28)) +
              gp4::x87::ext(GP4_GLOBAL(double, 0x005f0c20))) *
             gp4::x87::ext(GP4_GLOBAL(double, 0x005f0b88)));
}
static __forceinline void Emit(RevOverlay* self, const RevVertex& vtx) {
    *self->cursor = vtx;
    self->cursor++;
}
static __forceinline RevVertex Vtx(float x, float y, float u, float v) {
    RevVertex r;
    r.x = x; r.y = y; r.z = 0.0f; r.rhw = 1.0f; r.diffuse = 0; r.u = u; r.v = v;
    return r;
}
static __forceinline void Stage(RevOverlay* self, int type, int value) {
    gp4::thiscall_<0x0044d310, void>(self->engine, 0, type, value);
}

// FUNCTION: GP4 0x004c2d50
void __fastcall CGP4TVOverlay_AddRevDialFan(RevOverlay* self, void* /*edx*/, float x, float y, uint32_t revs) {
    {
        Ext off = U(SCREEN_SCALE) * F(GP4_GLOBAL(float, 0x005f0c44));
        GP4_GLOBAL(float, 0x00a678f8) = N(F(x) - off);
        GP4_GLOBAL(float, 0x00a678f4) = N(F(y) - off);
    }
    gp4::Regs c = {};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, U(revs) * F(GP4_GLOBAL(float, 0x005f0c40)));
    gp4::call_regs(0x005daabc, c);
    uint32_t steps = c.eax;

    Stage(self, 4, 2);
    Stage(self, 5, 2);
    Stage(self, 6, 0);
    Stage(self, 1, 2);
    Stage(self, 2, 2);
    Stage(self, 3, 0);

    uint8_t* engine = self->engine;
    int32_t texture = self->textureId;
    if ((int8_t)engine[0x1f9c] < 0 || *(int32_t*)(engine + 0x1f7c) != texture) {
        *(int32_t*)(engine + 0x1f7c) = texture;
        engine[0x1f9c] = 1;
        engine[0x1fa4] = 1;
    }

    const float radius = N(U(SCREEN_RADIUS) * F(GP4_GLOBAL(float, 0x005f0bfc)));
    const float width = N(U(SCREEN_SCALE) * F(GP4_GLOBAL(float, 0x005f0bfc)) * F(self->widthScale));

    Ext angle = U(steps) * F(GP4_GLOBAL(float, 0x005f084c)) * F(GP4_GLOBAL(float, 0x005f0c3c)) +
                F(GP4_GLOBAL(float, 0x005f04bc));
    {
        Ext rel = angle - F(GP4_GLOBAL(float, 0x005f04bc));
        if (!Below(rel, GP4_GLOBAL(float, 0x005f0c38))) {
            if (!Below(rel, GP4_GLOBAL(float, 0x005f0c34)))
                angle = F(GP4_GLOBAL(float, 0x005f0c30));
            Ext ox = U(SCREEN_X);
            const float outerX = N(F(ASPECT) * F(width) + ox + F(x));
            const float oy = N(U(SCREEN_Y));
            const float outerY = N(F(y) - F(radius) + F(oy));
            const float cx = N(F(x) + ox);
            const float cy = N(F(oy) + F(y));
            Ext cs = gp4::x87::fcos(angle);
            const float csf = N(cs);
            const float px = N(cs * F(radius) * F(ASPECT) + ox + F(x));
            Ext sn = gp4::x87::fsin(angle);
            const float py = N(F(radius) * sn + F(oy) + F(y));
            const float tu = TexCoord(F(csf));
            const float tv = TexCoord(sn);
            Emit(self, Vtx(cx, cy, 0.3125f, 0.3125f));
            Emit(self, Vtx(px, py, tu, tv));
            Emit(self, Vtx(outerX, outerY, 0.6171875f, 0.0078125f));
            self->triangles++;
            angle = F(GP4_GLOBAL(float, 0x005f0c34));
        }
    }
    {
        Ext rel = angle - F(GP4_GLOBAL(float, 0x005f04bc));
        if (!Below(rel, GP4_GLOBAL(float, 0x005f0c1c))) {
            if (!Below(rel, GP4_GLOBAL(float, 0x005f0c38)))
                angle = F(GP4_GLOBAL(float, 0x005f0c34));
            Ext ox = U(SCREEN_X);
            const float outerX = N(F(x) - F(ASPECT) * F(width) + ox);
            const float oy = N(U(SCREEN_Y));
            const float outerY = N(F(y) - F(radius) + F(oy));
            const float cx = N(F(x) + ox);
            const float cy = N(F(oy) + F(y));
            const float csf = N(gp4::x87::fcos(angle));
            const float px = N(F(ASPECT) * F(radius) * F(csf) + ox + F(x));
            Ext sn = gp4::x87::fsin(angle);
            const float py = N(F(radius) * sn + F(oy) + F(y));
            const float tu = TexCoord(F(csf));
            const float tv = TexCoord(sn);
            Emit(self, Vtx(outerX, outerY, 0.0078125f, 0.0078125f));
            Emit(self, Vtx(px, py, tu, tv));
            Emit(self, Vtx(cx, cy, 0.3125f, 0.3125f));
            self->triangles++;
            angle = F(GP4_GLOBAL(float, 0x005f0c38));
        }
    }
    {
        Ext rel = angle - F(GP4_GLOBAL(float, 0x005f04bc));
        if (!Below(rel, GP4_GLOBAL(float, 0x005f07d0))) {
            if (!Below(rel, GP4_GLOBAL(float, 0x005f0c1c)))
                angle = F(GP4_GLOBAL(float, 0x005f0c38));
            const float csf = N(gp4::x87::fcos(angle));
            const float ox = N(U(SCREEN_X));
            const float px = N(F(ASPECT) * F(radius) * F(csf) + F(ox) + F(x));
            const float snf = N(gp4::x87::fsin(angle));
            const float oy = N(U(SCREEN_Y));
            const float py = N(F(snf) * F(radius) + F(oy) + F(y));
            const float cx = N(F(ox) + F(x));
            const float cy = N(F(oy) + F(y));
            const float outerX = N(F(x) - F(ASPECT) * F(width) + F(ox));
            const float outerY = N(F(oy) + F(radius) + F(y));
            const float tu = TexCoord(F(csf));
            const float tv = TexCoord(F(snf));
            Emit(self, Vtx(px, py, tu, tv));
            Emit(self, Vtx(cx, cy, 0.3125f, 0.3125f));
            Emit(self, Vtx(outerX, outerY, 0.0078125f, 0.6171875f));
            self->triangles++;
            angle = F(GP4_GLOBAL(float, 0x005f0c1c));
        }
    }
    {
        const float csf = N(gp4::x87::fcos(angle));
        const float ox = N(U(SCREEN_X));
        const float px = N(F(ASPECT) * F(radius) * F(csf) + F(ox) + F(x));
        const float snf = N(gp4::x87::fsin(angle));
        const float oy = N(U(SCREEN_Y));
        const float py = N(F(snf) * F(radius) + F(oy) + F(y));
        const float cx = N(F(ox) + F(x));
        const float cy = N(F(oy) + F(y));
        const float bottomY = N(F(oy) + F(radius) + F(y));
        const float tu = TexCoord(F(csf));
        const float tv = TexCoord(F(snf));
        Emit(self, Vtx(px, py, tu, tv));
        Emit(self, Vtx(cx, cy, 0.3125f, 0.3125f));
        Emit(self, Vtx(cx, bottomY, 0.3125f, 0.6171875f));
        self->triangles++;
    }
}
GP4_IMPL(0x004c2d50, CGP4TVOverlay_AddRevDialFan, "thiscall(ptr[0xe50]:{*bytes, 0:ptr[0x2000]:{*bytes, 0xe78*256/4:u32{=0,1,2}, 0x1378*256/4:u32{=0xffffffff,0,1,2}}, 0x28:u32[0..3], 0x64:ptr[0x200]:bytes, 0x68:f32{=1.0,0.5,1.37}}, f32, f32, u32[0..20000]) -> void; gfields={0x00a532b4:u32[0..2000], 0x00a532b8:u32[0..2000], 0x00a532bc:u32[0..2000], 0x00a532c0:u32[0..2000], 0x00a678ac:f32{=1.0,0.75,1.333}}")
