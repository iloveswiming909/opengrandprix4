#include <gp4/gp4.h>
#include <gp4/x87.h>

struct Params_004ec4e0 { uint32_t d[20]; };

// FUNCTION: GP4 0x004ec4e0
void __fastcall FUN_004ec4e0(uint8_t* self, void* /*edx*/, Params_004ec4e0 p, int car, int team, int flag, int extra)
{
    using namespace gp4::x87;
    float quats[8];
    {
        const uint32_t* src = (const uint32_t*)p.d[19];
        uint32_t* dst = (uint32_t*)quats;
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
        dst[4] = src[4];
        dst[5] = src[5];
        dst[6] = src[6];
        dst[7] = src[7];
    }
    uint8_t* bTable = *(uint8_t**)(self + 0x34);
    int nodeA = ((const int*)p.d[7])[0];
    int nodeB = ((const int*)p.d[7])[1];
    const int carOff = car * 0xa0;
    const float t = *(const float*)(*(uint8_t**)(self + 0x44) + carOff + 8);
    if (nodeA >= 1000)
        nodeA = nodeA + *(int*)(self + 0xc) - 1000;
    if (nodeB >= 1000) {
        nodeB = nodeB + *(int*)(self + 0xc) - 1000;
        bTable = *(uint8_t**)(self + 0x38);
    }
    const int aOff = nodeA * 8;
    int indexA;
    int indexB;
    {
        const uint8_t* pairs = *(uint8_t**)(self + 0x18);
        if ((char)flag) {
            indexA = *(const int*)(pairs + aOff);
            indexB = *(const int*)(pairs + nodeB * 8);
        } else {
            indexA = *(const int*)(pairs + aOff + 4);
            indexB = *(const int*)(pairs + nodeB * 8 + 4);
        }
    }
    if (indexA != -1 && indexB != -1) {
        const int offA = indexA * 0x60;
        int lap = team;
        const int type = *(const int*)(*(uint8_t**)(self + 0x3c) + offA + 4);
        const uint8_t* info = GP4_GLOBAL(uint8_t*, 0x00a539bc);
        const int member = car - (*(int* const*)(info + 0x18))[team];
        const int count = *(const int*)(info + 0x34);
        if (team >= count) {
            lap = team - count;
            const int count2 = *(const int*)(info + 0x38);
            if (lap >= count2) {
                lap -= count2;
                const int marshals = GP4_GLOBAL(int32_t, 0x00aa1b28);
                if (lap >= marshals)
                    lap -= marshals;
            }
        }
        const int group = type + *(int*)(self + 0x1c) * 13;
        int index = GP4_ARRAY(int8_t, 0x00664278)[group * 20 + member]
            + GP4_ARRAY(uint8_t, 0x00664258)[group] * lap
            + GP4_ARRAY(int32_t, 0x00664224)[type];
        if (!(char)flag && (type == 10 || type == 12))
            index++;
        uint8_t* slot = self + index * 0x48;
        slot[0x26b3] = (uint8_t)extra;
        if (slot[0x26b1])
            return;

        uint32_t posA[3];
        const uint8_t* lastA;
        {
            const uint8_t* nodes = *(uint8_t**)(self + 0x3c);
            const int n = *(const int*)(nodes + offA + 8) - 1;
            lastA = *(uint8_t* const*)(nodes + offA + 0x10) + n * 28;
        }
        posA[0] = ((const uint32_t*)lastA)[0];
        posA[1] = ((const uint32_t*)lastA)[1];
        posA[2] = ((const uint32_t*)lastA)[2];
        const uint8_t* firstB = *(uint8_t* const*)(*(uint8_t**)(self + 0x3c) + indexB * 0x60 + 0x10);
        const float bx = *(const float*)firstB;
        float posB[3];
        *(uint32_t*)&posB[1] = *(const uint32_t*)(firstB + 4);
        *(uint32_t*)&posB[2] = *(const uint32_t*)(firstB + 8);
        const int wrap = *(const int*)(self + 0xc);
        if (nodeB > wrap)
            nodeB -= wrap;
        const float* offset = *(float* const*)(bTable + nodeB * 40 + 0x24);
        const float* fa = (const float*)posA;
        posB[0] = narrow_f32(ext_f32(bx) + ext_f32(offset[0]));
        posB[2] = narrow_f32(ext_f32(posB[2]) + ext_f32(offset[2]));

        float quatA[4];
        gp4::stdcall_<0x0055df83, void>(quatA, lastA + 0xc, firstB + 0xc, t);
        float quatB[4];
        gp4::stdcall_<0x0055df83, void>(quatB, &quats[0], &quats[4], t);

        float pos[3];
        pos[0] = narrow_f32((ext_f32(posB[0]) - ext_f32(fa[0])) * ext_f32(t) + ext_f32(fa[0]));
        pos[1] = narrow_f32((ext_f32(posB[1]) - ext_f32(fa[1])) * ext_f32(t) + ext_f32(fa[1]));
        pos[2] = narrow_f32((ext_f32(posB[2]) - ext_f32(fa[2])) * ext_f32(t) + ext_f32(fa[2]));

        float offsetMatrix[16];
        gp4::stdcall_<0x0055d0b3, void>(offsetMatrix, quatB);
        *(uint32_t*)&offsetMatrix[12] = p.d[8];
        *(uint32_t*)&offsetMatrix[14] = p.d[9];
        float rotation[16];
        gp4::stdcall_<0x0055d0b3, void>(rotation, quatA);
        float world[16];
        gp4::stdcall_<0x0055c3ee, void>(world, *(uint8_t**)(self + 0x3c) + offA + 0x14, rotation);
        *(uint32_t*)&world[12] = *(uint32_t*)&pos[0];
        *(uint32_t*)&world[13] = *(uint32_t*)&pos[1];
        *(uint32_t*)&world[14] = *(uint32_t*)&pos[2];

        slot[0x26b0] = 1;
        slot[0x26b1] = 1;
        slot[0x26b4] = 0;
        float* mat = (float*)(slot + 0x26b8);
        gp4::stdcall_<0x0055c3ee, void>(mat, world, offsetMatrix);
        gp4::stdcall_<0x0055c3ee, void>(mat, mat, GP4_GLOBAL(uint8_t*, 0x00aa1ae8) + (team << 6));
        mat[12] = narrow_f32(ext_f32(*(const float*)(GP4_GLOBAL(uint8_t*, 0x00aa0820) + team * 12)) + ext_f32(mat[12]));
        mat[13] = narrow_f32(ext_f32(*(const float*)(GP4_GLOBAL(uint8_t*, 0x00aa0820) + team * 12 + 4)) + ext_f32(mat[13]));
        mat[14] = narrow_f32(ext_f32(*(const float*)(GP4_GLOBAL(uint8_t*, 0x00aa0820) + team * 12 + 8)) + ext_f32(mat[14]));
        if (type == 11) {
            mat[13] = narrow_f32(ext_f32(*(const float*)(*(uint8_t**)(self + 0x44) + carOff + 0x78)) + ext_f32(mat[13]));
            gp4::thiscall_<0x004eefd0, void>(self, car, lap, index);
        } else if (type == 6) {
            gp4::thiscall_<0x004ee2c0, void>(self, car, team, index, extra);
        }
    }

    if (GP4_GLOBAL(uint8_t, 0x00aa1b54) && team < GP4_GLOBAL(int32_t, 0x00aa1b20)) {
        if (car % GP4_GLOBAL(int32_t, 0x00aa1b30) == 16)
            gp4::thiscall_<0x004ee2c0, void>(self, car, team, 0, extra);
    }
    if ((char)flag) {
        const uint8_t* pairs = *(uint8_t**)(self + 0x18);
        if (*(const int*)(pairs + aOff) != -1 && *(const int*)(pairs + nodeB * 8 + 4) != -1)
            gp4::thiscall_<0x004ec4e0, void>(self, p, car, team, 0, extra);
    }
}
GP4_IMPL(0x004ec4e0, FUN_004ec4e0, "thiscall(ptr[0x89fc]:{0xc:u32{=2},0x14:u32[0..6],0x18:ptr[0x40]:{0*16/4:u32{=0,1,2,3,0,1,2,3,0xffffffff}},0x1c:u32{=0,1},0x34:ptr[0x200]:{0x24*8/40:ptr[0x10]:f32},0x38:ptr[0x200]:{0x24*8/40:ptr[0x10]:f32},0x3c:ptr[0x180]:{4*4/96:u32{=0,6,10,11,12},8*4/96:u32{=1,2},0x10*4/96:ptr[0x40]:f32,0x14*16/4:f32,0x74*16/4:f32,0xd4*16/4:f32,0x134*16/4:f32},0x44:ptr[0x2000]:{8*49/160:f32{=0.0,0.25,0.5,1.0},0x78*49/160:f32,0xa90:ptr[0x80]:f32,0x1e90:ptr[0x80]:f32},0x26b8*180/4:f32{=0.0,1.0,-1.0,0.5,2.0},0x26b1*10/72:u8{=0,0,0,0,1},0x8968:ptr[0x30]:{0x18:u32[0..3],0x2c:i32[4..8]},0x8970:ptr[0x30]:{0x18:u32{=0},0x2c:i32[0..4]},0x89c8:ptr[0x30]:{0x18:ptr[0x100]:f32,0x2c:ptr[0x200]:{0*128:f32{=0.0,1.0,-1.0,0.5,3.0}}},0x89f4:u32[0..3]}, u32, u32, u32, u32, u32, u32, u32, ptr[0x10]:{0:u32{=0,1,2,3,1000,1001},4:u32{=0,1,2,3,1000,1001}}, f32, f32, u32, u32, u32, u32, u32, u32, u32, u32, u32, ptr[0x20]:f32, i32{=0x10,0x30,1,2}, i32[0..3], i32{=0,1}, i32) -> void; gfields={0x00a539bc:ptr[0x214]:{0x18:ptr[0x20]:{0*4/4:i32{=0,1}},0x34:u32{=0,2,3},0x38:u32{=1,2},0x210:ptr[0xc40]:f32},0x00aa1b28:u32{=1,2},0x00aa1b20:u32{=0,2,4},0x00aa1b30:u32{=0x20},0x00aa1b54:u8{=0,1},0x00aa0820:ptr[0x40]:f32,0x00aa1ae8:ptr[0x100]:f32,0x00664278*600/1:u8[0..3],0x00664258*26/1:u8[0..1],0x00664224*13/4:u32[0..2],0x00a96b40*33/4:f32,0x00a96bc4*12/1:u8,0x00a96bd0*30/4:f32,0x00a96c58*990/4:f32,0x00a97bd0*12/1:u8{=0,1,2,3},0x00a97bdc*12/1:u8{=1,1,1,0},0x00a97bf0*4/1:u8{=0,1},0x00a96a88:i32[0..100],0x00a96aa4:u8{0,0,0,0},0x00a9eb6c:f32{=0.0,0.25},0x00a9eb74:f32{=0.0,0.25},0x00a94f79*4/60:u8{=0,1,2,3},0x00a97c30:u8{=0,1,1},0x00a97c34:i32{=0,1},0x00a9817c:u8{=0,1},0x00a98180:i32{=0,1},0x00a97c38*168/4:f32{=0.0,0.0,0.0,0.01,1.0,-2.5},0x00a97edc*112/4:f32{=0.0,0.5,1.0,-1.0},0x00a98184*168/4:f32{=0.0,0.0,0.0,0.01,1.0,-2.5},0x00a98428*112/4:f32{=0.0,0.5,1.0,-1.0}}")
