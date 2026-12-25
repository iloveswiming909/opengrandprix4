#include <gp4/gp4.h>
#include <gp4/x87.h>

using gp4::x87::Ext;
using gp4::x87::ext_f32;
using gp4::x87::narrow_f32;

#pragma pack(push, 1)
struct Key_4f1790 {              // 0x1c
    float pos[3];
    float quat[4];
};
struct Pose_4f1790 {             // 0x1c
    float quat[4];
    float pos[3];
};
struct Rec_4f1790 {              // 0xa0
    Key_4f1790** keysA;          // 0x00
    Key_4f1790** keysB;          // 0x04
    float t;                     // 0x08
    float t2;                    // 0x0c
    float t3;                    // 0x10
    int32_t a0;                  // 0x14
    int32_t a1;                  // 0x18
    int32_t b0;                  // 0x1c
    int32_t b1;                  // 0x20
    int32_t type;                // 0x24
    uint8_t pad28[0x40];
    uint32_t origin[3];          // 0x68
    uint8_t pad74[0xc];
    float quat[4];               // 0x80
    Pose_4f1790* pose;           // 0x90
    Pose_4f1790* pose2;          // 0x94
    uint8_t blend;               // 0x98
    uint8_t pad99[7];
};
struct Node_4f1790 {             // 0x10
    int32_t parent;
    int32_t childCount;
    int32_t* children;
    float length;
};
struct Tree_4f1790 {
    int32_t pad00;
    int32_t count;               // 0x04
    uint8_t pad08[0x20];
    Node_4f1790* nodes;          // 0x28
};
struct Self_4f1790 {
    uint8_t pad00[0x188];
    Tree_4f1790* tree;           // 0x188
    uint8_t pad18c[0x84];
    uint8_t* matrices;           // 0x210
    uint8_t pad214[4];
    Rec_4f1790* records;         // 0x218
};
#pragma pack(pop)

static __forceinline void Slerp(float* out, const float* a, const float* b, const float* t)
{
    gp4::stdcall_<0x0055df83, void>(out, a, b, *(const uint32_t*)t);
}

static __forceinline float Lerp(float b, float a, float t)
{
    return narrow_f32((ext_f32(b) - ext_f32(a)) * ext_f32(t) + ext_f32(a));
}

static __forceinline void LerpKeys(float* out, const float* b, const float* a, float t)
{
    uint32_t c[3];
    c[0] = ((const uint32_t*)a)[0];
    c[1] = ((const uint32_t*)a)[1];
    c[2] = ((const uint32_t*)a)[2];
    const float* ca = (const float*)c;
    float x = Lerp(b[0], ca[0], t);
    float y = Lerp(b[1], ca[1], t);
    float dz = narrow_f32((ext_f32(b[2]) - ext_f32(ca[2])) * ext_f32(t));
    out[0] = x;
    out[1] = y;
    out[2] = narrow_f32(ext_f32(dz) + ext_f32(ca[2]));
}

// FUNCTION: GP4 0x004f1790
void __fastcall FUN_004f1790(Self_4f1790* self, void* /*edx*/, int index)
{
    Rec_4f1790* rec = &self->records[index];
    Pose_4f1790* pose = rec->pose;
    int i;

    switch (rec->type) {
    case 1:
    case 3: {
        Key_4f1790** keys = rec->keysA;
        int a = rec->a0;
        float t = rec->t;
        int b = rec->b0;
        for (i = 0; i < self->tree->count; i++) {
            Key_4f1790* k = keys[i];
            LerpKeys(pose[i].pos, k[b].pos, k[a].pos, t);
            k = keys[i];
            Slerp(pose[i].quat, k[a].quat, k[b].quat, &t);
        }
        break;
    }
    case 2: {
        Key_4f1790** keysA = rec->keysA;
        Key_4f1790** keysB = rec->keysB;
        int a = rec->a0;
        float t = rec->t;
        for (i = 0; i < self->tree->count; i++) {
            LerpKeys(pose[i].pos, keysB[i]->pos, keysA[i][a].pos, t);
            Slerp(pose[i].quat, keysA[i][a].quat, keysB[i]->quat, &t);
        }
        break;
    }
    case 4: {
        Key_4f1790** keysA = rec->keysA;
        int b1 = rec->b1;
        Key_4f1790** keysB = rec->keysB;
        int a0 = rec->a0;
        int a1 = rec->a1;
        int b0 = rec->b0;
        float t = rec->t;
        float t2 = rec->t2;
        float t3 = rec->t3;
        for (i = 0; i < self->tree->count; i++) {
            Key_4f1790* p = keysA[i];
            uint32_t c[3];
            const float* cf = (const float*)c;
            c[0] = *(const uint32_t*)&p[a0].pos[0];
            c[1] = *(const uint32_t*)&p[a0].pos[1];
            c[2] = *(const uint32_t*)&p[a0].pos[2];
            Ext x1 = (ext_f32(p[b0].pos[0]) - ext_f32(cf[0])) * ext_f32(t) + ext_f32(cf[0]);
            Ext y1 = (ext_f32(p[b0].pos[1]) - ext_f32(cf[1])) * ext_f32(t) + ext_f32(cf[1]);
            float z1 = narrow_f32((ext_f32(p[b0].pos[2]) - ext_f32(cf[2])) * ext_f32(t) + ext_f32(cf[2]));
            Key_4f1790* q = keysB[i];
            c[0] = *(const uint32_t*)&q[a1].pos[0];
            c[1] = *(const uint32_t*)&q[a1].pos[1];
            c[2] = *(const uint32_t*)&q[a1].pos[2];
            Ext x2 = (ext_f32(q[b1].pos[0]) - ext_f32(cf[0])) * ext_f32(t2) + ext_f32(cf[0]);
            float y2 = narrow_f32((ext_f32(q[b1].pos[1]) - ext_f32(cf[1])) * ext_f32(t2) + ext_f32(cf[1]));
            float z2 = narrow_f32((ext_f32(q[b1].pos[2]) - ext_f32(cf[2])) * ext_f32(t2) + ext_f32(cf[2]));
            pose[i].pos[0] = narrow_f32((x2 - x1) * ext_f32(t3) + x1);
            pose[i].pos[1] = narrow_f32((ext_f32(y2) - y1) * ext_f32(t3) + y1);
            pose[i].pos[2] = narrow_f32((ext_f32(z2) - ext_f32(z1)) * ext_f32(t3) + ext_f32(z1));
            float qa[4];
            float qb[4];
            p = keysA[i];
            Slerp(qa, p[a0].quat, p[b0].quat, &t);
            q = keysB[i];
            Slerp(qb, q[a1].quat, q[b1].quat, &t2);
            Slerp(pose[i].quat, qa, qb, &t3);
        }
        break;
    }
    case 5: {
        Key_4f1790** keys = rec->keysA;
        float t = rec->t;
        float m[16];
        float rot[4];
        float tmp[4];
        float moved[3];
        float v[3];
        m[0] = rec->t2;
        m[10] = rec->t2;
        m[2] = narrow_f32(gp4::x87::fchs(ext_f32(rec->t3)));
        m[8] = rec->t3;
        m[15] = 1.0f;
        m[5] = 1.0f;
        m[3] = 0; m[1] = 0; m[7] = 0; m[6] = 0; m[4] = 0;
        m[11] = 0; m[9] = 0; m[14] = 0; m[13] = 0; m[12] = 0;
        gp4::stdcall_<0x0055d941, void>(rot, m);
        for (i = 0; i < self->tree->count; i++) {
            const float* p = (const float*)keys[i];
            moved[0] = narrow_f32(ext_f32(m[0]) * ext_f32(p[0]) + ext_f32(m[8]) * ext_f32(p[2]));
            moved[1] = narrow_f32(ext_f32(m[5]) * ext_f32(p[1]));
            moved[2] = narrow_f32(ext_f32(m[2]) * ext_f32(p[0]) + ext_f32(m[10]) * ext_f32(p[2]));
            gp4::stdcall_<0x0055dc11, void>(tmp, p + 3, rot);
            Rec_4f1790* r = &self->records[index];
            Ext ax, ay;
            if (r->blend) {
                Pose_4f1790* src = &r->pose2[i];
                Pose_4f1790* dst = &r->pose[i];
                *(uint32_t*)&v[0] = *(const uint32_t*)&src->pos[0];
                *(uint32_t*)&v[1] = *(const uint32_t*)&src->pos[1];
                *(uint32_t*)&v[2] = *(const uint32_t*)&src->pos[2];
                Slerp(dst->quat, src->quat, tmp, &t);
                ax = ext_f32(v[0]);
                ay = ext_f32(v[1]);
            } else {
                ax = ext_f32(moved[0]);
                ay = ext_f32(moved[1]);
                *(uint32_t*)&v[2] = *(const uint32_t*)&moved[2];
                r->pose[i].quat[0] = narrow_f32(ext_f32(tmp[0]));
                self->records[index].pose[i].quat[1] = narrow_f32(ext_f32(tmp[1]));
                self->records[index].pose[i].quat[3] = narrow_f32(ext_f32(tmp[2]));
                self->records[index].pose[i].quat[2] = narrow_f32(ext_f32(tmp[3]));
            }
            self->records[index].pose[i].pos[0] = narrow_f32((ext_f32(moved[0]) - ax) * ext_f32(t) + ax);
            self->records[index].pose[i].pos[1] = narrow_f32((ext_f32(moved[1]) - ay) * ext_f32(t) + ay);
            self->records[index].pose[i].pos[2] =
                narrow_f32((ext_f32(moved[2]) - ext_f32(v[2])) * ext_f32(t) + ext_f32(v[2]));
        }
        for (i = 2; i < self->tree->count; i++) {
            Node_4f1790* node = &self->tree->nodes[i];
            int parent = node->parent;
            Pose_4f1790* out = self->records[index].pose;
            float c[3];
            uint32_t pz;
            Ext px = ext_f32(out[parent].pos[0]);
            Ext py = ext_f32(out[parent].pos[1]);
            c[0] = narrow_f32(ext_f32(out[i].pos[0]));
            c[1] = narrow_f32(ext_f32(out[i].pos[1]));
            pz = *(const uint32_t*)&out[parent].pos[2];
            c[2] = narrow_f32(ext_f32(out[i].pos[2]));
            Ext dx = ext_f32(c[0]) - px;
            Ext dy = ext_f32(c[1]) - py;
            float dz = narrow_f32(ext_f32(c[2]) - ext_f32(*(const float*)&pz));
            Ext norm = gp4::x87::fsqrt(ext_f32(dz) * ext_f32(dz) + dy * dy + dx * dx);
            Ext s = ext_f32(node->length) / norm;
            float sf = narrow_f32(s);
            float sx = narrow_f32(s * dx);
            Ext sdy = ext_f32(sf) * dy;
            float sz = narrow_f32(ext_f32(sf) * ext_f32(dz));
            float rx = narrow_f32(px + ext_f32(sx));
            Ext ry = py + sdy;
            Ext rz = ext_f32(*(const float*)&pz) + ext_f32(sz);
            float ex = narrow_f32(ext_f32(rx) - ext_f32(c[0]));
            float ey = narrow_f32(ry - ext_f32(c[1]));
            float ez = narrow_f32(rz - ext_f32(c[2]));
            gp4::thiscall_<0x004f2130, void>(self, ex, ey, ez, i, index);
        }
        break;
    }
    case 6: {
        Key_4f1790** keys = rec->keysA;
        for (i = 0; i < self->tree->count; i++) {
            uint32_t* out = (uint32_t*)&pose[i];
            out[4] = ((const uint32_t*)keys[i])[0];
            out[5] = ((const uint32_t*)keys[i])[1];
            out[6] = ((const uint32_t*)keys[i])[2];
            const uint32_t* q = (const uint32_t*)keys[i] + 3;
            out[0] = q[0];
            out[1] = q[1];
            out[2] = q[2];
            out[3] = q[3];
        }
        break;
    }
    }

    uint8_t* matrix = self->matrices + index * 0x40;
    gp4::stdcall_<0x0055d0b3, void>(matrix, self->records[index].quat);
    *(uint32_t*)(self->matrices + index * 0x40 + 0x30) = self->records[index].origin[0];
    *(uint32_t*)(self->matrices + index * 0x40 + 0x34) = self->records[index].origin[1];
    *(uint32_t*)(self->matrices + index * 0x40 + 0x38) = self->records[index].origin[2];
}
GP4_IMPL(0x004f1790, FUN_004f1790,
    "thiscall(ptr[0x220]:{0x188:ptr[0x30]:{4:u32{=1,3,4}, 0x28:ptr[0x40]:{0*4/0x10:u32{=0,1}, 4*4/0x10:u32{=0}, 0xc*4/0x10:f32}}, 0x210:ptr[0x80]:bytes, 0x218:ptr[0x140]:{0*2/0xa0:ptr[0x10]:{0*4/4:ptr[0x60]:f32}, 4*2/0xa0:ptr[0x10]:{0*4/4:ptr[0x60]:f32}, 8*2/0xa0:f32, 0xc*2/0xa0:f32, 0x10*2/0xa0:f32, 0x14*2/0xa0:u32{=0,1,2}, 0x18*2/0xa0:u32{=0,1,2}, 0x1c*2/0xa0:u32{=0,1,2}, 0x20*2/0xa0:u32{=0,1,2}, 0x24*2/0xa0:u32{=1,2,3,4,5,6}, 0x68*2/0xa0:f32, 0x6c*2/0xa0:f32, 0x70*2/0xa0:f32, 0x80*2/0xa0:f32, 0x84*2/0xa0:f32, 0x88*2/0xa0:f32, 0x8c*2/0xa0:f32, 0x90*2/0xa0:ptr[0x80]:f32, 0x94*2/0xa0:ptr[0x80]:f32, 0x98*2/0xa0:u8{=0,1}}}, u32{=0,1}) -> void")
