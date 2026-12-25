#include <gp4/gp4.h>
#include <gp4/x87.h>

typedef void (__stdcall *OutputDebugStringA_4eb8a0)(const char*);

#pragma pack(push, 1)
struct Args_4eb8a0 { int32_t a[20]; };
struct Mat_4eb8a0 { float m[16]; };
struct Vec_4eb8a0 { float x, y, z; };
struct Key_4eb8a0 { Vec_4eb8a0 pos; float quat[4]; };
struct Anim_4eb8a0 {
    int32_t Unknown00;
    int32_t Kind04;
    int32_t Count08;
    int32_t* Times0c;
    Key_4eb8a0* Keys10;
    Mat_4eb8a0 Matrix14;
    uint8_t Unknown54[0xc];
};
struct Car_4eb8a0 {
    uint8_t Unknown00[8];
    float T08;
    uint8_t Unknown0c[8];
    int32_t Frame14;
    uint8_t Unknown18[0x60];
    float Offset78;
    uint8_t Unknown7c[0x24];
};
struct Track_4eb8a0 {
    uint8_t Unknown00[0x24];
    Vec_4eb8a0* Points24;
};
struct Slot_4eb8a0 {
    uint8_t Flag00;
    uint8_t Flag01;
    uint8_t Unknown02;
    uint8_t Value03;
    uint8_t Flag04;
    uint8_t Unknown05[3];
    Mat_4eb8a0 Matrix08;
};
struct Self_4eb8a0 {
    uint8_t Unknown00[0xc];
    int32_t Base0c;
    uint8_t Unknown10[8];
    int32_t* Anims18;
    int32_t Set1c;
    uint8_t Unknown20[0x14];
    Track_4eb8a0* Tracks34;
    uint8_t Unknown38[4];
    Anim_4eb8a0* Anim3c;
    int8_t* Types40;
    Car_4eb8a0* Cars44;
};
struct Layout_4eb8a0 {
    uint8_t Unknown00[0x18];
    int32_t* Base18;
    uint8_t Unknown1c[0x18];
    int32_t First34;
    int32_t Second38;
};
struct Lod_4eb8a0 {
    uint8_t Unknown00[0x28];
    int32_t Index28;
    uint8_t Unknown2c[0x5c];
};
struct Scene_4eb8a0 {
    uint8_t Unknown00[0x44];
    Lod_4eb8a0* Lods44;
    uint8_t* Targets48;
};
#pragma pack(pop)

#define DAT_00a539bc GP4_GLOBAL(Layout_4eb8a0*, 0x00a539bc)
#define DAT_00a539c0 GP4_GLOBAL(Scene_4eb8a0*, 0x00a539c0)
#define DAT_00aa0820 GP4_GLOBAL(Vec_4eb8a0*, 0x00aa0820)
#define DAT_00aa1ae8 GP4_GLOBAL(Mat_4eb8a0*, 0x00aa1ae8)

// FUNCTION: GP4 0x004eb8a0
void __fastcall FUN_004eb8a0(Self_4eb8a0* self, void* /*edx*/, Args_4eb8a0 args,
                             int car, int view, int useFirst, int value)
{
    namespace x = gp4::x87;
    int anim = *(int32_t*)args.a[7];
    Car_4eb8a0* rec = &self->Cars44[car];
    int frame = rec->Frame14;
    float t = rec->T08;
    if (anim >= 1000) anim = anim + self->Base0c - 1000;
    int index;
    if ((uint8_t)useFirst)
        index = self->Anims18[anim * 2];
    else
        index = self->Anims18[anim * 2 + 1];
    int local = car - DAT_00a539bc->Base18[view];
    if (index != -1) {
        int side = view;
        int kind = self->Anim3c[index].Kind04;
        Layout_4eb8a0* layout = DAT_00a539bc;
        if (view >= layout->First34) {
            side = view - layout->First34;
            if (side >= layout->Second38) side -= layout->Second38;
        }
        int entry = kind + self->Set1c * 13;
        int number = GP4_ARRAY(uint8_t, 0x00664258)[entry] * side
            + GP4_ARRAY(int8_t, 0x00664278)[local + entry * 20]
            + GP4_ARRAY(int32_t, 0x00664224)[kind];
        if (!(uint8_t)useFirst && (kind == 10 || kind == 12)) number++;
        Slot_4eb8a0* slot = (Slot_4eb8a0*)((uint8_t*)self + 0x26b0 + number * 0x48);
        uint8_t done = slot->Flag01;
        slot->Value03 = (uint8_t)value;
        if (done) return;

        Mat_4eb8a0 heading;
        heading.m[0] = -*(float*)&args.a[13];
        heading.m[1] = 0.0f;
        heading.m[2] = *(float*)&args.a[12];
        heading.m[3] = 0.0f;
        heading.m[4] = 0.0f;
        heading.m[5] = 1.0f;
        heading.m[6] = 0.0f;
        heading.m[7] = 0.0f;
        heading.m[8] = -*(float*)&args.a[12];
        heading.m[9] = 0.0f;
        heading.m[10] = -*(float*)&args.a[13];
        heading.m[11] = 0.0f;
        *(int32_t*)&heading.m[12] = args.a[8];
        heading.m[13] = 0.0f;
        *(int32_t*)&heading.m[14] = args.a[9];
        heading.m[15] = 1.0f;

        float quat[4];
        gp4::stdcall_<0x0055df83, int>(quat, self->Anim3c[index].Keys10[frame].quat,
                                       self->Anim3c[index].Keys10[frame + 1].quat, t);
        Key_4eb8a0* keys = self->Anim3c[index].Keys10;
        Key_4eb8a0* k0 = &keys[frame];
        Key_4eb8a0* k1 = &keys[frame + 1];
        x::Ext px = (x::ext_f32(k1->pos.x) - x::ext_f32(k0->pos.x)) * x::ext_f32(t) + x::ext_f32(k0->pos.x);
        Vec_4eb8a0 pos;
        pos.y = x::narrow_f32((x::ext_f32(k1->pos.y) - x::ext_f32(k0->pos.y)) * x::ext_f32(t) + x::ext_f32(k0->pos.y));
        x::Ext pz = (x::ext_f32(k1->pos.z) - x::ext_f32(k0->pos.z)) * x::ext_f32(t) + x::ext_f32(k0->pos.z);
        Vec_4eb8a0* points = self->Tracks34[anim].Points24;
        Vec_4eb8a0* p1 = &points[frame + 1];
        Vec_4eb8a0* p0 = &points[frame];
        x::Ext qx = (x::ext_f32(p1->x) - x::ext_f32(p0->x)) * x::ext_f32(t) + x::ext_f32(p0->x);
        float qz = x::narrow_f32((x::ext_f32(p1->z) - x::ext_f32(p0->z)) * x::ext_f32(t) + x::ext_f32(p0->z));
        pos.x = x::narrow_f32(qx + px);
        pos.z = x::narrow_f32(x::ext_f32(qz) + pz);

        Mat_4eb8a0 rotation;
        gp4::stdcall_<0x0055d0b3, int>(&rotation, quat);

        Mat_4eb8a0 local_matrix;
        int type = self->Types40[index];
        int blend = 0;
        switch (type) {
        case 3:
            if (frame + 1 <= 7) blend = 1;
            goto build;
        case 4:
            if (frame >= self->Anim3c[index].Count08 - 7) blend = 2;
            goto build;
        case 0:
        case 1:
        case 2:
        build:
        {
            gp4::stdcall_<0x0055c3ee, int>(&local_matrix, &self->Anim3c[index].Matrix14, &rotation);
            *(Vec_4eb8a0*)&local_matrix.m[12] = pos;
            gp4::stdcall_<0x0055c3ee, int>(&local_matrix, &local_matrix, &heading);
            gp4::stdcall_<0x0055c3ee, int>(&slot->Matrix08, &local_matrix, &DAT_00aa1ae8[view]);
            slot->Matrix08.m[12] = DAT_00aa0820[view].x + slot->Matrix08.m[12];
            slot->Matrix08.m[13] = DAT_00aa0820[view].y + slot->Matrix08.m[13];
            x::Ext sz = x::ext_f32(DAT_00aa0820[view].z) + x::ext_f32(slot->Matrix08.m[14]);
            slot->Matrix08.m[14] = x::narrow_f32(sz);
            if (blend) {
                Anim_4eb8a0* a = &self->Anim3c[index];
                int32_t* times = a->Times0c;
                Scene_4eb8a0* scene = DAT_00a539c0;
                x::Ext s;
                if (blend == 1) {
                    int t0 = times[frame];
                    int delta = times[frame + 1] - t0;
                    s = (x::ext_i32(delta) * x::ext_f32(t) + x::ext_i32(t0)) / x::ext_i32(times[7]);
                } else {
                    int count = a->Count08;
                    int t0 = times[frame];
                    int start = times[count - 7];
                    int delta = times[frame + 1] - t0;
                    int span = times[count - 1] - start;
                    s = (x::ext_i32(delta) * x::ext_f32(t) + x::ext_i32(t0) - x::ext_i32(start)) / x::ext_i32(span);
                }
                float zf = x::narrow_f32(sz);
                int lod = scene->Lods44[view].Index28;
                int k = GP4_ARRAY(int8_t, 0x00664494)[local];
                uint8_t* base = scene->Targets48 + lod * 160 + k * 12;
                float ax = *(float*)(base + 32);
                float ay = *(float*)(base + 36);
                float az = *(float*)(base + 40);
                x::Ext cx = x::ext_f32(slot->Matrix08.m[12]);
                x::Ext cy = x::ext_f32(slot->Matrix08.m[13]);
                if (blend == 1) {
                    slot->Matrix08.m[12] = x::narrow_f32((cx - x::ext_f32(ax)) * s + x::ext_f32(ax));
                    slot->Matrix08.m[13] = x::narrow_f32((cy - x::ext_f32(ay)) * s + x::ext_f32(ay));
                    slot->Matrix08.m[14] = x::narrow_f32((x::ext_f32(zf) - x::ext_f32(az)) * s + x::ext_f32(az));
                } else {
                    slot->Matrix08.m[12] = x::narrow_f32((x::ext_f32(ax) - cx) * s + cx);
                    slot->Matrix08.m[13] = x::narrow_f32((x::ext_f32(ay) - cy) * s + cy);
                    slot->Matrix08.m[14] = x::narrow_f32((x::ext_f32(az) - x::ext_f32(zf)) * s + x::ext_f32(zf));
                }
            }
            break;
        }
        default:
            GP4_IAT(OutputDebugStringA_4eb8a0, 0x005f0290)(GP4_ARRAY(const char, 0x00664928));
            break;
        }
        slot->Flag04 = 0;
        slot->Flag00 = 1;
        slot->Flag01 = 1;
        if (kind == 11) {
            slot->Matrix08.m[13] = self->Cars44[car].Offset78 + slot->Matrix08.m[13];
            gp4::thiscall_<0x004eefd0, int>(self, car, side, number);
        } else if (kind == 6) {
            gp4::thiscall_<0x004ee2c0, int>(self, car, view, number, value);
        }
    }
    if (GP4_GLOBAL(uint8_t, 0x00aa1b54) && view < GP4_GLOBAL(int32_t, 0x00aa1b20)) {
        if (car % GP4_GLOBAL(int32_t, 0x00aa1b30) == 16)
            gp4::thiscall_<0x004ee2c0, int>(self, car, view, 0, value);
    }
    if ((uint8_t)useFirst && self->Anims18[anim * 2 + 1] != -1)
        gp4::thiscall_<0x004eb8a0, int>(self, args, car, view, 0, value);
}
GP4_IMPL(0x004eb8a0, FUN_004eb8a0, "thiscall(ptr[0x89fc]:{0x26b8*72:f32{=0.0,1.0,-1.0,0.5,2.0},0x26b1*80/0x48:u8{=0,0,0,1},0xc:u32{=0},0x18:ptr[0x40]:{0*8/4:u32{=0,1,2,0xffffffff}},0x1c:u32{=0,1},0x34:ptr[0x80]:{0x24:ptr[0x200]:f32{=0.0,1.0,-1.0,0.5,3.0},0x4c:ptr[0x200]:f32{=0.0,1.0,-2.0,0.25}},0x3c:ptr[0x120]:{4*3/0x60:u32{=0,1,6,10,11,12},8*3/0x60:u32{=8,9,12},0xc*3/0x60:ptr[0x80]:i32[1..200],0x10*3/0x60:ptr[0x200]:f32{=0.0,1.0,-1.0,0.5,0.3},0x14*16/4:f32{=0.0,1.0,-1.0,0.5}},0x40:ptr[0x10]:u8{=0,1,2,3,4,0xff},0x44:ptr[0x2000]:{0xa90:ptr[0x80]:f32,0x1e90:ptr[0x80]:f32,8*17/0xa0:f32{=0.25,0.5,0.0,0.9},0x14*17/0xa0:u32[0..8],0x78*17/0xa0:f32{=0.5,-1.0,3.0}},0x8968:ptr[0x30]:{0x18:u32[0..3],0x2c:i32[4..8]},0x8970:ptr[0x30]:{0x18:u32{=0},0x2c:i32[0..4]},0x89c8:ptr[0x30]:{0x18:ptr[0x100]:f32,0x2c:ptr[0x200]:{0*128:f32{=0.0,1.0,-1.0,0.5,3.0}}},0x89f4:u32[0..3]}, i32, i32, i32, i32, i32, i32, i32, ptr[0x10]:{0:u32{=0,1,1001}}, f32{=0.0,1.0,-1.0,0.5}, f32{=0.0,1.0,-1.0,2.5}, i32, i32, f32{=0.0,1.0,-1.0,0.5}, f32{=0.0,1.0,-1.0,0.25}, i32, i32, i32, i32, i32, i32, i32{=0,1,2}, i32[0..3], i32{=0,1}, i32[0..3]) -> void; gfields={0x00aa1b54:u8{=0,1},0x00aa1b20:u32[0..4],0x00aa1b30:u32{=0x20},0x00a539bc:ptr[0x214]:{0x18:ptr[0x40]:u32{=0,1},0x34:u32{=2},0x38:u32{=1},0x210:ptr[0xc40]:f32},0x00a539c0:ptr[0x80]:{0x44:ptr[0x400]:{0x28*4/0x88:u32[0..3]},0x48:ptr[0x1000]:f32{=0.0,1.0,-1.0,0.5,3.0}},0x00aa1ae8:ptr[0x200]:f32{=0.0,1.0,-1.0,0.5},0x00aa0820:ptr[0x80]:f32{=0.0,1.0,-1.0,0.5},0x00a96a88:i32[0..100],0x00a96aa4:u8{0,0,0,0},0x00a9eb6c:f32{=0.0,0.25},0x00a9eb74:f32{=0.0,0.25},0x00a94f79*4/60:u8{=0,1,2,3},0x00a97c30:u8{=0,1,1},0x00a97c34:i32{=0,1},0x00a9817c:u8{=0,1},0x00a98180:i32{=0,1},0x00a97c38*168/4:f32{=0.0,0.0,0.0,0.01,1.0,-2.5},0x00a97edc*112/4:f32{=0.0,0.5,1.0,-1.0},0x00a98184*168/4:f32{=0.0,0.0,0.0,0.01,1.0,-2.5},0x00a98428*112/4:f32{=0.0,0.5,1.0,-1.0},0x00a96b40*33/4:f32,0x00a96bc4*12/1:u8,0x00a96bd0*30/4:f32,0x00a96c58*990/4:f32,0x00a97bd0*12/1:u8{=0,1,2,3},0x00a97bdc*12/1:u8{=1,1,1,0},0x00a97bf0*4/1:u8{=0,1}}")
