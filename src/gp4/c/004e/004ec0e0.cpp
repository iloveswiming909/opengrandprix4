#include <gp4/gp4.h>

#define DAT_00a539bc GP4_GLOBAL(uint8_t*, 0x00a539bc)
#define DAT_00aa0820 GP4_GLOBAL(uint8_t*, 0x00aa0820)
#define DAT_00aa1ae8 GP4_GLOBAL(uint8_t*, 0x00aa1ae8)
#define g_nCrewSys_NumPitCrews GP4_GLOBAL(int32_t, 0x00aa1b20)
#define DAT_00aa1b30 GP4_GLOBAL(int32_t, 0x00aa1b30)
#define g_bCrewSys_TeamPitCrewMode GP4_GLOBAL(uint8_t, 0x00aa1b54)

struct Args_004ec0e0 {
    int32_t a[20];
};

// FUNCTION: GP4 0x004ec0e0
void __fastcall FUN_004ec0e0(uint8_t* self, void* /*edx*/, int32_t a1, int32_t a2, int32_t a3, int32_t a4,
    int32_t a5, int32_t a6, int32_t a7, int32_t* a8, int32_t a9, int32_t a10, int32_t a11, int32_t a12,
    float a13, float a14, int32_t a15, int32_t a16, int32_t a17, int32_t a18, int32_t a19, int32_t a20,
    int32_t a21, int32_t a22, int32_t a23, int32_t a24)
{
    int32_t index = *a8;
    if (index >= 1000)
        index = index + *(int32_t*)(self + 0xc) - 1000;
    int32_t entry = (uint8_t)a23 ? *(int32_t*)(*(uint8_t**)(self + 0x18) + index * 8)
                                 : *(int32_t*)(*(uint8_t**)(self + 0x18) + index * 8 + 4);
    uint8_t* info = DAT_00a539bc;
    int32_t column = a21 - (*(int32_t**)(info + 0x18))[a22];
    if (entry == -1)
        return;
    int32_t recordOffset = entry * 0x60;
    uint8_t* record = *(uint8_t**)(self + 0x3c) + recordOffset;
    if (*(int32_t*)(record + 0x10) == 0 && !(uint8_t)a23)
        return;
    int32_t first = *(int32_t*)(info + 0x34);
    int32_t type = *(int32_t*)(record + 4);
    int32_t local = a22;
    if (a22 >= first) {
        local = a22 - first;
        int32_t second = *(int32_t*)(info + 0x38);
        if (local >= second)
            local -= second;
    }
    int32_t row = *(int32_t*)(self + 0x1c) * 13 + type;
    int32_t slotIndex = GP4_ARRAY(uint8_t, 0x00664258)[row] * local
        + GP4_ARRAY(int8_t, 0x00664278)[row * 20 + column]
        + GP4_ARRAY(int32_t, 0x00664224)[type];
    if (!(uint8_t)a23 && (type == 10 || type == 12))
        slotIndex++;
    uint8_t* slot = self + slotIndex * 0x48;
    slot[0x26b3] = (uint8_t)a24;
    if (slot[0x26b1] != 0)
        return;

    float position[16];
    float negated = -a14;
    *(int32_t*)&position[2] = *(int32_t*)&a13;
    *(int32_t*)&position[12] = a9;
    *(int32_t*)&position[14] = a10;
    position[0] = negated;
    position[10] = negated;
    position[8] = -a13;
    position[13] = 0.0f;
    position[11] = 0.0f;
    position[9] = 0.0f;
    position[7] = 0.0f;
    position[6] = 0.0f;
    position[4] = 0.0f;
    position[3] = 0.0f;
    position[1] = 0.0f;
    position[15] = 1.0f;
    position[5] = 1.0f;

    float quat[4];
    uint8_t** source = (uint8_t**)(*(uint8_t**)(self + 0x3c) + recordOffset + 0x10);
    int32_t* q = (int32_t*)(*source + 0xc);
    *(int32_t*)&quat[0] = q[0];
    *(int32_t*)&quat[1] = q[1];
    *(int32_t*)&quat[2] = q[2];
    *(int32_t*)&quat[3] = q[3];
    float* point = (float*)*source;
    float offset[3];
    *(int32_t*)&offset[2] = ((int32_t*)point)[2];
    int32_t n = *a8;
    *(int32_t*)&offset[1] = ((int32_t*)point)[1];
    float* origin;
    if (n > 1000)
        origin = *(float**)(*(uint8_t**)(self + 0x38) + n * 40 - 0x9c1c);
    else
        origin = *(float**)(*(uint8_t**)(self + 0x34) + index * 40 + 0x24);
    offset[0] = point[0] + origin[0];
    offset[2] = offset[2] + origin[2];

    float rotation[16];
    float world[16];
    gp4::stdcall_<0x0055d0b3, int>(rotation, quat);
    gp4::stdcall_<0x0055c3ee, int>(world, *(uint8_t**)(self + 0x3c) + recordOffset + 0x14, rotation);
    *(int32_t*)&world[12] = *(int32_t*)&offset[0];
    *(int32_t*)&world[13] = *(int32_t*)&offset[1];
    *(int32_t*)&world[14] = *(int32_t*)&offset[2];
    gp4::stdcall_<0x0055c3ee, int>(world, world, position);
    gp4::stdcall_<0x0055c3ee, int>(slot + 0x26b8, world, DAT_00aa1ae8 + a22 * 64);

    float* out = (float*)(slot + 0x26e8);
    out[0] = *(float*)(DAT_00aa0820 + a22 * 12) + out[0];
    out[1] = *(float*)(DAT_00aa0820 + a22 * 12 + 4) + out[1];
    float z = *(float*)(DAT_00aa0820 + a22 * 12 + 8) + out[2];
    slot[0x26b4] = 0;
    slot[0x26b0] = 1;
    slot[0x26b1] = 1;
    out[2] = z;

    if (type == 11) {
        out[1] = *(float*)(*(uint8_t**)(self + 0x44) + a21 * 160 + 0x78) + out[1];
        gp4::thiscall_<0x004eefd0, int>(self, a21, local, slotIndex);
    } else if (type == 6) {
        gp4::thiscall_<0x004ee2c0, int>(self, a21, a22, slotIndex, a24);
    }
    if (g_bCrewSys_TeamPitCrewMode && a22 < g_nCrewSys_NumPitCrews && a21 % DAT_00aa1b30 == 16)
        gp4::thiscall_<0x004ee2c0, int>(self, a21, a22, 0, a24);
    if ((uint8_t)a23 && *(int32_t*)(*(uint8_t**)(self + 0x18) + index * 8 + 4) != -1) {
        Args_004ec0e0 args = { { a1, a2, a3, a4, a5, a6, a7, (int32_t)a8, a9, a10, a11, a12,
            *(int32_t*)&a13, *(int32_t*)&a14, a15, a16, a17, a18, a19, a20 } };
        gp4::thiscall_<0x004eb8a0, int>(self, args, a21, a22, 0, a24);
    }
}
GP4_IMPL(0x004ec0e0, FUN_004ec0e0, "thiscall(ptr[0x9000]:{*bytes, 0x8968:ptr[0x40]:{0x18:u32[0..3], 0x2c:u32[0..3]}, 0x896c:ptr[0x40]:{0x18:u32[0..3], 0x2c:u32[0..3]}, 0x8970:ptr[0x40]:{0x18:u32[0..3], 0x2c:u32[0..3]}, 0x89c8:ptr[0x40]:{0x18:ptr[0x800]+0x200:bytes, 0x2c:ptr[0x800]+0x200:bytes}, 0x89f4:ptr[0x400]:{0*256/4:f32},0x26b1*350/72:u8{=0,0,0,1}, 0x26e8*350/72:f32, 0x26ec*350/72:f32, 0x26f0*350/72:f32, 0xc:u32[0..3], 0x18:ptr[0x80]:{0*32/4:u32{=0xffffffff,0,1,2,0,1,2,0,1,2,0,1,2,0,1,2,0xffffffff,0,1,2,0,1,2,0,1,2,0,1,2,0,1,2,0,1,2,0xffffffff,0,1,2,0,1,2,0,1,2,0,1,2,0,1,2,3}},0x1c:u32[0..1], 0x34:ptr[0x300]:{0x24*16/40:ptr[0x10]:{0*4/4:f32}}, 0x38:ptr[0x100]:{0x24*4/40:ptr[0x10]:{0*4/4:f32}}, 0x3c:ptr[0x180]:{0*96/4:f32, 4*4/96:u32{=6,11,10,12,0,1}, 0x10:ptr[0x20]:{0*8/4:f32}, 0x70:ptr[0x20]:{0*8/4:f32}, 0xd0:ptr[0x20]:{0*8/4:f32}, 0x130:ptr[0x20]:{0*8/4:f32},8*4/96:u32[7..12], 0xc*4/96:ptr[0x100]:{0*64/4:u32[1..20]}}, 0x40:ptr[0x400]:u8[0..4], 0x44:ptr[0xd00]:{0x78*20/160:f32}}, i32, i32, i32, i32, i32, i32, i32, ptr[8]:{0:u32{=0,1,2,3,1000,1001,1002}}, i32, i32, i32, i32, f32, f32, i32, i32, i32, i32, i32, i32, u32{=0,1,2,5,16,17}, u32[0..7], u32{=0,0,0,1}, i32) -> void; gfields={0x00a539c0:ptr[0x50]:{0x44:ptr[0x500]:{0*320/4:u32[0..3]}, 0x48:ptr[0x1000]:{0*1024/4:f32}},0x00a539bc:ptr[0x218]:{0x210:ptr[0x400]:{0*256/4:f32}, 0x18:ptr[0x40]:{0*16/4:u32[0..1]},0x34:u32[1..4], 0x38:u32[1..4]}, 0x00aa1ae8:ptr[0x200]:{0*128/4:f32}, 0x00aa0820:ptr[0x80]:{0*32/4:f32}, 0x00aa1b54:u8{=0,1}, 0x00aa1b20:u32[0..8], 0x00aa1b30:u32{=1,17,20,32}}; seed=3")
