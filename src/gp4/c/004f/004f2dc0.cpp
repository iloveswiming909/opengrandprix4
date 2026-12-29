#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Vec3_004f2dc0 { float x, y, z; };
struct Matrix_004f2dc0 { float m[16]; };
struct Frustum_004f2dc0 { uint32_t d[49]; };
struct Record_004f2dc0 {
    uint8_t Unknown00[0x38];
    uint32_t Value38;
    uint8_t Unknown3c[0x68 - 0x3c];
    Vec3_004f2dc0 Local68;
    Vec3_004f2dc0 World74;
    uint8_t Unknown80[0xa0 - 0x80];
};
struct Entry_004f2dc0 {
    uint8_t Unknown00[0x1c];
    uint32_t* Pair1c;
};
struct Self_004f2dc0 {
    uint8_t Unknown00[0x14];
    int32_t* Counts14;
    uint8_t Unknown18[0x24 - 0x18];
    uint8_t* Flags24;
    uint8_t Unknown28[0x30 - 0x28];
    int32_t Count30;
    int32_t Count34;
    uint8_t Unknown38[0x1fc - 0x38];
    uint8_t* Flags1fc;
    uint8_t* Flags200;
    uint8_t Unknown204[0x20c - 0x204];
    uint8_t* Flags20c;
    uint8_t Unknown210[4];
    uint8_t* Flags214;
    Record_004f2dc0* Records218;
    uint8_t Unknown21c[0x224 - 0x21c];
    int32_t Value224;
    uint8_t Unknown228[0x3c0 - 0x228];
    uint8_t Unknown3c0[0x650 - 0x3c0];
    Entry_004f2dc0* Entries650;
};
#pragma pack(pop)

typedef Matrix_004f2dc0 M_004f2dc0;

// Per-frame visibility pass over the crews and their figures: stores the eye position (the origin
// through the inverse view matrix), places each figure in the world, tests it against the frustum
// with a 1.5 radius and sets the per-crew (+0x200) and per-figure (+0x214) visible flags.
// FUNCTION: GP4 0x004f2dc0
void __fastcall FUN_004f2dc0(Self_004f2dc0* self, void* /*edx*/, uint32_t arg0, Frustum_004f2dc0 frustum,
                             Matrix_004f2dc0 view)
{
    float figureRadius = 1.5f;
    Matrix_004f2dc0 inverse;
    gp4::stdcall_<0x0055c8fa, void*>(&inverse, (void*)0, &view);
    Vec3_004f2dc0 eye;
    eye.x = 0.0f;
    eye.y = 0.0f;
    eye.z = 0.0f;
    gp4::stdcall_<0x0055bdef, void*>(&eye, &eye, &inverse);
    GP4_GLOBAL(Vec3_004f2dc0, 0x00a9ec20) = eye;

    int k = 0;
    bool pending = false;
    if (self->Value224 == 0)
        return;
    for (int i = 0; i < self->Count30; ++i) {
        if (self->Flags1fc[i] == 0) {
            self->Flags200[i] = 0;
            k += self->Counts14[i];
            continue;
        }
        int visible = 0;
        if (i < self->Count34) {
            Vec3_004f2dc0 pos = GP4_GLOBAL(Vec3_004f2dc0*, 0x00aa0820)[i];
            if (gp4::cdecl_<0x00446620, int>(&frustum, (void*)self->Unknown3c0, &pos, 0, 0, 0) == 0)
                self->Flags200[i] = 0;
            else
                self->Flags200[i] = 1;
            for (int j = 0; j < self->Counts14[i]; ++j, ++k) {
                if (self->Flags20c[k] != 0) {
                    if (self->Flags24[k] == 0) {
                        uint32_t* pair = self->Entries650[k].Pair1c;
                        gp4::thiscall_<0x004eff90, int>(self, self->Records218[k].Value38, pair[0], pair[1], k);
                        pending = true;
                    }
                    Record_004f2dc0* rec = &self->Records218[k];
                    const float* m = GP4_GLOBAL(M_004f2dc0*, 0x00aa1ae8)[i].m;
                    Vec3_004f2dc0 t;
                    t.x = m[8] * rec->Local68.z + m[4] * rec->Local68.y + rec->Local68.x * m[0] + m[12];
                    t.y = m[9] * rec->Local68.z + m[5] * rec->Local68.y + m[1] * rec->Local68.x + m[13];
                    t.z = m[10] * rec->Local68.z + m[6] * rec->Local68.y + m[2] * rec->Local68.x + m[14];
                    t.x = gp4::x87::to_f32(t.x);
                    t.z = gp4::x87::to_f32(t.z);
                    rec->World74.x = t.x + GP4_GLOBAL(Vec3_004f2dc0*, 0x00aa0820)[i].x;
                    self->Records218[k].World74.z = t.z + GP4_GLOBAL(Vec3_004f2dc0*, 0x00aa0820)[i].z;
                    *(uint32_t*)&self->Records218[k].World74.y = 0x44bb8000;
                    Record_004f2dc0* r2 = &self->Records218[k];
                    double h = gp4::thiscall_<0x004fcd40, double>(self, i, self->Records218[k].World74);
                    r2->World74.y = (float)(h + r2->Local68.y);
                    if (gp4::cdecl_<0x00446620, int>(&frustum, &figureRadius, &self->Records218[k].World74, 0, 0, 0) == 0) {
                        self->Flags214[k] = 0;
                    } else {
                        uint8_t shown = self->Flags200[i];
                        if (shown != 0) {
                            if (GP4_GLOBAL(uint8_t, 0x00aa1b54) == 0 && i < GP4_GLOBAL(int32_t, 0x00aa1b20) &&
                                k % GP4_GLOBAL(int32_t, 0x00aa1b30) == 4) {
                                int state = GP4_ARRAY(int32_t, 0x00a95614)[i];
                                if (state >= 0x24 && state <= 0x29) {
                                    if (GP4_GLOBAL(uint8_t, 0x00aa1b55) != i) {
                                        self->Flags214[k] = 0;
                                    } else {
                                        self->Flags214[k] = 1;
                                        ++visible;
                                    }
                                } else {
                                    self->Flags214[k] = 1;
                                    ++visible;
                                }
                            } else if (shown != 0) {
                                self->Flags214[k] = 1;
                                ++visible;
                            }
                        }
                    }
                    if (pending && GP4_GLOBAL(uint8_t, 0x00a96a8f) == 0) {
                        gp4::thiscall_<0x004f27b0, int>(self, self->Records218[k].Value38, k, self->Flags214[k]);
                        pending = false;
                        self->Flags24[k] = 1;
                    }
                }
            }
            if (visible == 0)
                self->Flags200[i] = 0;
        } else {
            self->Flags200[i] = 1;
            for (int j = 0; j < self->Counts14[i]; ++j, ++k) {
                if (self->Flags20c[k] != 0) {
                    if (self->Flags24[k] == 0) {
                        uint32_t* pair = self->Entries650[k].Pair1c;
                        gp4::thiscall_<0x004eff90, int>(self, self->Records218[k].Value38, pair[0], pair[1], k);
                        pending = true;
                    }
                    Record_004f2dc0* rec = &self->Records218[k];
                    Vec3_004f2dc0 at = rec->Local68;
                    *(uint32_t*)&at.y = 0x44bb8000;
                    rec->World74 = rec->Local68;
                    float* height = &self->Records218[k].World74.y;
                    uint32_t scratch[2];
                    double drop = gp4::thiscall_<0x004fcb60, double>(self, *(uint32_t*)&at.x, *(uint32_t*)&at.y,
                                                                     *(uint32_t*)&at.z, (void*)scratch);
                    *height = (float)(drop + *height);
                    if (gp4::cdecl_<0x00446620, int>(&frustum, &figureRadius, &self->Records218[k].World74, 0, 0, 0) == 0) {
                        self->Flags214[k] = 0;
                    } else {
                        self->Flags214[k] = 1;
                        ++visible;
                    }
                    if (pending && GP4_GLOBAL(uint8_t, 0x00a96a8f) == 0) {
                        gp4::thiscall_<0x004f27b0, int>(self, self->Records218[k].Value38, k, self->Flags214[k]);
                        pending = false;
                        self->Flags24[k] = 1;
                    }
                }
                if (visible == 0)
                    self->Flags200[i] = 0;
            }
        }
    }
    gp4::thiscall_<0x004f3390, int>(self, arg0);
}
GP4_IMPL(0x004f2dc0, FUN_004f2dc0, "thiscall(ptr[0x660]:{0x14:ptr[0x20]:{0:i32{=5,5,5,5,5,1,0},4:i32{=3,2,0},8:i32{=0,1}},0x24:ptr[0x10]:u8{=0,1,1,1},0x30:i32{=3,3,2,1,0}, 0x34:i32{=0,1,2,3,3}, 0x1fc:ptr[0x10]:u8{=0,1,1,1}, 0x200:ptr[0x10]:bytes, 0x20c:ptr[0x10]:u8{=0,1,1,1}, 0x214:ptr[0x10]:bytes, 0x218:ptr[0x640]:{0*400/4:f32, 0x68*10/160:f32{0.5,-1.25,3.0,12.5,-20.0}, 0x6c*10/160:f32{0.5,-1.25,3.0,12.5,-20.0}, 0x70*10/160:f32{0.5,-1.25,3.0,12.5,-20.0}}, 0x224:u32{=0,1,1,1,1,1,1,1}, 0x3c0:f32{=1.0,4.0,40.0}, 0x3c4*15/4:f32, 0x41c*3/16:f32{=0,0.125,-0.25}, 0x420*3/16:f32{=1.0,0.875,-1.0}, 0x424*3/16:f32{=0,0.0625,-0.25}, 0x428*3/16:f32{=0,-1.5,25.0},0x650:ptr[0x140]:{0x1c*10/32:ptr[0x10]:{0:u32{=1,2},4:ptr[0x140]:{0:u32{=0},0x1c:ptr[0x10]:{0:u32{=0}},0x4c:ptr[0x10]:bytes,0x6c:ptr[0x10]:{0:u32{=0}},0x9c:ptr[0x10]:bytes}}},0x188:ptr[0x30]:{4:u32{=0}}, 0x210:ptr[0x300]:bytes, 0x18c:ptr[0x40]:{0x1c:ptr[0x10]:{0:u32{=0},4:u32{=100}},0x20:u32[0..3],0x24:ptr[0x20]:f32}, 0x190:ptr[0x200]:u32{=0},0x18:ptr[0x20]:{0:i32[0..3],4:i32[0..3],8:i32[0..3]}, 0x208:ptr[0x20]:bytes, 0xcc:ptr[0x10]:{4:ptr[0x4000]+0x2000:u32{=0},8:ptr[0x4000]+0x2000:u32{=0}},0x2c:ptr[0x40]:u32{=0},0xd0:ptr[0x40]:i32[0..20], 0xd4:ptr[0x40]:i32[0..3], 0xd8:ptr[0x40]:i32[0..20],0xdc:ptr[0x10]:u8{=0,1}, 0xe0:ptr[0x10]:u8{=0,1},0x44:u32[0..3], 0x204:ptr[0x20]:bytes, 0x580:u32[0..3], 0x5a0:u32[0..3], 0x5c0:u32[0..3], 0x5e0:u32[0..3], 0x584:u32[0..3], 0x5a4:u32[0..3], 0x5c4:u32[0..3], 0x5e4:u32[0..3], 0x620:ptr[0x40]:{0:i32{=0}}, 0x624:ptr[0x40]:f32}, u32[0..3], f32{=0,0,0,0.0078125,-0.015625}, f32{=0,0,0,0.0078125,-0.015625}, f32{=0,0,0,0.0078125,-0.015625}, f32{=-100,-100,-37.5,1.25,2.0}, f32{=0,0,0,0.0078125,-0.015625}, f32{=0,0,0,0.0078125,-0.015625}, f32{=0,0,0,0.0078125,-0.015625}, f32{=-100,-100,-37.5,-1.0,-1.25}, f32{=0,0,0,0.0078125,-0.015625}, f32{=0,0,0,0.0078125,-0.015625}, f32{=0,0,0,0.0078125,-0.015625}, f32{=-100,-100,-37.5,-1.0,-1.25}, f32{=0,0,0,0.0078125,-0.015625}, f32{=0,0,0,0.0078125,-0.015625}, f32{=0,0,0,0.0078125,-0.015625}, f32{=-100,-100,-37.5,-1.0,-1.25}, f32{=0,0,0,0.0078125,-0.015625}, f32{=0,0,0,0.0078125,-0.015625}, f32{=0,0,0,0.0078125,-0.015625}, f32{=-100,-100,-37.5,-1.0,2.0},f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32) -> void; globals=layout=mesh_00453330; gfields={0x00aa0820:ptr[0x40]:f32{10.0,-35.5,80.25,0.75}, 0x00aa1ae8:ptr[0xc8]:f32{0,1.0,-0.5,0.70710678}, 0x00a95614:i32{=0x20,0x24,0x26,0x29,0x2a}, 0x00a95618:i32[0x20..0x2c], 0x00a9561c:i32[0x20..0x2c], 0x00aa1b20:i32{=0,1,3,3}, 0x00aa1b30:i32{=5,5,5,1}, 0x00aa1b54:u8{=0,0,0,0,1}, 0x00aa1b55:u8{=0,1,2}, 0x00a96a8f:u8{=0,0,1}, 0x0066d7a4:u8{=0,0x80}, 0x00679bd8:u32[0..8], 0x006f3ad8:u32[2..8]}")
