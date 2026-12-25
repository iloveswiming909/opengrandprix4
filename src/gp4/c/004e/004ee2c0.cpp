#include <gp4/gp4.h>
#include <gp4/x87.h>

#define DAT_005f0424 GP4_GLOBAL(float, 0x005f0424)
#define DAT_005f0628 GP4_GLOBAL(float, 0x005f0628)
#define DAT_00a539bc GP4_GLOBAL(uint8_t*, 0x00a539bc)
#define DAT_00aa1b30 GP4_GLOBAL(int, 0x00aa1b30)
#define DAT_00a96bc4 GP4_ARRAY(uint8_t, 0x00a96bc4)   // per-slot flags
#define DAT_00a97bd0 GP4_ARRAY(int8_t, 0x00a97bd0)    // per-slot id
#define DAT_00a97bdc GP4_ARRAY(uint8_t, 0x00a97bdc)   // per-slot in use
#define DAT_00a97bf0 GP4_ARRAY(uint8_t, 0x00a97bf0)   // per-id done

struct Matrix_ee2c0 { float m[16]; };

// D3DXVec3TransformCoord
static void Transform(void* out, const void* v, const void* m)
{
    gp4::stdcall_<0x0055bdef, void>(out, v, m);
}

static void Smooth(float* p)
{
    using namespace gp4::x87;
    for (int n = 5; n != 0; --n) {
        float* dst = p + 14;
        float c = narrow_f32(ext_f32(p[31]) - ext_f32(p[1]));
        float a = narrow_f32((ext_f32(p[29]) - ext_f32(p[-1])) * ext_f32(DAT_005f0424));
        Ext b = (ext_f32(p[30]) - ext_f32(p[0])) * ext_f32(DAT_005f0424);
        Ext ck = ext_f32(c) * ext_f32(DAT_005f0424);
        float x = narrow_f32(ext_f32(a) + ext_f32(p[-1]));
        float y = narrow_f32(b + ext_f32(p[0]));
        float z = narrow_f32(ck + ext_f32(p[1]));
        *(uint32_t*)&dst[0] = *(uint32_t*)&x;
        *(uint32_t*)&dst[1] = *(uint32_t*)&y;
        *(uint32_t*)&dst[2] = *(uint32_t*)&z;
        dst[1] = narrow_f32(ext_f32(dst[1]) - ext_f32(DAT_005f0628));
        p += 3;
    }
}

// FUNCTION: GP4 0x004ee2c0
void __fastcall FUN_004ee2c0(uint8_t* self, void* /*edx*/, int index, int id, int view, int mask)
{
    int i = 0;
    bool found = false;

    if (index % DAT_00aa1b30 == 0x10) {
        while (DAT_00a97bdc[i] != 0) {
            if (DAT_00a97bd0[i] == id) {
                if (DAT_00a97bf0[id] == 0) {
                    uint8_t** node = (uint8_t**)(*(uint8_t**)(self + 0x44) + index * 0xa0 + 0x90);
                    int key = *(int*)(self + 0x89f4) * 0x1c;
                    Matrix_ee2c0 trans;
                    Matrix_ee2c0 world;
                    Matrix_ee2c0 rot;
                    trans.m[1] = 0; trans.m[2] = 0; trans.m[3] = 0; trans.m[4] = 0;
                    trans.m[6] = 0; trans.m[7] = 0; trans.m[8] = 0; trans.m[9] = 0; trans.m[11] = 0;
                    trans.m[0] = 1.0f; trans.m[5] = 1.0f; trans.m[10] = 1.0f; trans.m[15] = 1.0f;
                    trans.m[12] = *(float*)(*node + key + 0x10);
                    trans.m[13] = *(float*)(*node + key + 0x14);
                    trans.m[14] = *(float*)(*node + key + 0x18);
                    // D3DXMatrixRotationQuaternion
                    gp4::stdcall_<0x0055d0b3, void>(&rot, (const void*)(*node + key));
                    // D3DXMatrixMultiply
                    gp4::stdcall_<0x0055c3ee, void>(&world, &rot, &trans);
                    gp4::stdcall_<0x0055c3ee, void>(&world, &world,
                        (const void*)(*(uint8_t**)(DAT_00a539bc + 0x210) + index * 0x40));
                    DAT_00a97bf0[id] = 1;

                    int out = 0x00a96d48 + i * 0x168;
                    for (int src = 0x00a96bd0; src < 0x00a96c48; src += 0xc) {
                        Transform((void*)out, (const void*)src, &world);
                        out += 0xc;
                    }

                    float* pts = (float*)(0x00a96cd4 + i * 0x168);
                    Smooth(pts);
                    Smooth(pts);
                }
                DAT_00a96bc4[i] &= (uint8_t)mask;
                return;
            }
            if (++i >= 11)
                return;
        }
    } else {
        do {
            if (DAT_00a97bdc[i] != 1)
                break;
            if (DAT_00a97bd0[i] == id) {
                found = true;
                break;
            }
        } while (++i < 11);
        DAT_00a96bc4[i] = (uint8_t)mask;
        if (found)
            return;
        DAT_00a97bd0[i] = (int8_t)id;
        DAT_00a97bdc[i] = 1;

        const uint8_t* m = self + 0x26b8 + view * 0x48;
        int o = i * 0x168;
#define VERT(n) (*(uint8_t**)(*(uint8_t**)(self + 0x89c8) + 0x18) + \
        (*(int*)(*(uint8_t**)(self + 0x8968) + 0x18) - *(int*)(*(uint8_t**)(self + 0x8970) + 0x18) + (n)) * 32)
        Transform((void*)(0x00a96c58 + o), VERT(0), m);
        Transform((void*)(0x00a96c64 + o), VERT(2), m);
        Transform((void*)(0x00a96c70 + o), VERT(3), m);
        Transform((void*)(0x00a96c7c + o), VERT(4), m);
        Transform((void*)(0x00a96c88 + o), VERT(1), m);
#undef VERT
        Transform((void*)(0x00a96c94 + o), (const void*)0x00a96b40, m);
        Transform((void*)(0x00a96ca0 + o), (const void*)0x00a96b58, m);
        Transform((void*)(0x00a96cac + o), (const void*)0x00a96b64, m);
        Transform((void*)(0x00a96cb8 + o), (const void*)0x00a96b70, m);
        Transform((void*)(0x00a96cc4 + o), (const void*)0x00a96b4c, m);
        Transform((void*)(0x00a96cd0 + o), (const void*)0x00a96b7c, m);
        Transform((void*)(0x00a96cdc + o), (const void*)0x00a96b94, m);
        Transform((void*)(0x00a96ce8 + o), (const void*)0x00a96ba0, m);
        Transform((void*)(0x00a96cf4 + o), (const void*)0x00a96bac, m);
        Transform((void*)(0x00a96d00 + o), (const void*)0x00a96b88, m);
    }
}
GP4_IMPL(0x004ee2c0, FUN_004ee2c0, "thiscall(ptr[0x89fc]:{0x44:ptr[0x2000]:{0xa90:ptr[0x80]:f32,0x1e90:ptr[0x80]:f32},0x26b8*72/4:f32,0x8968:ptr[0x20]:{0x18:u32[0..3]},0x8970:ptr[0x20]:{0x18:u32{=0}},0x89c8:ptr[0x20]:{0x18:ptr[0x100]:f32},0x89f4:u32[0..3]}, i32{=0x10,0x30,1,2}, i32[0..3], i32[0..3], i32) -> void; gfields={0x00aa1b30:u32{=0x20},0x00a539bc:ptr[0x214]:{0x210:ptr[0xc40]:f32},0x00a96b40*33/4:f32,0x00a96bc4*12/1:u8,0x00a96bd0*30/4:f32,0x00a96c58*990/4:f32,0x00a97bd0*12/1:u8{=0,1,2,3},0x00a97bdc*12/1:u8{=1,1,1,0},0x00a97bf0*4/1:u8{=0,1}}")
