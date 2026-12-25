#include <gp4/gp4.h>
#include <gp4/x87.h>

// Rebuilds the array of 0x28-byte column objects (count at +0x3c4) at +0x3d8, lays them out left to right
// by their width fractions, sizes the gadget at +0x180 to the tallest column, then refreshes each column.
// FUNCTION: GP4 0x005c9c90
void __fastcall FUN_005c9c90(uint8_t* self, void* /*edx*/) {
    int rows = 0;
    gp4::thiscall_<0x005ca040, void>(self, *(int32_t*)(self + 0x3c4));

    int n = *(int32_t*)(self + 0x3c4);
    int32_t* block = (int32_t*)gp4::cdecl_<0x00446a40, int>(n * 0x28 + 4);
    uint8_t* columns = 0;
    if (block != 0) {
        columns = (uint8_t*)(block + 1);
        *block = n;
        gp4::stdcall_<0x005dbb2e, void>(columns, 0x28, n, 0x005c8d40, 0x005ae990);
    }
    *(uint8_t**)(self + 0x3d8) = columns;

    int i;
    for (i = 0; i < *(int32_t*)(self + 0x3c4); i++) {
        float width = gp4::x87::narrow_f32(
            (gp4::x87::ext_f32(*(float*)(self + 0x8c)) - gp4::x87::ext_f32(*(float*)(self + 0x3bc))) -
            (gp4::x87::ext_f32(*(float*)(self + 0x3b0)) + gp4::x87::ext_f32(*(float*)(self + 0x3b0))));
        gp4::thiscall_<0x005c8d60, void>(*(uint8_t**)(self + 0x3d8) + i * 0x28,
            *(int32_t*)(self + 0x168), width, *(int32_t*)(self + 0x3d4), *(int32_t*)(self + 0x7c),
            *(int32_t*)(self + 0x394));
    }

    float x = *(float*)(self + 0x3b0);
    for (i = 0; i < *(int32_t*)(self + 0x3c4); i++) {
        uint32_t flag = (*(uint32_t*)&x & 0xffffff00u) | (*(uint8_t**)(self + 0x3d0))[i];
        int h = gp4::thiscall_<0x005c8dc0, int>(*(uint8_t**)(self + 0x3d8) + i * 0x28,
            (*(int32_t**)(self + 0x3c8))[i], (*(int32_t**)(self + 0x3cc))[i], flag, x,
            *(int32_t*)(self + 0x398));
        x = gp4::x87::narrow_f32(
            ((gp4::x87::ext_f32(*(float*)(self + 0x8c)) - gp4::x87::ext_f32(*(float*)(self + 0x3bc))) -
             (gp4::x87::ext_f32(*(float*)(self + 0x3b0)) + gp4::x87::ext_f32(*(float*)(self + 0x3b0)))) *
                (gp4::x87::ext_f32((*(float**)(self + 0x3cc))[i]) *
                 gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa12c))) +
            gp4::x87::ext_f32(x));
        if (h > rows) rows = h;
    }

    *(int32_t*)(self + 0x160) = rows;
    float height = gp4::x87::narrow_f32(gp4::x87::ext_i32(rows) * gp4::x87::ext_f32(*(float*)(self + 0x168)));
    *(float*)(self + 0x170) = height;
    float inner = gp4::x87::narrow_f32(
        gp4::x87::ext_f32(*(float*)(self + 0x90)) -
        (gp4::x87::ext_f32(*(float*)(self + 0x3b4)) + gp4::x87::ext_f32(*(float*)(self + 0x3b4))));
    gp4::thiscall_<0x005d53e0, void>(self + 0x180, inner, height);

    for (i = 0; i < *(int32_t*)(self + 0x3c4); i++) {
        gp4::thiscall_<0x005c8f50, void>(*(uint8_t**)(self + 0x3d8) + i * 0x28, *(int32_t*)(self + 0x3a0));
    }
}
GP4_IMPL(0x005c9c90, FUN_005c9c90, "thiscall(ptr[0x3e0]:{*bytes, 0x8c:f32[-1000..1000], 0x90:f32[-1000..1000], 0x168:f32[-100..100], 0x2a0:ptr[16]:com=IDirect3DVertexBuffer8, 0x204:f32, 0x208:f32, 0x20c:f32, 0x210:f32, 0x2bc:ptr[0x18]:{0:f32[-100..100], 4:f32[-100..100], 8:f32[-100..100], 0xc:f32[-100..100]},0x2f4:f32,0x318:f32[-100..100], 0x31c:f32[-100..100], 0x320:f32[-100..100], 0x324:f32[-100..100], 0x328:f32, 0x32c:f32,0x2a8:f32[-100..100], 0x2ac:f32[-100..100], 0x2b0:i32{=0,1,2}, 0x2b4:i32{=0,1,2}, 0x2c8:u32{=0,1}, 0x2f0:i32{=0,1}, 0x3a0:i32[-1..4], 0x3b0:f32[-100..100], 0x3b4:f32[-100..100], 0x3bc:f32[-100..100], 0x3c4:i32[0..3], 0x3c8:ptr[0x48]:u32{=0}, 0x3cc:ptr[0x48]:f32[-100..100], 0x3d0:ptr[0x48]:bytes, 0x3d4:ptr[0x40]:u32{=0,1}}) -> void; globals=layout=d3ddev_00b2e808; comfail=off; gfields={0x00b2e7c0:ptr[0x300]+0x80:{0x5c:i32[2..9], 0x60:i32[2..9], 0x88:i32[2..9], 0x8c:i32[2..9], 0xb4:i32[2..9], 0xb8:i32[2..9], 0x94:ptr[0x60]:bytes, 0xc0:ptr[0x60]:bytes}, 0x009ed5b8:i32{=0,1,2,4}, 0x009ed5bc:i32{=0,1,2,4}, 0x00b471c4:ptr[0x40]:{0x10:u32{=0}, 0x14*2/4:ptr[0x40]:{0x18:u32{=1}, 0x1c:i32{=0}, 0x20:i32{=0,1}, 0x28:ptr[0x10]:u32{=0}}}}")
