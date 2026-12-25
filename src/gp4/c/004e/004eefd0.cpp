#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_004eefd0_Vec { float x, y, z; };
struct Unknown_004eefd0_Flag {
    uint8_t used;
    uint8_t Unknown01[3];
    int32_t id;
    Unknown_004eefd0_Vec pos[28];
    Unknown_004eefd0_Vec prev[28];
    uint8_t live[4];
    Unknown_004eefd0_Vec dir[28];
    float len[28];
    float u[28];
    float v[28];
};
#pragma pack(pop)

#define FLAGS GP4_ARRAY(Unknown_004eefd0_Flag, 0x00a97c30)
#define DRIFT_X GP4_GLOBAL(float, 0x00a9eb6c)
#define DRIFT_Y GP4_GLOBAL(float, 0x00a9eb70)
#define DRIFT_Z GP4_GLOBAL(float, 0x00a9eb74)

static const uint8_t* Unknown_Vertex(uint8_t* self, int k)
{
    int a = *(int32_t*)(*(uint8_t**)(self + 0x8968) + 0x2c);
    int b = *(int32_t*)(*(uint8_t**)(self + 0x8970) + 0x2c);
    return *(uint8_t**)(*(uint8_t**)(self + 0x89c8) + 0x2c) + (a - b + k) * 32;
}

// FUNCTION: GP4 0x004eefd0
void __fastcall FUN_004eefd0(uint8_t* self, void* /*edx*/, int id, int type, int matrix)
{
    using namespace gp4::x87;
    DRIFT_Y = (float)narrow_f32(fchs(ext_i32(GP4_GLOBAL(int32_t, 0x00a96a88) / 2) *
                                     ext_f32(GP4_GLOBAL(float, 0x005f09d0))));
    if (GP4_GLOBAL(uint8_t, 0x00a96aa4) != 0) {
        gp4::thiscall_<0x004efd50, int>(self, id, type, matrix);
        return;
    }
    int found = -1;
    for (int i = 0; i < 21; i++) {
        if (FLAGS[i].used && FLAGS[i].id == id) {
            found = i;
            break;
        }
    }
    int tile = GP4_ARRAY(int8_t, 0x00a94f79)[type * 0x3c];
    if (found == -1) {
        int n = 0;
        while (FLAGS[n].used)
            n++;
        Unknown_004eefd0_Flag* f = &FLAGS[n];
        Unknown_004eefd0_Vec zero;
        zero.x = 0.0f;
        zero.y = 0.0f;
        zero.z = 0.0f;
        f->used = 1;
        f->id = id;
        for (int c = 0; c < 28; c++) {
            f->len[c] = 0.0f;
            f->dir[c] = zero;
        }
        for (int i = 0; i < 7; i++) {
            Ext u = ext_i32(i) * ext_f32(GP4_GLOBAL(float, 0x005f0c08)) *
                        ext_f32(GP4_GLOBAL(float, 0x005f06b4)) +
                    ext_f32(GP4_ARRAY(float, 0x00664c28)[tile * 2]);
            for (int j = 0; j < 4; j++) {
                f->u[i * 4 + j] = narrow_f32(u);
                f->v[i * 4 + j] = narrow_f32(
                    (ext_f32(GP4_GLOBAL(float, 0x005f0428)) -
                     ext_i32(j) * ext_f32(GP4_GLOBAL(float, 0x005f0bd8))) *
                        ext_f32(GP4_GLOBAL(float, 0x005f0424)) +
                    ext_f32(GP4_ARRAY(float, 0x00664c2c)[tile * 2]));
                if (i == 6)
                    f->u[i * 4 + j] = narrow_f32(u - ext_f32(GP4_GLOBAL(float, 0x005f0848)));
            }
        }
        uint8_t* m = self + 0x26b8 + matrix * 72;
        for (int k = 0; k < 4; k++) {
            f->live[k] = 1;
            gp4::stdcall_<0x0055bdef, void>(&f->pos[k], Unknown_Vertex(self, k), m);
        }
        for (int r = 0; r < 24; r++) {
            f->len[r + 4] = 0.0f;
            f->pos[r + 4] = f->pos[r];
            f->pos[r + 4].y = f->pos[r + 4].y - GP4_GLOBAL(float, 0x005f09dc);
            f->dir[r + 4] = f->dir[r];
        }
        return;
    }

    Unknown_004eefd0_Flag* f = &FLAGS[found];
    for (int c = 0; c < 28; c++)
        f->prev[c] = f->pos[c];
    uint8_t* m = self + 0x26b8 + matrix * 72;
    for (int k = 0; k < 4; k++) {
        gp4::stdcall_<0x0055bdef, void>(&f->pos[k], Unknown_Vertex(self, k), m);
        Unknown_004eefd0_Vec d;
        d.x = f->pos[k].x - f->prev[k].x;
        d.y = f->pos[k].y - f->prev[k].y;
        d.z = f->pos[k].z - f->prev[k].z;
        f->len[k] = narrow_f32(fsqrt(ext_f32(d.x) * ext_f32(d.x) + ext_f32(d.z) * ext_f32(d.z) +
                                     ext_f32(d.y) * ext_f32(d.y)));
        gp4::stdcall_<0x0055bad9, void>(&f->dir[k], &d);
    }
    for (int j = 0; j < 4; j++) {
        for (int r = 0; r < 6; r++) {
            int c = j + r * 4;
            Unknown_004eefd0_Vec* p = &f->pos[c];
            Unknown_004eefd0_Vec* q = &f->pos[c + 4];
            Unknown_004eefd0_Vec* o = &f->prev[c + 4];
            float* len = &f->len[c + 4];
            Ext dx = ext_f32(p->x) - ext_f32(o->x);
            Ext dy = ext_f32(p->y) - ext_f32(o->y);
            Ext dz = ext_f32(p->z) - ext_f32(o->z);
            if (!(fcom(dz * dz + dy * dy + dx * dx,
                       ext_f32(GP4_GLOBAL(float, 0x005f0f94))) & 0x4100)) {
                Unknown_004eefd0_Vec d, n;
                d.x = p->x - o->x;
                d.y = p->y - o->y;
                d.z = p->z - o->z;
                float excess = narrow_f32(
                    fsqrt(ext_f32(d.z) * ext_f32(d.z) + ext_f32(d.y) * ext_f32(d.y) +
                          ext_f32(d.x) * ext_f32(d.x)) -
                    ext_f32(GP4_GLOBAL(float, 0x005f09dc)));
                gp4::stdcall_<0x0055bad9, void>(&n, &d);
                Ext ex = ext_f32(n.x) * ext_f32(excess);
                Ext ey = ext_f32(n.y) * ext_f32(excess);
                float ez = narrow_f32(ext_f32(n.z) * ext_f32(excess));
                float fx = narrow_f32(ex * ext_f32(GP4_GLOBAL(float, 0x005f0780)));
                Ext gy = ey * ext_f32(GP4_GLOBAL(float, 0x005f0780));
                Ext gz = ext_f32(ez) * ext_f32(GP4_GLOBAL(float, 0x005f0780));
                Ext l = ext_f32(*len);
                Ext a = l * ext_f32(f->dir[c + 4].x);
                float b = narrow_f32(l * ext_f32(f->dir[c + 4].y));
                float cc = narrow_f32(l * ext_f32(f->dir[c + 4].z));
                Ext ak = a * ext_f32(GP4_GLOBAL(float, 0x005f0784));
                Ext bk = ext_f32(b) * ext_f32(GP4_GLOBAL(float, 0x005f0784));
                float ck = narrow_f32(ext_f32(cc) * ext_f32(GP4_GLOBAL(float, 0x005f0784)));
                float sx = narrow_f32(ak + ext_f32(fx));
                float sy = narrow_f32(bk + gy);
                Ext sz = ext_f32(ck) + gz;
                q->x = narrow_f32(ext_f32(sx) + ext_f32(q->x));
                q->y = narrow_f32(ext_f32(sy) + ext_f32(q->y));
                q->z = narrow_f32(sz + ext_f32(q->z));
                q->x = DRIFT_X + q->x;
                q->y = DRIFT_Y + q->y;
                q->z = DRIFT_Z + q->z;
                Ext hx = ext_f32(p->x) - ext_f32(q->x);
                Ext hy = ext_f32(p->y) - ext_f32(q->y);
                Ext hz = ext_f32(p->z) - ext_f32(q->z);
                if (!(fcom(hz * hz + hy * hy + hx * hx,
                           ext_f32(GP4_GLOBAL(float, 0x005f0f94))) & 0x4100)) {
                    Unknown_004eefd0_Vec d2, n2;
                    d2.x = p->x - q->x;
                    d2.y = p->y - q->y;
                    d2.z = p->z - q->z;
                    excess = narrow_f32(
                        fsqrt(ext_f32(d2.z) * ext_f32(d2.z) + ext_f32(d2.y) * ext_f32(d2.y) +
                              ext_f32(d2.x) * ext_f32(d2.x)) -
                        ext_f32(GP4_GLOBAL(float, 0x005f09dc)));
                    gp4::stdcall_<0x0055bad9, void>(&n2, &d2);
                    Ext tx = ext_f32(n2.x) * ext_f32(excess);
                    Ext ty = ext_f32(n2.y) * ext_f32(excess);
                    float tz = narrow_f32(ext_f32(n2.z) * ext_f32(excess));
                    q->x = narrow_f32(tx + ext_f32(q->x));
                    q->y = narrow_f32(ty + ext_f32(q->y));
                    q->z = tz + q->z;
                    *len = excess + *len;
                }
                *len = narrow_f32(ext_f32(*len) * ext_f32(GP4_GLOBAL(float, 0x005f0784)) +
                                  ext_f32(excess) * ext_f32(GP4_GLOBAL(float, 0x005f0780)));
            } else {
                Ext l = ext_f32(*len);
                Ext a = l * ext_f32(f->dir[c + 4].x);
                float b = narrow_f32(l * ext_f32(f->dir[c + 4].y));
                float cc = narrow_f32(l * ext_f32(f->dir[c + 4].z));
                Unknown_004eefd0_Vec s;
                s.x = narrow_f32(a + ext_f32(o->x));
                s.y = b + o->y;
                s.z = cc + o->z;
                *q = s;
                *len = *len * GP4_GLOBAL(float, 0x005f0ad4);
                q->x = DRIFT_X + q->x;
                q->y = DRIFT_Y + q->y;
                q->z = DRIFT_Z + q->z;
            }
        }
    }
}
GP4_IMPL(0x004eefd0, FUN_004eefd0, "thiscall(ptr[0x89d0]:{0x26b8*72:f32{=0.0,1.0,-1.0,0.5,2.0}, 0x8968:ptr[0x30]:{0x2c:i32[4..8]}, 0x8970:ptr[0x30]:{0x2c:i32[0..4]}, 0x89c8:ptr[0x30]:{0x2c:ptr[0x200]:{0*128:f32{=0.0,1.0,-1.0,0.5,3.0}}}}, i32{=0,1,2}, i32[0..3], i32[0..3]) -> void; gfields={0x00a96a88:i32[0..100], 0x00a96aa4:u8{0,0,0,0}, 0x00a9eb6c:f32{=0.0,0.25}, 0x00a9eb74:f32{=0.0,0.25}, 0x00a94f79*4/60:u8{=0,1,2,3}, 0x00a97c30:u8{=0,1,1}, 0x00a97c34:i32{=0,1}, 0x00a9817c:u8{=0,1}, 0x00a98180:i32{=0,1}, 0x00a97c38*168/4:f32{=0.0,0.0,0.0,0.01,1.0,-2.5}, 0x00a97edc*112/4:f32{=0.0,0.5,1.0,-1.0}, 0x00a98184*168/4:f32{=0.0,0.0,0.0,0.01,1.0,-2.5}, 0x00a98428*112/4:f32{=0.0,0.5,1.0,-1.0}}")
