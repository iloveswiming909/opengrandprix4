#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Matrix_0048fb30 { float m[16]; };
#pragma pack(pop)

// FUNCTION: GP4 0x0048fb30
void __fastcall FUN_0048fb30(uint8_t* self, void* /*edx*/, int32_t index)
{
    using namespace gp4::x87;
    IDirect3DVertexBuffer8* buffer = *reinterpret_cast<IDirect3DVertexBuffer8**>(self + 0x15c0);
    float angle = 0.0f;
    uint8_t* vertices = 0;
    float centreX = 0.0f;
    float centreY = 0.0f;
    if (buffer->Lock(0, 0, &vertices, 0x2000) < 0)
        return;

    float direction[3];
    direction[0] = 0.0f;
    direction[1] = 1.0f;
    direction[2] = 0.0f;
    const int32_t table = *reinterpret_cast<int32_t*>(self + (index + 0xb) * 0xa8);
    Matrix_0048fb30 matrix =
        *reinterpret_cast<Matrix_0048fb30*>((*reinterpret_cast<uint8_t***>(self + 0x15f8))[table] + 0x334);
    matrix.m[14] = 0.0f;
    matrix.m[13] = 0.0f;
    matrix.m[12] = 0.0f;
    gp4::stdcall_<0x0055c8fa, int>(&matrix, 0, &matrix);
    gp4::stdcall_<0x0055bdef, int>(&direction[0], &direction[0], &matrix);
    gp4::stdcall_<0x0055bad9, int>(&direction[0], &direction[0]);

    uint8_t* shape = self + 0x2224;
    for (uint32_t i = 0; i < *reinterpret_cast<uint32_t*>(self + 0x8b24); i++, shape += 0x540) {
        const int32_t type = *reinterpret_cast<int32_t*>(shape + 0x53c);
        uint8_t* record = (*reinterpret_cast<uint8_t***>(self + 0x15f8))[table] + type * 0x2a0;
        if (record[0x174] != 0) {
            if (type == 0x12 || type == 0x14) {
                const float* points = reinterpret_cast<const float*>(shape + 0x1e8);
                angle = *reinterpret_cast<float*>(record + 0x3f8);
                centreX = narrow_f32((ext_f32(points[0]) + ext_f32(points[3])) *
                                     ext_f32(GP4_GLOBAL(float, 0x005f0424)));
                centreY = narrow_f32((ext_f32(points[1]) + ext_f32(points[7])) *
                                     ext_f32(GP4_GLOBAL(float, 0x005f0424)));
            }
            gp4::stdcall_<0x0048fa10, void>(shape, angle, centreX, centreY, vertices,
                                            reinterpret_cast<int32_t*>(self + 0x15c4));
        }
    }
    buffer = *reinterpret_cast<IDirect3DVertexBuffer8**>(self + 0x15c0);
    buffer->Unlock();
}
GP4_IMPL(0x0048fb30, FUN_0048fb30, "thiscall(ptr[0x8b28]:{0x738*4/168:u32{=0,1}, 0x15c0:ptr[16]:com=IDirect3DVertexBuffer8, 0x15c4:u32{=0}, 0x15f8:ptr[8]:{0*2/4:ptr[0x3880]:{0x174:u8{=0,1}, 0x334*16/4:f32{=0.0,0.5,1.0,-1.0,2.0}, 0x30b4:u8{=0,1}, 0x35f4:u8{=0,1}, 0xeb4:u8{=0,1}, 0x3328:f32{=0.0,1.0,-2.5}, 0x3868:f32{=0.0,1.0,-2.5}}}, 0x2224:i32[0..1], 0x240c*9/4:f32{=0.0,0.5,1.0,-2.5,3.0}, 0x2760:u32{=0,5,0x12,0x14}, 0x2764:i32[0..1], 0x294c*9/4:f32{=0.0,0.5,1.0,-2.5,3.0}, 0x2ca0:u32{=0,5,0x12,0x14}, 0x8b24:u32{=0,1,2}}, i32[0..3]) -> void")
