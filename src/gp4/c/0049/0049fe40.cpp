#include <gp4/gp4.h>
#include <gp4/d3d8.h>
#include <gp4/x87.h>

using gp4::x87::Ext;
using gp4::x87::ext_f32;
using gp4::x87::ext_i32;
using gp4::x87::ext_i64;
using gp4::x87::narrow_f32;

#pragma pack(push, 1)
struct DropPoint_0049fe40 {
    float x;
    float y;
};
struct Droplet_0049fe40 {
    float Interval;               // 0x00
    int32_t Size;                 // 0x04
    uint32_t Count;               // 0x08
    int32_t Head;                 // 0x0c
    float Life;                   // 0x10
    uint32_t State;               // 0x14
    DropPoint_0049fe40 Trail[10]; // 0x18
    Droplet_0049fe40* Prev;       // 0x68
    Droplet_0049fe40* Next;       // 0x6c
};
struct DropletManager_0049fe40 {
    uint32_t Vtable00;
    void* Engine;                 // 0x04
    uint32_t Count;               // 0x08
    Droplet_0049fe40* Drops;      // 0x0c
    uint8_t Active;               // 0x10
    uint8_t Unknown11[0x1f];
    float Speed30;                // 0x30
    Droplet_0049fe40 Lists[4];    // 0x34, list heads: one per texture
    uint32_t FirstTriangle[4];    // 0x1f4
    uint32_t TriangleCount[4];    // 0x204
};
struct Viewport_0049fe40 {
    uint32_t X;
    uint32_t Y;
    uint32_t Width;
    uint32_t Height;
    float MinZ;
    float MaxZ;
};
struct ScreenVertex_0049fe40 {
    float x, y, z, rhw;
    uint32_t diffuse;
    uint32_t specular;
    float u0, v0;
    float u1, v1;
};
struct Vector3_0049fe40 {
    float x, y, z;
};
#pragma pack(pop)

#define G32(a) GP4_GLOBAL(float, a)
#define k_0 G32(0x005f0420)
#define k_half G32(0x005f0424)
#define k_1 G32(0x005f0428)
#define k_255 G32(0x005f0448)
#define DAT_005f06b4 G32(0x005f06b4)
#define DAT_005f0780 G32(0x005f0780)
#define DAT_0064a7c0 GP4_GLOBAL(uint8_t, 0x0064a7c0)
#define DAT_0064a7c4 GP4_GLOBAL(uint32_t, 0x0064a7c4)
#define DAT_00a56534 GP4_GLOBAL(IDirect3DVertexBuffer8*, 0x00a56534)
#define DAT_00a56598 GP4_GLOBAL(DropletManager_0049fe40*, 0x00a56598)
#define DAT_00a5659c GP4_GLOBAL(uint32_t, 0x00a5659c)
#define g_left G32(0x00a56538)
#define g_right G32(0x00a5653c)
#define g_top G32(0x00a56540)
#define g_bottom G32(0x00a56544)
#define g_invHeight G32(0x00a56548)
#define g_invWidth G32(0x00a5654c)
#define g_width G32(0x00a564ec)
#define g_height G32(0x00a564e8)

static bool less(const Ext& a, const Ext& b) {
    return (gp4::x87::fcom(a, b) & 0x500) == 0x100;
}
static bool greater(const Ext& a, const Ext& b) {
    return (gp4::x87::fcom(a, b) & 0x4100) == 0;
}

static uint32_t Ftol(const Ext& v) {
    gp4::Regs c{};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, v);
    gp4::call_regs(0x005daabc, c);
    return c.eax;
}

static Ext Pow(const Ext& base, const Ext& exponent) {
    gp4::Regs c{};
    c.st_in = 2;
    c.st_out = 1;
    gp4::x87::set_in_st(c, 0, exponent);
    gp4::x87::set_in_st(c, 1, base);
    gp4::call_regs(0x005dbcd0, c);
    return gp4::x87::out_st(c, 0);
}

static void Normalize(Vector3_0049fe40* v) {
    gp4::stdcall_<0x0055bad9, int>(v, v);
}

static bool OnScreen(const DropPoint_0049fe40& p) {
    return greater(ext_f32(p.x), ext_f32(g_left)) && less(ext_f32(p.x), ext_f32(g_right)) &&
           greater(ext_f32(p.y), ext_f32(g_top)) && less(ext_f32(p.y), ext_f32(g_bottom));
}

// A trail vertex: both texture coordinate sets are the screen position mapped into the reflection texture.
static void EmitTrail(ScreenVertex_0049fe40* v, const DropPoint_0049fe40& p, uint32_t diffuse, uint32_t specular) {
    float tu = narrow_f32(ext_f32(p.x) * ext_f32(g_invWidth) * ext_f32(k_half) + ext_f32(DAT_005f06b4));
    float tv = narrow_f32(ext_f32(p.y) * ext_f32(g_invHeight) * ext_f32(DAT_005f06b4) + ext_f32(G32(0x005f0998)));
    v->diffuse = diffuse;
    v->specular = specular;
    v->x = p.x;
    v->y = p.y;
    v->z = G32(0x0064a904);
    v->rhw = G32(0x0064a900);
    v->u0 = tu;
    v->v0 = tv;
    v->u1 = tu;
    v->v1 = tv;
}

static void EmitHead(ScreenVertex_0049fe40* v, float x, float y, uint32_t diffuse, uint32_t specular, float u0,
                     float v0, float u1, float v1) {
    v->diffuse = diffuse;
    v->specular = specular;
    v->x = x;
    v->y = y;
    v->z = G32(0x0064a8fc);
    v->rhw = G32(0x0064a8f8);
    v->u0 = u0;
    v->v0 = v0;
    v->u1 = u1;
    v->v1 = v1;
}

// Rebuilds the screen-space vertex buffer of the rain droplets: for each of the four texture lists, every live
// droplet becomes a square at its newest trail point and a tapering, fading ribbon along the older ones.
// FUNCTION: GP4 0x0049fe40
void __fastcall FUN_0049fe40(DropletManager_0049fe40* self, void* /*edx*/) {
    if (self->Active == 0 && DAT_00a56598 == self) {
        return;
    }

    Viewport_0049fe40 vp;
    gp4::thiscall_<0x0044cb00, int>(self->Engine, &vp);
    ScreenVertex_0049fe40* vertex;
    DAT_00a56598 = self;
    if (DAT_00a56534->Lock(0, 0, reinterpret_cast<uint8_t**>(&vertex), 0x2000) < 0) {
        self->Active = 0;
        return;
    }

    uint32_t triangles = 0;
    float opacity;
    float sizeScale;
    float fade;
    if (greater(ext_f32(self->Speed30), ext_f32(k_0))) {
        Ext v = ext_f32(self->Speed30) * ext_f32(G32(0x005f0ae0));
        if (less(ext_f32(k_1), v)) {
            opacity = 1.0f;
        } else {
            opacity = narrow_f32(v);
            if (DAT_0064a7c0 != 0 && less(v, ext_f32(k_1))) {
                opacity = narrow_f32(Pow(ext_f32(opacity), gp4::x87::ext(GP4_GLOBAL(double, 0x005f09c0))));
            }
        }
        sizeScale = narrow_f32(ext_f32(self->Speed30) * ext_f32(G32(0x005f0adc)) + ext_f32(k_1));
        Ext f = ext_f32(G32(0x005f0ad8)) / ext_f32(self->Speed30);
        fade = less(ext_f32(G32(0x005f0ad4)), f) ? 0.95f : narrow_f32(f);
    } else {
        opacity = DAT_0064a7c0 != 0 ? 0.8f : 0.4f;
        sizeScale = 1.5f;
        fade = 0.4f;
    }

    uint32_t grey = DAT_0064a7c0 != 0 ? 0 : Ftol(ext_f32(opacity) * ext_f32(k_255));
    uint32_t specular = (((grey << 8) | grey) << 8) | grey;
    uint32_t maxTriangles = DAT_0064a7c4 / 3 - 2;

    for (int i = 0; i < 4; i++) {
        self->FirstTriangle[i] = 0;
    }
    for (int i = 0; i < 4; i++) {
        self->TriangleCount[i] = 0;
    }

    g_left = narrow_f32(ext_i64(vp.X));
    g_top = narrow_f32(ext_i64(vp.Y));
    g_width = narrow_f32(ext_i64(vp.Width));
    g_height = narrow_f32(ext_i64(vp.Height));
    g_invWidth = narrow_f32(ext_f32(k_1) / ext_f32(g_width));
    g_invHeight = narrow_f32(ext_f32(k_1) / ext_f32(g_height));
    g_right = narrow_f32(ext_f32(g_width) + ext_f32(g_left));
    g_bottom = narrow_f32(ext_f32(g_height) + ext_f32(g_top));

    if (maxTriangles != 0) {
        uint32_t list = 0;
        do {
            if (list >= 4) {
                break;
            }
            self->FirstTriangle[list] = triangles;
            for (Droplet_0049fe40* drop = self->Lists[list].Next; drop != nullptr && triangles < maxTriangles;
                 drop = drop->Next) {
                if ((gp4::x87::fcom(ext_f32(drop->Life), ext_f32(k_0)) & 0x4400) == 0x4000) {
                    continue;
                }
                Ext life = ext_f32(drop->Life) * ext_f32(G32(0x005f0ab0));
                Ext a = life * ext_f32(drop->Interval) * ext_f32(fade) * ext_f32(k_255);
                if (less(ext_f32(k_255), a)) {
                    a = ext_f32(k_255);
                }
                uint32_t alpha = Ftol(a);
                if (alpha == 0) {
                    continue;
                }

                uint32_t count = drop->Count;
                uint32_t alphaStep = alpha / count;
                int point = count == 10 ? drop->Head : (int)(count - 1);
                DropPoint_0049fe40* trail = &drop->Trail[0];
                DropPoint_0049fe40 newest = trail[point];
                int oldest = point - (int)count;
                oldest += point < (int)(count - 1) ? 10 : 1;
                Ext dy = ext_f32(newest.y) - ext_f32(trail[oldest].y);
                Ext dx = ext_f32(newest.x) - ext_f32(trail[oldest].x);
                Ext stretch = gp4::x87::fsqrt(dx * dx + dy * dy) / ext_i32((int)vp.Width);
                if (greater(ext_f32(k_0), stretch)) {
                    stretch = ext_f32(k_0);
                } else if (less(ext_f32(k_1), stretch)) {
                    stretch = ext_f32(k_1);
                }
                Ext thin = ext_f32(k_1) - stretch;
                Ext r = ext_i32(drop->Size) * thin * ext_f32(sizeScale) *
                        ((life + ext_f32(k_1)) * ext_f32(k_half));
                float radius = narrow_f32(r);
                float shrink = narrow_f32(r * thin / ext_i32((int)count));

                DropPoint_0049fe40 lastPoint = { 0.0f, 0.0f };
                Vector3_0049fe40 lastDir = { 0.0f, 0.0f, 0.0f };
                DropPoint_0049fe40 sideA = { 0.0f, 0.0f };
                DropPoint_0049fe40 sideB = { 0.0f, 0.0f };
                for (uint32_t j = 0; j < drop->Count; j++) {
                    if (triangles >= maxTriangles) {
                        break;
                    }
                    uint32_t diffuse = (alpha << 24) | 0xffffff;
                    alpha -= alphaStep;

                    bool farEnough = true;
                    if (j != 0) {
                        Ext mx = ext_f32(trail[point].x) - ext_f32(lastPoint.x);
                        Ext my = ext_f32(trail[point].y) - ext_f32(lastPoint.y);
                        farEnough = greater(my * my + mx * mx, ext_f32(radius));
                    }
                    if (farEnough) {
                        Vector3_0049fe40 dir;
                        if (j < drop->Count - 1) {
                            int older = point == 0 ? (int)(drop->Count - 1) : point - 1;
                            dir.x = narrow_f32(ext_f32(trail[older].x) - ext_f32(trail[point].x));
                            dir.y = narrow_f32(ext_f32(trail[older].y) - ext_f32(trail[point].y));
                            dir.z = 0.0f;
                            Normalize(&dir);
                        } else {
                            dir = lastDir;
                        }

                        float x = trail[point].x;
                        float y = trail[point].y;
                        if (j != 0) {
                            dir.x = narrow_f32(ext_f32(lastDir.x) + ext_f32(dir.x));
                            dir.y = narrow_f32(ext_f32(lastDir.y) + ext_f32(dir.y));
                            Normalize(&dir);
                            Ext offX = ext_f32(dir.y) * ext_f32(radius) * ext_f32(DAT_005f0780);
                            Ext offY = ext_f32(dir.x) * ext_f32(radius) * ext_f32(DAT_005f0780);
                            DropPoint_0049fe40 nextA;
                            DropPoint_0049fe40 nextB;
                            nextA.x = narrow_f32(ext_f32(x) + offX);
                            nextA.y = narrow_f32(ext_f32(y) - offY);
                            nextB.x = narrow_f32(ext_f32(x) - offX);
                            nextB.y = narrow_f32(ext_f32(y) + offY);
                            if (OnScreen(sideA) && OnScreen(nextA) && OnScreen(nextB) && OnScreen(sideB)) {
                                EmitTrail(vertex++, sideA, diffuse, specular);
                                EmitTrail(vertex++, nextA, diffuse, specular);
                                EmitTrail(vertex++, nextB, diffuse, specular);
                                EmitTrail(vertex++, nextB, diffuse, specular);
                                EmitTrail(vertex++, sideB, diffuse, specular);
                                EmitTrail(vertex++, sideA, diffuse, specular);
                                triangles += 2;
                            }
                            sideA = nextA;
                            sideB = nextB;
                        } else {
                            Ext stepX = ext_f32(dir.x) * ext_f32(radius);
                            Ext stepY = ext_f32(dir.y) * ext_f32(radius);
                            float baseX = narrow_f32(ext_f32(DAT_005f06b4) * stepX + ext_f32(x));
                            float baseY = narrow_f32(ext_f32(DAT_005f06b4) * stepY + ext_f32(y));
                            Ext offX = stepY * ext_f32(DAT_005f0780);
                            float offY = narrow_f32(stepX * ext_f32(DAT_005f0780));
                            sideA.x = narrow_f32(ext_f32(baseX) + offX);
                            sideA.y = narrow_f32(ext_f32(baseY) - ext_f32(offY));
                            sideB.x = narrow_f32(ext_f32(baseX) - offX);
                            sideB.y = narrow_f32(ext_f32(baseY) + ext_f32(offY));

                            float x0 = narrow_f32(ext_f32(x) - ext_f32(radius));
                            float x1 = narrow_f32(ext_f32(radius) + ext_f32(x));
                            float y0 = narrow_f32(ext_f32(y) - ext_f32(radius));
                            float y1 = narrow_f32(ext_f32(radius) + ext_f32(y));
                            float left = narrow_f32(ext_i64(vp.X));
                            float top = narrow_f32(ext_i64(vp.Y));
                            if (greater(ext_f32(x0), ext_f32(left)) && greater(ext_f32(y0), ext_f32(top)) &&
                                greater(ext_i64((uint32_t)(vp.Width + vp.X)), ext_f32(x1)) &&
                                greater(ext_i64((uint32_t)(vp.Height + vp.Y)), ext_f32(y1))) {
                                float u0;
                                float u1;
                                float v0;
                                float v1;
                                if (DAT_0064a7c0 != 0) {
                                    // Reflection texture: a window of it, `opacity` wide, around the droplet.
                                    Ext u = (ext_f32(x) - ext_f32(left)) / ext_i32((int)vp.Width);
                                    float v = narrow_f32(((ext_f32(y) - ext_f32(top)) / ext_i32((int)vp.Height) +
                                                          ext_f32(k_1)) *
                                                             ext_f32(k_half) * ext_f32(G32(0x005f0ad0)) +
                                                         ext_f32(G32(0x005f0784)));
                                    float window = narrow_f32(ext_f32(k_1) - ext_f32(opacity));
                                    float uScaled = narrow_f32(u * ext_f32(opacity));
                                    Ext uLow = ext_f32(window) * ext_f32(k_0) + ext_f32(uScaled);
                                    Ext uHigh = ext_f32(uScaled) + ext_f32(window);
                                    Ext vScaled = ext_f32(v) * ext_f32(opacity);
                                    v0 = narrow_f32(ext_f32(window) * ext_f32(k_half) + vScaled);
                                    v1 = narrow_f32(vScaled + ext_f32(window));
                                    if (greater(ext_f32(k_0), uLow)) {
                                        uLow = ext_f32(k_0);
                                        uHigh = ext_f32(narrow_f32(uHigh));
                                    }
                                    if (less(ext_f32(k_1), uHigh)) {
                                        uHigh = ext_f32(k_1);
                                    }
                                    if (greater(ext_f32(k_0), ext_f32(v0))) {
                                        v0 = 0.0f;
                                    }
                                    if (less(ext_f32(k_1), ext_f32(v1))) {
                                        v1 = 1.0f;
                                    }
                                    u0 = narrow_f32(uLow);
                                    u1 = narrow_f32(uHigh);
                                } else {
                                    u0 = k_0;
                                    u1 = k_1;
                                    v0 = 0.5f;
                                    v1 = 1.0f;
                                }
                                EmitHead(vertex++, x0, y0, diffuse, specular, u0, v0, 0.0f, 0.5f);
                                EmitHead(vertex++, x1, y0, diffuse, specular, u1, v0, 1.0f, 0.5f);
                                EmitHead(vertex++, x0, y1, diffuse, specular, u0, v1, 0.0f, 1.0f);
                                EmitHead(vertex++, x1, y0, diffuse, specular, u1, v0, 1.0f, 0.5f);
                                EmitHead(vertex++, x1, y1, diffuse, specular, u1, v1, 1.0f, 1.0f);
                                EmitHead(vertex++, x0, y1, diffuse, specular, u0, v1, 0.0f, 1.0f);
                                triangles += 2;
                            }
                        }
                        lastDir = dir;
                        lastPoint = trail[point];
                    }

                    if (--point < 0) {
                        point = (int)(drop->Count - 1);
                    }
                    radius = narrow_f32(ext_f32(radius) - ext_f32(shrink));
                }
            }
            self->TriangleCount[list] = triangles - self->FirstTriangle[list];
            list++;
        } while (triangles < maxTriangles);
    }

    DAT_00a56534->Unlock();
    DAT_00a5659c = triangles;
    self->Active = 0;
}
GP4_IMPL(0x0049fe40, FUN_0049fe40, "thiscall(u32{=0x00a57000}) -> void; gfields={0x00a56534:ptr[0x10]:com=IDirect3DVertexBuffer8, 0x00a56598:u32{=0x00a57000,0,0x00a58000}, 0x0064a7c0:u8{=0,1}, 0x0064a7c4:u32{=6,12,18,24,3000}, 0x00a57010:u8{=0,1,1,1}, 0x00a57004:ptr[0x40]:{0x1c:u32{=0,8}, 0x20:u32{=0,16}, 0x24:u32{=640,800}, 0x28:u32{=480,600}, 0x30:f32{=1.0}}, 0x00a57030:f32{=0.0,0.5,10.0,40.0,100.0,300.0,3000.0,100000.0}, 0x0064a8f8*4/4:f32{=0.0,0.5,1.0,0.1}, 0x00a570a0*4/0x70:nptr[0x70]:{0:f32{=0.5,1.0,2.5,10.0}, 4:i32{=2,6,12,30}, 8:u32{=1,2,3,5,10}, 0xc:u32[0..9], 0x10:f32{=0.0,100.0,400000.0,1000000.0,2000000.0}, 0x18*20/4:f32{=3.0,100.0,104.5,130.25,210.0,300.0,400.75,455.0,630.0}, 0x6c:nptr[0x70]:{0:f32{=0.5,1.0,2.5,10.0}, 4:i32{=2,6,12,30}, 8:u32{=1,2,3,5,10}, 0xc:u32[0..9], 0x10:f32{=0.0,100.0,400000.0,1000000.0,2000000.0}, 0x18*20/4:f32{=3.0,100.0,104.5,130.25,210.0,300.0,400.75,455.0,630.0}, 0x6c:u32{=0}}}}")
