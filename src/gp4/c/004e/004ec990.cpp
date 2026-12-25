#include <gp4/gp4.h>
#include <gp4/x87.h>

typedef void(__stdcall* OutputDebugStringA_t)(const char*);

// FUNCTION: GP4 0x004ec990
void __fastcall FUN_004ec990(uint8_t* self, void* /*edx*/, int node, int id, int lapIndex, int flag)
{
    using namespace gp4::x87;
    const int recOff = id * 0xa0;
    const uint8_t* rec = *(uint8_t**)(self + 0x44) + recOff;
    float pos[3];
    uint32_t quat[4];
    pos[0] = *(const float*)(rec + 0x68);
    *(uint32_t*)&pos[1] = *(const uint32_t*)(rec + 0x6c);
    *(uint32_t*)&pos[2] = *(const uint32_t*)(rec + 0x70);
    quat[0] = *(const uint32_t*)(rec + 0x80);
    quat[1] = *(const uint32_t*)(rec + 0x84);
    quat[2] = *(const uint32_t*)(rec + 0x88);
    quat[3] = *(const uint32_t*)(rec + 0x8c);
    const int key = *(const int*)(rec + 0x14);
    const uint32_t blend = *(const uint32_t*)(rec + 8);
    if (node < 1000) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x00664950));
        return;
    }
    const int index = node + *(int*)(self + 0xc) - 1000;
    if (index == -1) return;
    const int nodeOff = index * 0x60;
    const uint8_t* entryNode = *(uint8_t**)(self + 0x3c) + nodeOff;
    if (*(const uint32_t*)(entryNode + 0x10) == 0) return;
    const int type = *(const int*)(entryNode + 4);

    const uint8_t* info = GP4_GLOBAL(uint8_t*, 0x00a539bc);
    int lap = lapIndex;
    const int m = id - (*(int**)(info + 0x18))[lapIndex];
    const int count = *(const int*)(info + 0x34);
    if (lapIndex >= count) {
        lap = lapIndex - count;
        const int count2 = *(const int*)(info + 0x38);
        if (lap >= count2) lap -= count2;
    }
    const int group = type + *(int*)(self + 0x1c) * 13;
    const int idx = GP4_ARRAY(int8_t, 0x00664278)[group * 20 + m] +
                    GP4_ARRAY(uint8_t, 0x00664258)[group] * lap + GP4_ARRAY(int32_t, 0x00664224)[type];
    uint8_t* entry = self + idx * 0x48;
    const uint8_t done = entry[0x26b1];
    entry[0x26b3] = (uint8_t)flag;
    if (done != 0) return;

    float first[16];
    gp4::stdcall_<0x0055d0b3, int>(first, quat);
    first[12] = pos[0];
    first[14] = pos[2];

    const uint8_t* keys = *(uint8_t**)(*(uint8_t**)(self + 0x3c) + nodeOff + 0x10);
    float q[4];
    gp4::stdcall_<0x0055df83, int>(q, keys + key * 0x1c + 0xc, keys + (key + 1) * 0x1c + 0xc, blend);

    keys = *(uint8_t**)(*(uint8_t**)(self + 0x3c) + nodeOff + 0x10);
    const float* k0 = (const float*)(keys + key * 0x1c);
    const float* k1 = (const float*)(keys + (key + 1) * 0x1c);
    const float t = *(const float*)&blend;
    pos[0] = narrow_f32((ext_f32(k1[0]) - ext_f32(k0[0])) * ext_f32(t) + ext_f32(k0[0]));
    pos[1] = narrow_f32((ext_f32(k1[1]) - ext_f32(k0[1])) * ext_f32(t) + ext_f32(k0[1]));
    const Ext z = (ext_f32(k1[2]) - ext_f32(k0[2])) * ext_f32(t) + ext_f32(k0[2]);
    entry[0x26b0] = 1;
    entry[0x26b1] = 1;
    entry[0x26b4] = 0;
    pos[2] = narrow_f32(z);

    float rotation[16];
    gp4::stdcall_<0x0055d0b3, int>(rotation, q);
    float local[16];
    gp4::stdcall_<0x0055c3ee, int>(local, *(uint8_t**)(self + 0x3c) + nodeOff + 0x14, rotation);
    local[12] = pos[0];
    local[13] = pos[1];
    local[14] = pos[2];

    float* out = (float*)(entry + 0x26b8);
    gp4::stdcall_<0x0055c3ee, int>(out, local, first);
    gp4::stdcall_<0x0055c3ee, int>(out, out, GP4_GLOBAL(uint8_t*, 0x00aa1ae8) + lapIndex * 0x40);

    out[12] = *(const float*)(GP4_GLOBAL(uint8_t*, 0x00aa0820) + lapIndex * 12) + out[12];
    out[13] = *(const float*)(*(uint8_t**)(self + 0x44) + recOff + 0x78) + out[13];
    out[14] = *(const float*)(GP4_GLOBAL(uint8_t*, 0x00aa0820) + lapIndex * 12 + 8) + out[14];
    if (type == 0xb) {
        gp4::thiscall_<0x004eefd0, int>(self, id, lap, idx);
    }
}
GP4_IMPL(0x004ec990, FUN_004ec990,
         "thiscall(ptr[0x89d0]:{0xc:i32{=0,1}, 0x1c:i32{=0,1}, 0x3c:ptr[0x180]:{4*4/96:i32{=0,5,11,11}, 0x10*4/96:nptr[0x80]:{0*32/4:f32{=0.0,1.0,-1.0,0.5,0.25}}, 0x14*4/96:f32{=1.0,0.0,0.5}, 0x24*4/96:f32{=1.0,0.0,-1.0}, 0x28*4/96:f32{=1.0,0.5}, 0x38*4/96:f32{=1.0,0.0,0.5}, 0x50*4/96:f32{=1.0,2.0}}, 0x44:ptr[0x200]:{0x8*3/160:f32{=0.0,1.0,0.5,0.25}, 0x14*3/160:i32{=0,1,2}, 0x68*3/160:f32{=1.0,-2.0,0.5}, 0x6c*3/160:f32{=1.0,3.0}, 0x70*3/160:f32{=-1.0,0.5,2.0}, 0x78*3/160:f32{=0.0,1.5,-0.5}, 0x80*3/160:f32{=0.0,1.0,0.5}, 0x84*3/160:f32{=0.0,1.0,0.5}, 0x88*3/160:f32{=0.0,1.0,-0.5}, 0x8c*3/160:f32{=1.0,0.5}}, 0x26b1*350/72:u8{=0,0,0,1}, 0x8968:ptr[0x30]:{0x2c:i32[4..8]}, 0x8970:ptr[0x30]:{0x2c:i32[0..4]}, 0x89c8:ptr[0x30]:{0x2c:ptr[0x200]:{0*128:f32{=0.0,1.0,-1.0,0.5,3.0}}}}, i32[999..1002], i32[0..2], i32[0..3], i32) -> void; gfields={0x00a539bc:ptr[0x40]:{0x18:ptr[0x20]:{0*4/4:i32{=0,0,1}}, 0x34:i32[1..3], 0x38:i32[1..3]}, 0x00aa1ae8:ptr[0x100]:{0*64/4:f32{=0.0,1.0,0.5,-1.0}}, 0x00aa0820:ptr[0x40]:{0*16/4:f32{=0.0,1.0,0.25,-3.0}}, 0x00a96a88:i32[0..100], 0x00a96aa4:u8{0,0,0,0}, 0x00a9eb6c:f32{=0.0,0.25}, 0x00a9eb74:f32{=0.0,0.25}, 0x00a94f79*4/60:u8{=0,1,2,3}, 0x00a97c30:u8{=0,1,1}, 0x00a97c34:i32{=0,1}, 0x00a9817c:u8{=0,1}, 0x00a98180:i32{=0,1}, 0x00a97c38*168/4:f32{=0.0,0.0,0.0,0.01,1.0,-2.5}, 0x00a97edc*112/4:f32{=0.0,0.5,1.0,-1.0}, 0x00a98184*168/4:f32{=0.0,0.0,0.0,0.01,1.0,-2.5}, 0x00a98428*112/4:f32{=0.0,0.5,1.0,-1.0}}")
