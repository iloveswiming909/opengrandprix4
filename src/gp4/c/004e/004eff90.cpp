#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Seg_4eff90 {          // 0x28: one motion clip
    int32_t pad00;
    int32_t keyCount;        // 0x04
    int32_t pad08[2];
    int32_t length;          // 0x10
    float* dist;             // 0x14
    float offset;            // 0x18: distance covered (also the wrap period)
    int32_t* keys;           // 0x1c
    int32_t value;           // 0x20
    float* pos;              // 0x24: xyz per key
};
struct Rec_4eff90 {          // 0x50: one step of the script
    int32_t type;            // 0x00
    int32_t start;           // 0x04
    int32_t end;             // 0x08
    int32_t pad0c[2];
    float scale;             // 0x14
    int32_t pad18;
    int32_t* ids;            // 0x1c
    float baseX;             // 0x20
    float baseZ;             // 0x24
    float worldX;            // 0x28
    float worldZ;            // 0x2c
    float axisZ;             // 0x30
    float axisX;             // 0x34
    float dirX;              // 0x38
    float dirZ;              // 0x3c
    int32_t tableCount;      // 0x40
    float* table;            // 0x44
    float* pairs;            // 0x48
    float* quats;            // 0x4c
};
struct Out_4eff90 {          // 0xa0
    int32_t valueA, valueB;  // 0x00
    float fracA, fracB;      // 0x08
    float blend;             // 0x10
    int32_t keyA0, keyB0;    // 0x14
    int32_t keyA1, keyB1;    // 0x1c
    int32_t kind;            // 0x24
    int32_t indexA, indexB;  // 0x28
    uint8_t pad30[0xc];
    int32_t clip;            // 0x3c
    uint8_t pad40[0x28];
    float x, y, z;           // 0x68
    uint8_t pad74[0xc];
    float quat[4];           // 0x80
    uint8_t pad90[0x10];
};
struct Self_4eff90 {
    uint8_t pad000[0x18];
    int32_t* viewSlot;       // 0x18
    uint8_t pad01c[0x170];
    Seg_4eff90* segs;        // 0x18c
    Seg_4eff90* longSegs;    // 0x190: ids from 1000 up in some record types
    uint8_t pad194[0x84];
    Out_4eff90* out;         // 0x218
    int32_t current;         // 0x21c
    int32_t next;            // 0x220
};
struct CarInfo_4eff90 {      // 0x88
    uint8_t pad00[0x28];
    int32_t link;            // 0x28
    uint8_t pad2c[0x5c];
};
struct CarPos_4eff90 {       // 0xa0
    uint8_t pad00[0x68];
    float x, y, z;           // 0x68
    float prevX, prevY, prevZ;  // 0x74
    float yaw;               // 0x80
    uint8_t pad84[0x1c];
};
struct World_4eff90 {
    uint8_t pad00[0x44];
    CarInfo_4eff90* info;    // 0x44
    CarPos_4eff90* pos;      // 0x48
};
struct Vec3_4eff90 { float x, y, z; };
struct Matrix_4eff90 { float m[16]; };
#pragma pack(pop)

#define DAT_00a539c0 GP4_GLOBAL(World_4eff90*, 0x00a539c0)
#define DAT_00aa0820 GP4_GLOBAL(Vec3_4eff90*, 0x00aa0820)
#define DAT_00aa1ae8 GP4_GLOBAL(Matrix_4eff90*, 0x00aa1ae8)
#define g_nCrewSys_NumPitCrews GP4_GLOBAL(int32_t, 0x00aa1b20)

using gp4::x87::Ext;
using gp4::x87::ext_f32;
using gp4::x87::ext_i32;
using gp4::x87::narrow_f32;
using gp4::x87::fcom;
using gp4::x87::fchs;

static inline Ext lerp_4eff90(float a, float b, float t) {
    return (ext_f32(b) - ext_f32(a)) * ext_f32(t) + ext_f32(a);
}

// a*b + c*d with the products and the sum kept at full precision
static inline Ext dot2_4eff90(float a, float b, float c, float d) {
    return ext_f32(a) * ext_f32(b) + ext_f32(c) * ext_f32(d);
}

static inline float ratio_4eff90(int num, int den) {
    return narrow_f32(ext_i32(num) / ext_i32(den));
}

static inline float neg_4eff90(float a) { return narrow_f32(fchs(ext_f32(a))); }

static void identity_4eff90(Matrix_4eff90* m) {
    for (int i = 0; i < 16; ++i) m->m[i] = 0.0f;
    m->m[0] = m->m[5] = m->m[10] = m->m[15] = 1.0f;
}

// Positions output slot `slot` for script time `time`: finds the step the time falls in, blends two
// overlapping steps through 0x004f1030, else fills the slot (clip, keys, fraction, position,
// orientation) according to the step's type.
// FUNCTION: GP4 0x004eff90
void __fastcall FUN_004eff90(Self_4eff90* self, void* /*edx*/, int time, int count,
                             Rec_4eff90* recs, int slot) {
    if (time > recs[count - 1].end) time = recs[count - 1].end - 1;

    self->current = 0;
    if (recs[0].type != 13) {
        while (recs[self->current].end < time) self->current++;
        self->next = self->current + 1;
    }

    int next = self->next;
    if (next < count && time > recs[next].start && time < recs[next].end) {
        gp4::thiscall_<0x004f1030, void>(self, time, recs, slot, count, self->current, next);
        return;
    }

    const int current = self->current;
    Rec_4eff90* rec = &recs[current];
    Out_4eff90* out = &self->out[slot];

    switch (rec->type) {
    case 13: {   // walk with a car: the step always comes from the first record
        const int32_t* ids = recs[0].ids;
        const int view = ids[0];
        const int car = DAT_00a539c0->info[view].link;
        const CarPos_4eff90* pos = &DAT_00a539c0->pos[car];
        float frac = 0.0f;
        int lo, hi;

        float dx = narrow_f32(ext_f32(pos->x) - ext_f32(pos->prevX));
        Ext dz = ext_f32(pos->z) - ext_f32(pos->prevZ);
        float travel = narrow_f32(gp4::x87::fsqrt(ext_f32(dx) * ext_f32(dx) + dz * dz));
        gp4::thiscall_<0x004e4320, void>(&self->segs[ids[1]], out->blend, &travel, &lo, &hi, &frac);

        if (slot < self->viewSlot[g_nCrewSys_NumPitCrews]) {
            // follow the linked car in the view's space
            const int other = DAT_00a539c0->info[car].link;
            const CarPos_4eff90* target = &DAT_00a539c0->pos[other];
            const Vec3_4eff90* eye = &DAT_00aa0820[view];
            Matrix_4eff90 inv;
            float ex = narrow_f32(ext_f32(target->x) - ext_f32(eye->x));
            float ez = narrow_f32(ext_f32(target->z) - ext_f32(eye->z));
            gp4::stdcall_<0x0055c8fa, void*>(&inv, (float*)nullptr, &DAT_00aa1ae8[view]);
            Ext localX = dot2_4eff90(inv.m[8], ez, inv.m[0], ex);
            float localZ = narrow_f32(dot2_4eff90(inv.m[10], ez, inv.m[2], ex));

            Ext angle = fchs(ext_f32(DAT_00a539c0->pos[other].yaw));
            Ext s = fchs(gp4::x87::fsin(angle));
            Ext c = gp4::x87::fcos(angle);
            float dirX = narrow_f32(ext_f32(inv.m[8]) * c + ext_f32(inv.m[0]) * s);
            float dirZ = narrow_f32(ext_f32(inv.m[10]) * c + ext_f32(inv.m[2]) * s);
            float negX = neg_4eff90(dirX);

            float px = narrow_f32(dot2_4eff90(dirZ, recs[0].baseX, dirX, recs[0].baseZ));
            float pz = narrow_f32(dot2_4eff90(negX, recs[0].baseX, dirZ, recs[0].baseZ));
            Ext ax = dot2_4eff90(dirZ, recs[0].axisZ, dirX, recs[0].axisX);
            float az = narrow_f32(dot2_4eff90(negX, recs[0].axisZ, dirZ, recs[0].axisX));
            px = narrow_f32(ext_f32(px) + localX);
            pz = narrow_f32(ext_f32(pz) + ext_f32(localZ));

            Matrix_4eff90 rot;
            identity_4eff90(&rot);
            rot.m[0] = az;
            rot.m[10] = az;
            rot.m[2] = narrow_f32(fchs(ax));
            rot.m[8] = narrow_f32(ax);
            recs[0].dirX = neg_4eff90(az);
            recs[0].dirZ = neg_4eff90(rot.m[2]);
            gp4::stdcall_<0x0055ce65, void*>(&inv, 3.1415927f);
            gp4::stdcall_<0x0055c3ee, void*>(&rot, &rot, &inv);
            gp4::stdcall_<0x0055d941, void*>(out->quat, &rot);
            out->x = px;
            out->z = pz;
        } else {
            const float yaw = DAT_00a539c0->pos[car].yaw;
            float c = narrow_f32(gp4::x87::fcos(ext_f32(yaw)));
            float negS = narrow_f32(fchs(gp4::x87::fsin(ext_f32(yaw))));
            float s = neg_4eff90(negS);
            float dirX = narrow_f32(dot2_4eff90(s, recs[0].axisX, recs[0].axisZ, c));
            Ext dirZ = dot2_4eff90(recs[0].axisZ, negS, recs[0].axisX, c);

            Matrix_4eff90 rot;
            identity_4eff90(&rot);
            rot.m[0] = narrow_f32(fchs(dirZ));
            rot.m[2] = dirX;
            rot.m[8] = neg_4eff90(dirX);
            rot.m[10] = narrow_f32(fchs(dirZ));
            gp4::stdcall_<0x0055d941, void*>(out->quat, &rot);
            rec->dirX = dirX;
            rec->dirZ = narrow_f32(dirZ);

            Ext back = fchs(ext_f32(yaw));
            float bc = narrow_f32(gp4::x87::fcos(back));
            float bs = narrow_f32(fchs(gp4::x87::fsin(back)));
            out->x = narrow_f32(dot2_4eff90(bc, recs[0].baseX, bs, recs[0].baseZ));
            out->z = narrow_f32(dot2_4eff90(bs, recs[0].baseX, bc, recs[0].baseZ));
            out->x = narrow_f32(ext_f32(DAT_00a539c0->pos[car].x) + ext_f32(out->x));
            out->z = narrow_f32(ext_f32(DAT_00a539c0->pos[car].z) + ext_f32(out->z));
        }

        const Seg_4eff90* seg = &self->segs[recs[0].ids[1]];
        out->y = narrow_f32(lerp_4eff90(seg->pos[lo * 3 + 1], seg->pos[hi * 3 + 1], frac));
        rec->worldX = out->x;
        rec->worldZ = out->z;
        out->blend = travel;
        out->valueA = seg->value;
        out->keyA0 = lo;
        out->keyA1 = hi;
        out->fracA = frac;
        out->kind = 3;
        return;
    }

    case 9: {   // stand up / sit down: only the height moves
        float frac = ratio_4eff90(time, rec->end);
        const int id = rec->ids[1];
        const float* pos = id >= 1000 ? self->longSegs[id - 1000].pos : self->segs[id].pos;
        out->y = narrow_f32(ext_f32(pos[1]) * ext_f32(frac));
        out->keyA0 = 0;
        out->fracA = frac;
        out->kind = 5;
        out->indexA = current;
        return;
    }

    case 3:
    case 4:
    case 10: {   // follow a path through a chain of clips
        const int32_t* ids = rec->ids;
        const Seg_4eff90* table = self->longSegs;
        int d = time - rec->start;
        int clip = 0;
        int total = table[ids[0]].length;
        while (total < d) {
            ++clip;
            total += table[ids[clip]].length;
        }
        const Seg_4eff90* seg = &table[ids[clip]];
        d -= total - seg->length;
        const int value = seg->value;

        int key = 0;
        while (key < seg->keyCount && seg->keys[key] < d) ++key;
        if (key == 0) key = 1;
        if (key >= seg->keyCount) key = seg->keyCount - 1;
        const int prev = key - 1;
        float frac = ratio_4eff90(d - seg->keys[prev], seg->keys[key] - seg->keys[prev]);

        float base = 0.0f;
        for (int i = 0; i < clip; ++i) {
            base = narrow_f32(ext_f32(base) + ext_f32(table[ids[i]].offset));
        }
        const float* dist = seg->dist;
        Ext along = (ext_f32(dist[key]) - ext_f32(dist[prev])) * ext_f32(frac) + ext_f32(base) +
                    ext_f32(dist[prev]);
        float x = narrow_f32(along * ext_f32(rec->scale));
        const float* pos = seg->pos;
        Ext y = lerp_4eff90(pos[prev * 3 + 1], pos[key * 3 + 1], frac);

        const float* path = rec->table;
        int i = 0;
        if (!(fcom(ext_f32(x), ext_f32(path[rec->tableCount - 1])) & 0x100)) {
            i = rec->tableCount - 1;
        } else {
            uint16_t status = fcom(ext_f32(path[0]), ext_f32(x)) & 0x4100;
            while (status == 0x100 || status == 0x4000) {
                ++i;
                status = fcom(ext_f32(path[i]), ext_f32(x)) & 0x4100;
            }
        }
        if (i == 0) i = 1;
        const int j = i - 1;
        float t = narrow_f32((ext_f32(x) - ext_f32(path[j])) / (ext_f32(path[i]) - ext_f32(path[j])));
        const float* pairs = rec->pairs;
        out->x = narrow_f32(lerp_4eff90(pairs[j * 2], pairs[i * 2], t));
        out->z = narrow_f32(lerp_4eff90(pairs[j * 2 + 1], pairs[i * 2 + 1], t));
        out->y = narrow_f32(y);
        gp4::stdcall_<0x0055df83, void*>(out->quat, rec->quats + j * 4, rec->quats + i * 4, t);
        out->keyA0 = prev;
        out->keyA1 = key;
        out->valueA = value;
        out->fracA = frac;
        out->kind = 1;
        out->indexA = current;
        out->clip = clip;
        return;
    }

    case 5:
    case 6:
    case 8: {   // hold a place while changing from one clip's last height to the next one's first
        const int idA = rec->ids[0];
        const Seg_4eff90* from = idA >= 1000 ? &self->longSegs[idA - 1000] : &self->segs[idA];
        out->valueA = from->value;
        out->keyA0 = from->keyCount - 1;
        Ext y0 = ext_f32(from->pos[out->keyA0 * 3 + 1]);
        const int idB = rec->ids[1];
        const Seg_4eff90* to = idB >= 1000 ? &self->longSegs[idB - 1000] : &self->segs[idB];
        out->valueB = to->value;
        Ext y1 = ext_f32(to->pos[1]);
        float frac = ratio_4eff90(time - rec->start, rec->end - rec->start);
        out->x = rec->baseX;
        out->y = narrow_f32((y1 - y0) * ext_f32(frac) + y0);
        out->z = rec->baseZ;
        gp4::stdcall_<0x0055df83, void*>(out->quat, rec->quats, rec->quats + 4, frac);
        out->fracA = frac;
        out->kind = 2;
        out->indexA = current;
        out->clip = 0;
        return;
    }

    case 14: {   // stand still on the clip's first key
        const int id = rec->ids[0];
        const Seg_4eff90* seg = id >= 1000 ? &self->longSegs[id - 1000] : &self->segs[id];
        const int value = seg->value;
        const float y = seg->pos[1];
        out->keyA0 = 0;
        out->keyA1 = 1;
        out->fracA = 0.0f;
        out->valueA = value;
        out->kind = 6;
        out->indexA = current;
        out->clip = 0;
        out->x = rec->baseX;
        out->z = rec->baseZ;
        out->y = y;
        break;
    }

    default: {   // play one clip, its root motion turned into the step's direction
        const Seg_4eff90* seg = &self->segs[rec->ids[0]];
        const int value = seg->value;
        const int d = time - rec->start;
        const int32_t* keys = seg->keys;
        int key = 0;
        while (keys[key] < d) ++key;
        if (key == 0) key = 1;
        const int prev = key - 1;
        float frac = ratio_4eff90(d - keys[prev], keys[key] - keys[prev]);
        const float* p0 = seg->pos + prev * 3;
        const float* p1 = seg->pos + key * 3;
        Ext y = lerp_4eff90(p0[1], p1[1], frac);
        Ext x = lerp_4eff90(p0[0], p1[0], frac);
        Ext z = lerp_4eff90(p0[2], p1[2], frac);
        out->keyA0 = prev;
        out->keyA1 = key;
        out->fracA = frac;
        out->valueA = value;
        out->kind = 3;
        out->indexA = current;
        out->clip = 0;
        Ext negX = fchs(ext_f32(rec->axisX));
        Ext negZ = fchs(ext_f32(rec->axisZ));
        float turnedX = narrow_f32(negZ * z + x * negX);
        Ext turnedZ = z * negX + x * ext_f32(rec->axisZ);
        out->x = narrow_f32(ext_f32(turnedX) + ext_f32(rec->baseX));
        out->z = narrow_f32(turnedZ + ext_f32(rec->baseZ));
        out->y = narrow_f32(y);
        break;
    }
    }

    const int32_t* from = (const int32_t*)rec->quats;
    int32_t* to = (int32_t*)out->quat;
    to[0] = from[0];
    to[1] = from[1];
    to[2] = from[2];
    to[3] = from[3];
}
GP4_IMPL(0x004eff90, FUN_004eff90,
         "thiscall(ptr[0x230]:{0x18:ptr[0x20]:i32{=0,1,2}, "
         "0x18c:ptr[0x9c90]:{"
         "0x4:i32[2..4], 0x10:i32[5..30], 0x14:ptr[0x20]:{0:f32{=0.5,1.0},4:f32{=2.0,3.0},8:f32{=5.0,7.0},0xc:f32{=9.0,11.0}}, 0x18:f32{=0.25,4.5}, 0x1c:ptr[0x20]:{0:i32[-3..3],4:i32[4..20],8:i32[21..40],0xc:i32{=1000}}, 0x20:u32, 0x24:ptr[0x40]:f32[-10..10],"
         "0x2c:i32[2..4], 0x38:i32[5..30], 0x3c:ptr[0x20]:{0:f32{=0.5,1.0},4:f32{=2.0,3.0},8:f32{=5.0,7.0},0xc:f32{=9.0,11.0}}, 0x40:f32{=0.25,4.5}, 0x44:ptr[0x20]:{0:i32[-3..3],4:i32[4..20],8:i32[21..40],0xc:i32{=1000}}, 0x48:u32, 0x4c:ptr[0x40]:f32[-10..10],"
         "0x9c44:i32[2..4], 0x9c50:i32[5..30], 0x9c54:ptr[0x20]:{0:f32{=0.5,1.0},4:f32{=2.0,3.0},8:f32{=5.0,7.0},0xc:f32{=9.0,11.0}}, 0x9c58:f32{=0.25,4.5}, 0x9c5c:ptr[0x20]:{0:i32[-3..3],4:i32[4..20],8:i32[21..40],0xc:i32{=1000}}, 0x9c60:u32, 0x9c64:ptr[0x40]:f32[-10..10],"
         "0x9c6c:i32[2..4], 0x9c78:i32[5..30], 0x9c7c:ptr[0x20]:{0:f32{=0.5,1.0},4:f32{=2.0,3.0},8:f32{=5.0,7.0},0xc:f32{=9.0,11.0}}, 0x9c80:f32{=0.25,4.5}, 0x9c84:ptr[0x20]:{0:i32[-3..3],4:i32[4..20],8:i32[21..40],0xc:i32{=1000}}, 0x9c88:u32, 0x9c8c:ptr[0x40]:f32[-10..10]}, "
         "0x190:ptr[0x9c90]:{"
         "0x4:i32[2..4], 0x10:i32[5..30], 0x14:ptr[0x20]:{0:f32{=0.5,1.0},4:f32{=2.0,3.0},8:f32{=5.0,7.0},0xc:f32{=9.0,11.0}}, 0x18:f32{=0.25,4.5}, 0x1c:ptr[0x20]:{0:i32[-3..3],4:i32[4..20],8:i32[21..40],0xc:i32{=1000}}, 0x20:u32, 0x24:ptr[0x40]:f32[-10..10],"
         "0x2c:i32[2..4], 0x38:i32[5..30], 0x3c:ptr[0x20]:{0:f32{=0.5,1.0},4:f32{=2.0,3.0},8:f32{=5.0,7.0},0xc:f32{=9.0,11.0}}, 0x40:f32{=0.25,4.5}, 0x44:ptr[0x20]:{0:i32[-3..3],4:i32[4..20],8:i32[21..40],0xc:i32{=1000}}, 0x48:u32, 0x4c:ptr[0x40]:f32[-10..10],"
         "0x9c44:i32[2..4], 0x9c50:i32[5..30], 0x9c54:ptr[0x20]:{0:f32{=0.5,1.0},4:f32{=2.0,3.0},8:f32{=5.0,7.0},0xc:f32{=9.0,11.0}}, 0x9c58:f32{=0.25,4.5}, 0x9c5c:ptr[0x20]:{0:i32[-3..3],4:i32[4..20],8:i32[21..40],0xc:i32{=1000}}, 0x9c60:u32, 0x9c64:ptr[0x40]:f32[-10..10],"
         "0x9c6c:i32[2..4], 0x9c78:i32[5..30], 0x9c7c:ptr[0x20]:{0:f32{=0.5,1.0},4:f32{=2.0,3.0},8:f32{=5.0,7.0},0xc:f32{=9.0,11.0}}, 0x9c80:f32{=0.25,4.5}, 0x9c84:ptr[0x20]:{0:i32[-3..3],4:i32[4..20],8:i32[21..40],0xc:i32{=1000}}, 0x9c88:u32, 0x9c8c:ptr[0x40]:f32[-10..10]}, "
         "0x218:ptr[0x140]:{*bytes, 0x10:f32[-8..8], 0xb0:f32[-8..8]}, 0x21c:u32, 0x220:i32{=1,2,3,5}}, "
         "i32[0..95], i32[1..3], "
         "ptr[0xf0]:{"
         "0:i32{=2,3,4,5,8,9,10,13,13,13,14}, 4:i32[0..5], 8:i32[20..45], 0x14:f32{=0.5,1.0,2.0}, 0x1c:ptr[0x80]:{0*32/4:u32{=0,1}}, 0x20*8/4:f32[-10..10], 0x40:i32[1..5], "
         "0x44:ptr[0x20]+4:{0:f32{=-100.0},4:f32{=1.0,3.0},8:f32{=8.0,20.0},0xc:f32{=40.0},0x10:f32{=60.0},0x14:f32{=100000.0}}, 0x48:ptr[0x50]+8:f32[-10..10], 0x4c:ptr[0x80]+0x10:f32[-1..1], "
         "0x50:i32{=2,3,4,5,6,7,8,9,10,11,14}, 0x54:i32[10..45], 0x58:i32[50..70], 0x64:f32{=0.5,1.0,2.0}, 0x6c:ptr[0x80]:{0*32/4:u32{=0,1,1000,1001}}, 0x70*8/4:f32[-10..10], 0x90:i32[1..5], "
         "0x94:ptr[0x20]+4:{0:f32{=-100.0},4:f32{=1.0,3.0},8:f32{=8.0,20.0},0xc:f32{=40.0},0x10:f32{=60.0},0x14:f32{=100000.0}}, 0x98:ptr[0x50]+8:f32[-10..10], 0x9c:ptr[0x80]+0x10:f32[-1..1], "
         "0xa0:i32{=2,3,4,5,6,7,8,9,10,12,14}, 0xa4:i32[45..70], 0xa8:i32[75..90], 0xb4:f32{=0.5,1.0,2.0}, 0xbc:ptr[0x80]:{0*32/4:u32{=0,1,1000,1001}}, 0xc0*8/4:f32[-10..10], 0xe0:i32[1..5], "
         "0xe4:ptr[0x20]+4:{0:f32{=-100.0},4:f32{=1.0,3.0},8:f32{=8.0,20.0},0xc:f32{=40.0},0x10:f32{=60.0},0x14:f32{=100000.0}}, 0xe8:ptr[0x50]+8:f32[-10..10], 0xec:ptr[0x80]+0x10:f32[-1..1]}, "
         "i32{=0,1}) -> void; "
         "gfields={0x00a539c0:ptr[0x70]:{0x44:ptr[0x220]:{0x28*4/0x88:i32[0..3]}, 0x48:ptr[0x280]:f32[-10..10]}, "
         "0x00aa0820:ptr[0x30]:f32[-100..100], 0x00aa1ae8:ptr[0x100]:f32[-2..2], 0x00aa1b20:i32[0..4]}")
