#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Mat_0048a340 { uint32_t m[16]; };
struct Vec_0048a340 { uint32_t x, y, z, w; };
struct Mesh_0048a340 { uint32_t Unknown00; uint8_t* Objects[1]; };
struct Self_0048a340 {
    uint8_t Unknown00[4];
    Mesh_0048a340* Meshes[5];
    uint8_t Unknown18[0x30 - 0x18];
    uint32_t Value30[25];
    uint8_t Unknown94[0x50];
    uint8_t StepE4[25];
    uint8_t Unknownfd[3];
    uint32_t Blend100[25];
    uint8_t Unknown164[0x190 - 0x164];
    uint8_t Flag190;
    uint8_t Unknown191[0x334 - 0x191];
    Mat_0048a340 Matrix334;
    uint8_t Unknown374[0x4a07 - 0x374];
    uint8_t Flag4a07;
};
#pragma pack(pop)

// FUNCTION: GP4 0x0048a340
int32_t __fastcall FUN_0048a340(Self_0048a340* self, void* /*edx*/, const uint32_t* position,
                                const void* transform, uint32_t offsetY, float scale)
{
    const int32_t saved = GP4_GLOBAL(int32_t, 0x00a6634c);
    GP4_GLOBAL(int32_t, 0x00a6634c) = 0;

    Vec_0048a340 in;
    in.x = position[0];
    in.y = position[1];
    in.z = position[2];
    in.w = 0;
    Mat_0048a340 out;  // the original reserves 64 bytes here
    gp4::stdcall_<0x0055d871, void>(&out, &in, transform);

    const Mat_0048a340 original = self->Matrix334;
    Mat_0048a340 local = self->Matrix334;
    local.m[13] = offsetY;
    local.m[12] = 0;
    local.m[14] = 0;
    self->Matrix334 = local;
    self->Flag190 = 0;
    self->Flag4a07 = 1;
    gp4::thiscall_<0x0048a5c0, void>(self, scale, 0);

    for (int k = 0; k < 5; ++k) {
        for (uint32_t i = 0; i < GP4_ARRAY(uint32_t, 0x00644294)[k]; ++i) {
            gp4::thiscall_<0x00457300, void>(self->Meshes[k]->Objects[i], -1);
            gp4::thiscall_<0x00457260, void>(self->Meshes[k]->Objects[i],
                                             gp4::cdecl_<0x0045ee70, uint32_t>(6), -1, 0);
        }
    }

    uint8_t visible[25];
    uint8_t* flags = reinterpret_cast<uint8_t*>(self) + 0x2d5;
    for (uint32_t n = 0; n < 25; ++n) {
        const uint8_t value = flags[n * 0x2a0];
        flags[n * 0x2a0] = 0;
        visible[n] = value;
    }

    gp4::cdecl_<0x0045ee70, uint8_t*>(GP4_GLOBAL(uint8_t, 0x00a4d5e8) ? 0x12 : 0xd)[0x61] = 0;
    gp4::thiscall_<0x00488ed0, void>(self, &out, 0);
    gp4::cdecl_<0x0045ee70, uint8_t*>(GP4_GLOBAL(uint8_t, 0x00a4d5e8) ? 0x12 : 0xd)[0x61] = 1;

    for (uint32_t n = 0; n < 25; ++n) {
        flags[n * 0x2a0] = visible[n];
    }

    for (int k = 0; k < 5; ++k) {
        for (uint32_t i = 0; i < GP4_ARRAY(uint32_t, 0x00644294)[k]; ++i) {
            gp4::thiscall_<0x00457410, void>(self->Meshes[k]->Objects[i], -1);
        }
    }

    if (GP4_GLOBAL(uint8_t, 0x00a4d694)) {
        for (int i = 0; i < 25; ++i) {
            self->Value30[i] = GP4_ARRAY(uint32_t, 0x00a4d460)[i];
            self->StepE4[i] = GP4_ARRAY(uint8_t, 0x00a4d42c)[i];
            self->Blend100[i] = GP4_ARRAY(uint32_t, 0x00a4d3c8)[i];
        }
        GP4_GLOBAL(uint8_t, 0x00a4d694) = 0;
    }

    self->Matrix334 = original;
    self->Flag190 = 0;
    self->Flag4a07 = 1;
    GP4_GLOBAL(int32_t, 0x00a6634c) = saved;
    return saved;
}
GP4_IMPL(0x0048a340, FUN_0048a340, "thiscall(ptr[0x4a40]:{*bytes, 4*5/4:ptr[0x20]:{4*3/4:ptr[0x200]:{0x1b0:u32{=0}}}, 0x30*25/4:f32{=-2.0,-0.5,0.0,0.25,1.0,3.0}, 0x334*16/4:f32{=-2.0,-0.5,0.0,0.25,1.0,3.0}, 0x4a04:u8{=0}}, ptr[0x10]:f32{=-2.0,-0.5,0.0,0.25,1.0,3.0}, ptr[0x40]:f32{=-2.0,-0.5,0.0,0.25,1.0,3.0}, i32, i32{=0xbf800000,0xbf000000,0x3f800000}) -> i32; gfields={0x00644294*5/4:u32{=0,1,2,3}, 0x006444d0*25/4:u32{=0,1,2,3,4}, 0x00a4d5ec*25/4:f32{=-2.0,-0.5,0.0,0.25,0.5,1.0,2.0,3.0}, 0x009fb410:u32, 0x009fb42c:ptr[0x68]:bytes, 0x009fb440:ptr[0x68]:bytes, 0x00a4d5e8:u8{=0,1}, 0x00a4d694:u8{=0,1}, 0x00a6634c:u32}")
