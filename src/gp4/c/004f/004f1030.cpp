#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Seg_4f1030 {          // 0x28
    int32_t pad00[4];
    int32_t length;          // 0x10
    float* dist;             // 0x14
    float offset;            // 0x18
    int32_t* keys;           // 0x1c
    int32_t value;           // 0x20
    float* pos;              // 0x24
};
struct SegCopy_4f1030 { int32_t d[10]; };
struct Rec_4f1030 {          // 0x50
    int32_t type;            // 0x00
    int32_t start;           // 0x04
    int32_t end;             // 0x08
    int32_t pad0c[2];
    float scale;             // 0x14
    int32_t pad18;
    int32_t* ids;            // 0x1c
    float base;              // 0x20
    float base2;             // 0x24
    int32_t pad28[2];
    float axisZ;             // 0x30
    float axisX;             // 0x34
    int32_t pad38[3];
    float* table;            // 0x44
    float* pairs;            // 0x48
    float* quats;            // 0x4c
};
struct Out_4f1030 {          // 0xa0
    int32_t valueA, valueB;  // 0x00
    float fracA, fracB;      // 0x08
    float blend;             // 0x10
    int32_t keyA0, keyB0;    // 0x14
    int32_t keyA1, keyB1;    // 0x1c
    int32_t kind;            // 0x24
    int32_t indexA, indexB;  // 0x28
    uint8_t pad30[0x38];
    float out68;             // 0x68
    float out6c;             // 0x6c
    float out70;             // 0x70
    uint8_t pad74[0xc];
    float quat[4];           // 0x80
    uint8_t pad90[0x10];
};
struct Self_4f1030 {
    uint8_t pad000[0x18c];
    Seg_4f1030* segs;        // 0x18c
    Seg_4f1030* longSegs;    // 0x190
    uint8_t pad194[0x84];
    Out_4f1030* out;         // 0x218
};
#pragma pack(pop)

using gp4::x87::Ext;

static __forceinline Ext lerp_4f1030(float a, float b, float t) {
    return (gp4::x87::ext_f32(b) - gp4::x87::ext_f32(a)) * gp4::x87::ext_f32(t) + gp4::x87::ext_f32(a);
}

static __forceinline int findKey_4f1030(const int32_t* keys, int d) {
    int k = 0;
    if (keys[0] < d) {
        const int32_t* p = keys;
        do {
            ++p;
            ++k;
        } while (*p < d);
    }
    if (k == 0) k = 1;
    return k;
}

static __forceinline float ratio_4f1030(int num, int den) {
    return gp4::x87::narrow_f32(gp4::x87::ext_i32(num) / gp4::x87::ext_i32(den));
}

static __forceinline int findTable_4f1030(const float* table, Ext x) {
    int i = 0;
    if (!(gp4::x87::fcom(x, gp4::x87::ext_f32(table[0])) & 0x4100)) {
        do {
            ++i;
        } while (!(gp4::x87::fcom(x, gp4::x87::ext_f32(table[i])) & 0x4100));
    }
    return i;
}

static __forceinline void slerp_4f1030(float* out, const float* a, const float* b, float t) {
    gp4::stdcall_<0x0055df83, int>(out, a, b, t);
}

// Blends two camera/path keyframe records at `time` into output slot `slot`.
// FUNCTION: GP4 0x004f1030
void __fastcall FUN_004f1030(Self_4f1030* self, void* /*edx*/, int time, Rec_4f1030* recs, int slot,
                             int unused, int indexA, int indexB) {
    float qa[4];
    float qb[4];
    SegCopy_4f1030 copy;
    int valueA, valueB, keyA, keyB;
    float fracA, fracB;
    float valA, valB, yA, yB, wB;

    Rec_4f1030* a = &recs[indexA];
    if (a->type >= 3 && a->type <= 4) {
        int count = 0;
        const int32_t* id = a->ids;
        Seg_4f1030* table = self->longSegs;
        int total = table[*id].length;
        int d = time - a->start;
        while (total < d) {
            ++id;
            ++count;
            total += table[*id].length;
        }
        Seg_4f1030* s = &table[a->ids[count]];
        d += s->length - total;
        valueA = s->value;
        keyA = findKey_4f1030(s->keys, d);
        fracA = ratio_4f1030(d - s->keys[keyA - 1], s->keys[keyA] - s->keys[keyA - 1]);
        Ext sum = gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0420));
        for (int i = 0; i < count; ++i) sum = sum + gp4::x87::ext_f32(table[a->ids[i]].offset);
        copy = *(SegCopy_4f1030*)s;
        const float* dist = (const float*)copy.d[5];
        Ext x = (sum + lerp_4f1030(dist[keyA - 1], dist[keyA], fracA)) * gp4::x87::ext_f32(a->scale);
        const float* pos = (const float*)copy.d[9];
        yA = gp4::x87::narrow_f32(lerp_4f1030(pos[(keyA - 1) * 3 + 1], pos[keyA * 3 + 1], fracA));
        const float* tbl = a->table;
        int i = findTable_4f1030(tbl, x);
        float u = gp4::x87::narrow_f32((x - gp4::x87::ext_f32(tbl[i - 1])) /
                                       (gp4::x87::ext_f32(tbl[i]) - gp4::x87::ext_f32(tbl[i - 1])));
        const float* pairs = a->pairs;
        const float* quats = a->quats;
        valA = gp4::x87::narrow_f32(lerp_4f1030(pairs[(i - 1) * 2], pairs[i * 2], u));
        slerp_4f1030(qa, quats + (i - 1) * 4, quats + i * 4, u);
    } else {
        int first = a->ids[0];
        int start = a->start;
        Seg_4f1030* s = &self->segs[first];
        valueA = s->value;
        const int32_t* keys = s->keys;
        int d = time - start;
        keyA = findKey_4f1030(keys, d);
        fracA = ratio_4f1030(d - keys[keyA - 1], keys[keyA] - keys[keyA - 1]);
        copy = *(SegCopy_4f1030*)&self->segs[first];
        const float* pos = (const float*)copy.d[9];
        const float* p0 = pos + (keyA - 1) * 3;
        const float* p1 = pos + keyA * 3;
        yA = gp4::x87::narrow_f32(lerp_4f1030(p0[1], p1[1], fracA));
        Ext x = lerp_4f1030(p0[0], p1[0], fracA);
        Ext z = lerp_4f1030(p0[2], p1[2], fracA);
        valA = gp4::x87::narrow_f32((gp4::x87::fchs(gp4::x87::ext_f32(a->axisZ)) * z +
                                     gp4::x87::fchs(gp4::x87::ext_f32(a->axisX)) * x) +
                                    gp4::x87::ext_f32(a->base));
        const float* quats = a->quats;
        float u = ratio_4f1030(d, a->end - start);
        slerp_4f1030(qa, quats, quats + 4, u);
    }

    Rec_4f1030* b = &recs[indexB];
    if (b->type >= 3 && b->type <= 4) {
        int count = 0;
        const int32_t* id = b->ids;
        Seg_4f1030* table = self->longSegs;
        int total = table[*id].length;
        int d = time - b->start;
        while (total < d) {
            ++id;
            ++count;
            total += table[*id].length;
        }
        Seg_4f1030* s = &table[b->ids[count]];
        valueB = s->value;
        d += s->length - total;
        keyB = findKey_4f1030(s->keys, d);
        fracB = ratio_4f1030(d - s->keys[keyB - 1], s->keys[keyB] - s->keys[keyB - 1]);
        Ext sum = gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0420));
        for (int i = 0; i < count; ++i) sum = sum + gp4::x87::ext_f32(self->longSegs[b->ids[i]].offset);
        const float* dist = s->dist;
        const float* pos = s->pos;
        Ext x = (sum + lerp_4f1030(dist[keyB - 1], dist[keyB], fracB)) * gp4::x87::ext_f32(b->scale);
        yB = gp4::x87::narrow_f32(lerp_4f1030(pos[(keyB - 1) * 3 + 1], pos[keyB * 3 + 1], fracB));
        const float* tbl = b->table;
        int i = findTable_4f1030(tbl, x);
        float u = gp4::x87::narrow_f32((x - gp4::x87::ext_f32(tbl[i - 1])) /
                                       (gp4::x87::ext_f32(tbl[i]) - gp4::x87::ext_f32(tbl[i - 1])));
        const float* pairs = b->pairs;
        valB = gp4::x87::narrow_f32(lerp_4f1030(pairs[(i - 1) * 2], pairs[i * 2], u));
        const float* quats = b->quats;
        wB = gp4::x87::narrow_f32(lerp_4f1030(pairs[(i - 1) * 2 + 1], pairs[i * 2 + 1], u));
        slerp_4f1030(qb, quats + (i - 1) * 4, quats + i * 4, u);
    } else {
        int first = b->ids[0];
        Seg_4f1030* s = &self->segs[first];
        valueB = s->value;
        const int32_t* keys = s->keys;
        int d = time - b->start;
        keyB = findKey_4f1030(keys, d);
        fracB = ratio_4f1030(d - keys[keyB - 1], keys[keyB] - keys[keyB - 1]);
        copy = *(SegCopy_4f1030*)&self->segs[first];
        const float* pos = (const float*)copy.d[9];
        const float* p0 = pos + (keyB - 1) * 3;
        const float* p1 = pos + keyB * 3;
        yB = gp4::x87::narrow_f32(lerp_4f1030(p0[1], p1[1], fracB));
        copy = *(SegCopy_4f1030*)&self->segs[first];
        Ext x = lerp_4f1030(p0[0], p1[0], fracB);
        Ext z = lerp_4f1030(p0[2], p1[2], fracB);
        int span = b->end - b->start;
        Ext nz = gp4::x87::fchs(gp4::x87::ext_f32(b->axisZ));
        Ext nx = gp4::x87::fchs(gp4::x87::ext_f32(b->axisX));
        float sumB = gp4::x87::narrow_f32(z * nz + x * nx);
        Ext c = x * gp4::x87::ext_f32(b->axisZ) + z * nx;
        const float* quats = b->quats;
        valB = gp4::x87::narrow_f32(gp4::x87::ext_f32(sumB) + gp4::x87::ext_f32(b->base));
        wB = gp4::x87::narrow_f32(c + gp4::x87::ext_f32(b->base2));
        float u = ratio_4f1030(d, span);
        slerp_4f1030(qb, quats, quats + 4, u);
    }

    Ext blendExt = gp4::x87::ext_i32(time - b->start) / gp4::x87::ext_i32(a->end - b->start);
    self->out[slot].valueA = valueA;
    self->out[slot].valueB = valueB;
    self->out[slot].keyA0 = keyA - 1;
    self->out[slot].keyA1 = keyA;
    self->out[slot].keyB0 = keyB - 1;
    self->out[slot].keyB1 = keyB;
    float blend = gp4::x87::narrow_f32(blendExt);
    self->out[slot].fracA = fracA;
    self->out[slot].fracB = fracB;
    self->out[slot].blend = blend;
    self->out[slot].kind = 4;
    self->out[slot].indexA = indexA;
    self->out[slot].indexB = indexB;
    slerp_4f1030(self->out[slot].quat, qa, qb, blend);
    self->out[slot].out68 = gp4::x87::narrow_f32(lerp_4f1030(valA, valB, blend));
    self->out[slot].out6c = gp4::x87::narrow_f32(lerp_4f1030(yA, yB, blend));
    self->out[slot].out70 = wB;
}
GP4_IMPL(0x004f1030, FUN_004f1030,
         "thiscall(ptr[0x220]:{0x18c:ptr[0x50]:{"
         "0x10:i32[5..30], 0x14:ptr[0x20]:{0:f32{=0.5,1.0},4:f32{=2.0,3.0},8:f32{=5.0,7.0},0xc:f32{=9.0,11.0}}, 0x18:f32{=0.25,4.5}, 0x1c:ptr[0x20]:{0:i32[-3..3],4:i32[4..20],8:i32[21..40],0xc:i32{=1000}}, 0x20:u32, 0x24:ptr[0x40]:f32[-10..10],"
         "0x38:i32[5..30], 0x3c:ptr[0x20]:{0:f32{=0.5,1.0},4:f32{=2.0,3.0},8:f32{=5.0,7.0},0xc:f32{=9.0,11.0}}, 0x40:f32{=0.25,4.5}, 0x44:ptr[0x20]:{0:i32[-3..3],4:i32[4..20],8:i32[21..40],0xc:i32{=1000}}, 0x48:u32, 0x4c:ptr[0x40]:f32[-10..10]},"
         "0x190:ptr[0x50]:{"
         "0x10:i32[5..30], 0x14:ptr[0x20]:{0:f32{=0.5,1.0},4:f32{=2.0,3.0},8:f32{=5.0,7.0},0xc:f32{=9.0,11.0}}, 0x18:f32{=0.25,4.5}, 0x1c:ptr[0x20]:{0:i32[-3..3],4:i32[4..20],8:i32[21..40],0xc:i32{=1000}}, 0x20:u32, 0x24:ptr[0x40]:f32[-10..10],"
         "0x38:i32[5..30], 0x3c:ptr[0x20]:{0:f32{=0.5,1.0},4:f32{=2.0,3.0},8:f32{=5.0,7.0},0xc:f32{=9.0,11.0}}, 0x40:f32{=0.25,4.5}, 0x44:ptr[0x20]:{0:i32[-3..3],4:i32[4..20],8:i32[21..40],0xc:i32{=1000}}, 0x48:u32, 0x4c:ptr[0x40]:f32[-10..10]},"
         "0x218:ptr[0x140]:bytes}, "
         "i32[0..60], "
         "ptr[0xa0]:{0:i32[2..5], 4:i32[0..5], 8:i32[61..90], 0x14:f32{=0.5,1.0,2.0}, 0x1c:ptr[0x80]:{0*32/4:u32{=0,1}}, 0x20:f32[-10..10], 0x24:f32[-10..10], 0x30:f32[-10..10], 0x34:f32[-10..10], "
         "0x44:ptr[0x20]+4:{0:f32{=-100.0},4:f32{=1.0,3.0},8:f32{=8.0,20.0},0xc:f32{=40.0},0x10:f32{=100000.0}}, 0x48:ptr[0x40]:f32[-10..10], 0x4c:ptr[0x60]:f32[-1..1], "
         "0x50:i32[2..5], 0x54:i32[0..5], 0x58:i32[61..90], 0x64:f32{=0.5,1.0,2.0}, 0x6c:ptr[0x80]:{0*32/4:u32{=0,1}}, 0x70:f32[-10..10], 0x74:f32[-10..10], 0x80:f32[-10..10], 0x84:f32[-10..10], "
         "0x94:ptr[0x20]+4:{0:f32{=-100.0},4:f32{=1.0,3.0},8:f32{=8.0,20.0},0xc:f32{=40.0},0x10:f32{=100000.0}}, 0x98:ptr[0x40]:f32[-10..10], 0x9c:ptr[0x60]:f32[-1..1]}, "
         "i32{=0,1}, i32, i32{=0,1}, i32{=0,1}) -> void")
