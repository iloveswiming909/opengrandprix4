#include <gp4/gp4.h>
#include <gp4/x87.h>

// FUNCTION: GP4 0x004ecca0
void __fastcall FUN_004ecca0(uint8_t* self, void* /*edx*/, int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                             const int* pair, uint32_t a9, uint32_t a10, int a11, int a12, uint32_t a13, uint32_t a14,
                             int a15, int a16, int a17, int a18, int a19, int a20, int a21, int a22, uint8_t a23) {
    using namespace gp4::x87;
    const int recOff = a21 * 0xa0;
    const uint8_t* rec0 = *(uint8_t**)(self + 0x44) + recOff;
    const int k = *(const int*)(rec0 + 0x1c);
    const uint32_t blend = *(const uint32_t*)(rec0 + 8);
    int i0 = pair[0];
    int i1 = pair[1];
    if (i0 >= 1000) i0 = i0 + *(int*)(self + 0xc) - 1000;
    if (i1 >= 1000) i1 = i1 + *(int*)(self + 0xc) - 1000;
    if (i0 == -1 || i1 == -1) return;
    uint8_t* nodes = *(uint8_t**)(self + 0x3c);
    const int off0 = i0 * 0x60;
    if (*(uint32_t*)(nodes + off0 + 0x10) == 0) return;
    const int off1 = i1 * 0x60;
    if (*(uint32_t*)(nodes + off1 + 0x10) == 0) return;
    const int type = *(int*)(nodes + off0 + 4);
    uint8_t* info = GP4_GLOBAL(uint8_t*, 0x00a539bc);
    const int m = a21 - (*(int**)(info + 0x18))[a22];
    int lap = a22;
    const int count = *(int*)(info + 0x34);
    if (a22 >= count) {
        lap = a22 - count;
        const int count2 = *(int*)(info + 0x38);
        if (lap >= count2) lap -= count2;
    }
    const int group = type + *(int*)(self + 0x1c) * 13;
    const int idx = GP4_ARRAY(int8_t, 0x00664278)[group * 20 + m] + GP4_ARRAY(uint8_t, 0x00664258)[group] * lap +
                    GP4_ARRAY(int32_t, 0x00664224)[type];
    uint8_t* entry = self + idx * 0x48;
    const uint8_t done = entry[0x26b1];
    entry[0x26b3] = a23;
    if (done != 0) return;

    const uint8_t* rec = *(uint8_t**)(self + 0x44) + recOff;
    float m1[16] = {1.0f, 0, 0, 0, 0, 1.0f, 0, 0, 0, 0, 1.0f, 0, 0, 0, 0, 1.0f};
    m1[0] = -*(const float*)(rec + 0x64);
    m1[10] = -*(const float*)(rec + 0x64);
    *(uint32_t*)&m1[2] = *(const uint32_t*)(rec + 0x60);
    m1[8] = -*(const float*)(rec + 0x60);
    *(uint32_t*)&m1[12] = *(const uint32_t*)(rec + 0x58);
    *(uint32_t*)&m1[14] = *(const uint32_t*)(rec + 0x5c);
    float quat[4];
    float qa[4];
    gp4::stdcall_<0x0055d941, void>(quat, m1);

    const float* p = (const float*)(*(uint8_t**)(*(uint8_t**)(self + 0x3c) + off0 + 0x10) + k * 0x1c);
    const float* pm = p - 7;
    const float* q = (const float*)(*(uint8_t**)(*(uint8_t**)(self + 0x34) + i0 * 0x28 + 0x24) + k * 0xc);
    const Ext half = ext_f32(GP4_GLOBAL(float, 0x005f0424));
    const Ext x = (ext_f32(p[0]) - ext_f32(pm[0])) * half + ext_f32(pm[0]);
    const Ext y = (ext_f32(p[1]) - ext_f32(pm[1])) * half + ext_f32(pm[1]);
    const Ext z = (ext_f32(p[2]) - ext_f32(pm[2])) * half + ext_f32(pm[2]);
    const Ext qx = (ext_f32(q[0]) - ext_f32(q[-3])) * half + ext_f32(q[-3]);
    const float qz = narrow_f32((ext_f32(q[2]) - ext_f32(q[-1])) * half + ext_f32(q[-1]));
    const float vx = narrow_f32(qx + x);
    const float vy = narrow_f32(y);
    const float vz = narrow_f32(ext_f32(qz) + z);
    float t[3];
    t[0] = narrow_f32(ext_f32(m1[4]) * y + ext_f32(vz) * ext_f32(m1[8]) + ext_f32(vx) * ext_f32(m1[0]) +
                      ext_f32(m1[12]));
    t[1] = narrow_f32(ext_f32(m1[9]) * ext_f32(vz) + ext_f32(m1[1]) * ext_f32(vx) + ext_f32(m1[5]) * y +
                      ext_f32(m1[13]));
    t[2] = narrow_f32(ext_f32(m1[6]) * ext_f32(vy) + ext_f32(vz) * ext_f32(m1[10]) + ext_f32(vx) * ext_f32(m1[2]) +
                      ext_f32(m1[14]));
    gp4::stdcall_<0x0055df83, void>(qa, p - 4, p + 3, 0.5f);
    gp4::stdcall_<0x0055dc11, void>(qa, qa, quat);

    float m3[16] = {1.0f, 0, 0, 0, 0, 1.0f, 0, 0, 0, 0, 1.0f, 0, 0, 0, 0, 1.0f};
    const float neg14 = -*(const float*)&a14;
    m3[0] = neg14;
    m3[10] = neg14;
    *(uint32_t*)&m3[2] = a13;
    *(uint32_t*)&m3[12] = a9;
    m3[8] = -*(const float*)&a13;
    *(uint32_t*)&m3[14] = a10;
    gp4::stdcall_<0x0055d941, void>(quat, m3);

    const float* p1 = *(const float**)(*(uint8_t**)(self + 0x3c) + off1 + 0x10);
    const uint32_t p1zBits = *(const uint32_t*)(p1 + 2);
    const float* q1 = *(const float**)(*(uint8_t**)(self + 0x34) + i1 * 0x28 + 0x24);
    const float v1x = narrow_f32(ext_f32(p1[0]) + ext_f32(q1[0]));
    const Ext y1 = ext_f32(p1[1]) + ext_f32(q1[1]);
    const Ext z1 = ext_f32(*(const float*)&p1zBits) + ext_f32(q1[2]);
    uint32_t qb[4];
    qb[0] = ((const uint32_t*)p1)[3];
    qb[1] = ((const uint32_t*)p1)[4];
    qb[2] = ((const uint32_t*)p1)[5];
    qb[3] = ((const uint32_t*)p1)[6];
    float r[3];
    r[0] = narrow_f32(ext_f32(m3[4]) * y1 + ext_f32(m3[8]) * z1 + ext_f32(m3[0]) * ext_f32(v1x) + ext_f32(m3[12]));
    r[1] = narrow_f32(ext_f32(m3[9]) * z1 + ext_f32(m3[5]) * y1 + ext_f32(m3[1]) * ext_f32(v1x) + ext_f32(m3[13]));
    r[2] = narrow_f32(ext_f32(m3[6]) * y1 + ext_f32(m3[10]) * z1 + ext_f32(m3[2]) * ext_f32(v1x) + ext_f32(m3[14]));
    gp4::stdcall_<0x0055dc11, void>(qb, qb, quat);
    gp4::stdcall_<0x0055df83, void>(quat, qa, qb, blend);

    const float s = *(const float*)&blend;
    float u[3];
    u[0] = narrow_f32((ext_f32(r[0]) - ext_f32(t[0])) * ext_f32(s) + ext_f32(t[0]));
    u[1] = narrow_f32((ext_f32(r[1]) - ext_f32(t[1])) * ext_f32(s) + ext_f32(t[1]));
    u[2] = narrow_f32((ext_f32(r[2]) - ext_f32(t[2])) * ext_f32(s) + ext_f32(t[2]));
    float rot[16];
    float world[16];
    gp4::stdcall_<0x0055d0b3, void>(rot, quat);
    gp4::stdcall_<0x0055c3ee, void>(world, *(uint8_t**)(self + 0x3c) + off0 + 0x14, rot);
    *(uint32_t*)&world[13] = *(const uint32_t*)&u[1];
    *(uint32_t*)&world[12] = *(const uint32_t*)&u[0];
    *(uint32_t*)&world[14] = *(const uint32_t*)&u[2];
    entry[0x26b0] = 1;
    entry[0x26b1] = 1;
    entry[0x26b4] = 0;
    gp4::stdcall_<0x0055c3ee, void>(entry + 0x26b8, world, GP4_GLOBAL(uint8_t*, 0x00aa1ae8) + a22 * 0x40);
    float* pos = (float*)(entry + 0x26e8);
    pos[0] = narrow_f32(ext_f32(*(float*)(GP4_GLOBAL(uint8_t*, 0x00aa0820) + a22 * 12)) + ext_f32(pos[0]));
    pos[1] = narrow_f32(ext_f32(*(float*)(*(uint8_t**)(self + 0x44) + recOff + 0x78)) + ext_f32(pos[1]));
    pos[2] = narrow_f32(ext_f32(*(float*)(GP4_GLOBAL(uint8_t*, 0x00aa0820) + a22 * 12 + 8)) + ext_f32(pos[2]));
}
GP4_IMPL(0x004ecca0, FUN_004ecca0,
         "thiscall(ptr[0x3000]:{0xc:u32{=0,1}, 0x1c:u32{=0}, 0x34:ptr[0x80]:{0x24*3/0x28:ptr[0x40]:f32}, 0x3c:ptr[0x140]:{4*3/0x60:u32[0..1], 0x10*3/0x60:nptr[0x80]:f32, 0x14*16/4:f32, 0x74*16/4:f32, 0xd4*16/4:f32}, 0x44:ptr[0x200]:{8*3/0xa0:f32{=0.0,0.25,0.5,1.0}, 0x1c*3/0xa0:u32[1..3], 0x58*4/4:f32, 0xf8*4/4:f32, 0x198*4/4:f32, 0x78*3/0xa0:f32}, 0x26b1*30/0x48:u8{=0,0,0,1}, 0x26e8*30/0x48:f32, 0x26ec*30/0x48:f32, 0x26f0*30/0x48:f32}, i32, i32, i32, i32, i32, i32, i32, ptr[0x10]:{0:u32{=0,1,2,0,1,0xffffffff,1000,1001}, 4:u32{=0,1,2,0,1,0xffffffff,1000,1001}}, u32{=0x3f800000,0x3f000000,0xc0200000,0x40490fdb,0}, u32{=0x3f800000,0x3f000000,0xc0200000,0x41200000,0}, i32, i32, u32{=0x3f800000,0x3f000000,0xbf350481,0x3eaaaaab,0}, u32{=0x3f800000,0x3f000000,0xbf350481,0x3f5db3d7,0}, i32, i32, i32, i32, i32, i32, u32[0..2], u32[0..2], u32[0..255]) -> void; gfields={0x00a539bc:ptr[0x40]:{0x18:ptr[0x10]:{0*3/4:u32[0..1]}, 0x34:u32[0..3], 0x38:u32[0..3]}, 0x00aa0820:ptr[0x40]:f32, 0x00aa1ae8:ptr[0x100]:f32, 0x00664224*2/4:u32[0..3], 0x00664258*32/1:u8[0..3], 0x00664277*44/1:u8[0..3]}")
