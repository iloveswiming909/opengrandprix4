#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Key_4f2200 { float pos[3]; uint32_t quat[4]; };
struct Out_4f2200 { uint32_t quat[4]; float pos[3]; };
struct KeyBits_4f2200 { uint32_t pos[3]; uint32_t quat[4]; };
struct Object_4f2200 {
    Key_4f2200** keys;       // 0x00
    Key_4f2200** keys2;      // 0x04
    float t0;                // 0x08
    float t1;                // 0x0c
    float t2;                // 0x10
    int idxA;                // 0x14
    int idxB;                // 0x18
    int idxC;                // 0x1c
    int idxD;                // 0x20
    int mode;                // 0x24
    uint8_t Unknown28[0x40];
    uint32_t position[3];    // 0x68
    uint8_t Unknown74[0x0c];
    float rotation[4];       // 0x80
    Out_4f2200* out;         // 0x90
    uint8_t Unknown94[0x0c];
};
struct Info_4f2200 { int unused; int count; };
struct Self_4f2200 {
    uint8_t Unknown00[0x188];
    Info_4f2200* info;       // 0x188
    uint8_t Unknown18c[0x84];
    uint8_t* matrices;       // 0x210
    uint8_t Unknown214[4];
    Object_4f2200* objects;  // 0x218
};
#pragma pack(pop)

static void CopyKey(Out_4f2200* out, const Key_4f2200* key) {
    KeyBits_4f2200 tmp = *(const KeyBits_4f2200*)key;
    uint32_t* pos = (uint32_t*)out->pos;
    pos[0] = tmp.pos[0];
    pos[1] = tmp.pos[1];
    pos[2] = tmp.pos[2];
    out->quat[0] = tmp.quat[0];
    out->quat[1] = tmp.quat[1];
    out->quat[2] = tmp.quat[2];
    out->quat[3] = tmp.quat[3];
}

static void Slerp(void* out, const void* a, const void* b, float t) {
    gp4::stdcall_<0x0055df83, int>(out, a, b, t);
}

// FUNCTION: GP4 0x004f2200
void __fastcall FUN_004f2200(Self_4f2200* self, void* /*edx*/, int index) {
    using gp4::x87::Ext;
    using gp4::x87::ext_f32;
    using gp4::x87::narrow_f32;

    Object_4f2200* obj = &self->objects[index];
    Out_4f2200* out = obj->out;

    switch (obj->mode) {
    case 1: {
        Key_4f2200** keys = obj->keys;
        int frame = obj->idxC;
        for (int i = 0; i < self->info->count; i++) {
            CopyKey(&out[i], &keys[i][frame]);
        }
        break;
    }
    case 2: {
        Key_4f2200** keys = obj->keys;
        int frame = obj->idxA;
        Key_4f2200** keys2 = obj->keys2;
        if (obj->t0 < GP4_GLOBAL(float, 0x005f0424)) {
            for (int i = 0; i < self->info->count; i++) {
                CopyKey(&out[i], &keys[i][frame]);
            }
        } else {
            for (int i = 0; i < self->info->count; i++) {
                CopyKey(&out[i], keys2[i]);
            }
        }
        break;
    }
    case 3: {
        Key_4f2200** keys = obj->keys;
        int frameB = obj->idxC;
        int frameA = obj->idxA;
        float t = obj->t0;
        for (int i = 0; i < self->info->count; i++) {
            Key_4f2200* k = keys[i];
            Key_4f2200* b = k + frameB;
            float ax = k[frameA].pos[0];
            float ay = k[frameA].pos[1];
            float az = k[frameA].pos[2];
            Ext x = (ext_f32(b->pos[0]) - ext_f32(ax)) * ext_f32(t);
            Ext y = (ext_f32(b->pos[1]) - ext_f32(ay)) * ext_f32(t);
            float z = narrow_f32((ext_f32(b->pos[2]) - ext_f32(az)) * ext_f32(t));
            out[i].pos[0] = narrow_f32(x + ext_f32(ax));
            out[i].pos[1] = narrow_f32(y + ext_f32(ay));
            out[i].pos[2] = narrow_f32(ext_f32(z) + ext_f32(az));
            k = keys[i];
            Slerp(out[i].quat, k[frameA].quat, k[frameB].quat, t);
        }
        break;
    }
    case 6: {
        Key_4f2200** keys = obj->keys;
        for (int i = 0; i < self->info->count; i++) {
            uint32_t* pos = (uint32_t*)out[i].pos;
            pos[0] = ((KeyBits_4f2200*)keys[i])->pos[0];
            pos[1] = ((KeyBits_4f2200*)keys[i])->pos[1];
            pos[2] = ((KeyBits_4f2200*)keys[i])->pos[2];
            const uint32_t* q = ((KeyBits_4f2200*)keys[i])->quat;
            out[i].quat[0] = q[0];
            out[i].quat[1] = q[1];
            out[i].quat[2] = q[2];
            out[i].quat[3] = q[3];
        }
        break;
    }
    case 4: {
        int frameD = obj->idxD;
        Key_4f2200** keys = obj->keys;
        Key_4f2200** keys2 = obj->keys2;
        int frameA = obj->idxA;
        int frameB = obj->idxB;
        float t0 = obj->t0;
        int frameC = obj->idxC;
        float t1 = obj->t1;
        float t2 = obj->t2;
        for (int i = 0; i < self->info->count; i++) {
            Key_4f2200* k = keys[i];
            Key_4f2200* b = k + frameC;
            float ax = k[frameA].pos[0];
            float ay = k[frameA].pos[1];
            float az = k[frameA].pos[2];
            Ext px = (ext_f32(b->pos[0]) - ext_f32(ax)) * ext_f32(t0) + ext_f32(ax);
            Ext py = (ext_f32(b->pos[1]) - ext_f32(ay)) * ext_f32(t0) + ext_f32(ay);
            Ext bz = ext_f32(b->pos[2]) - ext_f32(az);
            Key_4f2200* k2 = keys2[i];
            float pz = narrow_f32(bz * ext_f32(t0) + ext_f32(az));
            float cx = k2[frameB].pos[0];
            float cy = k2[frameB].pos[1];
            float cz = k2[frameB].pos[2];
            Key_4f2200* d = k2 + frameD;
            Ext qx = (ext_f32(d->pos[0]) - ext_f32(cx)) * ext_f32(t1) + ext_f32(cx);
            float qy = narrow_f32((ext_f32(d->pos[1]) - ext_f32(cy)) * ext_f32(t1) + ext_f32(cy));
            float qz = narrow_f32((ext_f32(d->pos[2]) - ext_f32(cz)) * ext_f32(t1) + ext_f32(cz));
            out[i].pos[0] = narrow_f32((qx - px) * ext_f32(t2) + px);
            out[i].pos[1] = narrow_f32((ext_f32(qy) - py) * ext_f32(t2) + py);
            out[i].pos[2] = narrow_f32((ext_f32(qz) - ext_f32(pz)) * ext_f32(t2) + ext_f32(pz));
            float first[4];
            float second[4];
            k = keys[i];
            Slerp(first, k[frameA].quat, k[frameC].quat, t0);
            k2 = keys2[i];
            Slerp(second, k2[frameB].quat, k2[frameD].quat, t1);
            Slerp(out[i].quat, first, second, t2);
        }
        break;
    }
    }

    gp4::stdcall_<0x0055d0b3, int>(self->matrices + index * 0x40, self->objects[index].rotation);
    *(uint32_t*)(self->matrices + index * 0x40 + 0x30) = self->objects[index].position[0];
    *(uint32_t*)(self->matrices + index * 0x40 + 0x34) = self->objects[index].position[1];
    *(uint32_t*)(self->matrices + index * 0x40 + 0x38) = self->objects[index].position[2];
}
GP4_IMPL(0x004f2200, FUN_004f2200,
         "thiscall(ptr[0x220]:{0x188:ptr[8]:{4:u32[0..3]}, 0x210:ptr[0x80]:bytes, 0x218:ptr[0x140]:{"
         "0:ptr[0xc]:{0*3/4:ptr[0x54]:{0*21/4:f32{=-2.5,0.1,1.0,3.7,1000.3,-0.0125,7.77}}}, "
         "4:ptr[0xc]:{0*3/4:ptr[0x54]:{0*21/4:f32{=-1.5,0.3,0.7,2.9,333.3,-0.011}}}, "
         "8:f32{=0.0,0.3,0.5,0.7,1.0}, 0xc:f32{=0.1,0.6,0.9}, 0x10:f32{=0.2,0.45,0.8}, "
         "0x14:u32[0..2], 0x18:u32[0..2], 0x1c:u32[0..2], 0x20:u32[0..2], 0x24:u32[1..6], "
         "0x68*3/4:u32, 0x80*4/4:f32{=0.0,0.5,-0.5,0.7,1.0}, 0x90:ptr[0x60]:bytes, "
         "0xa0:ptr[0xc]:{0*3/4:ptr[0x54]:{0*21/4:f32{=-2.5,0.1,1.0,3.7,1000.3,-0.0125,7.77}}}, "
         "0xa4:ptr[0xc]:{0*3/4:ptr[0x54]:{0*21/4:f32{=-1.5,0.3,0.7,2.9,333.3,-0.011}}}, "
         "0xa8:f32{=0.0,0.3,0.5,0.7,1.0}, 0xac:f32{=0.1,0.6,0.9}, 0xb0:f32{=0.2,0.45,0.8}, "
         "0xb4:u32[0..2], 0xb8:u32[0..2], 0xbc:u32[0..2], 0xc0:u32[0..2], 0xc4:u32[1..6], "
         "0x108*3/4:u32, 0x120*4/4:f32{=0.0,0.5,-0.5,0.7,1.0}, 0x130:ptr[0x60]:bytes}}, u32{=0,1}) -> void")
