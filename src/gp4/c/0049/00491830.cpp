#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Vec3_491830 {
    uint32_t x;
    uint32_t y;
    uint32_t z;
};
struct Matrix_491830 {
    uint32_t m[16];
};
struct Entry_491830 {
    uint32_t CarIndex;       // +0x3c4c
    uint8_t Unknown04[0x14];
    Matrix_491830 Matrix;    // +0x3c64
    int32_t RecordIndex;     // +0x3ca4
    uint8_t Unknown5c[0x13];
    uint8_t Active;          // +0x3cbb
    uint8_t Unknown70[8];
};
struct List_491830 {
    uint8_t Unknown00[0x3c48];
    int32_t Count;           // +0x3c48
    Entry_491830 Entries[1];
};
#pragma pack(pop)

// For every active entry of the list: makes sure the car is up to date, then builds the car's
// position (shifted along the camera vector in modes 1 and 2), clears the translation row of the
// entry's matrix and submits both to 0x491c90.
// FUNCTION: GP4 0x00491830
void __fastcall FUN_00491830(uint8_t* self) {
    List_491830* list = *reinterpret_cast<List_491830**>(self + 0x14);
    for (int i = 0; i < list->Count; i++) {
        if (list->Entries[i].Active != 0) {
            Matrix_491830 matrix = list->Entries[i].Matrix;
            uint32_t index = list->Entries[i].CarIndex;
            matrix.m[14] = 0;
            matrix.m[13] = 0;
            matrix.m[12] = 0;
            uint8_t* car = (*reinterpret_cast<uint8_t***>(self + 0x15f8))[index];
            if (car[0x4a4c] == 0) {
                gp4::thiscall_<0x0048afa0, int>(car);
            }
            list = *reinterpret_cast<List_491830**>(self + 0x14);
            const uint32_t last = *reinterpret_cast<uint32_t*>(car + 0x4a38);
            uint8_t* moved = (*reinterpret_cast<uint8_t***>(self + 0x15f8))[list->Entries[i].CarIndex];
            Vec3_491830 position = *reinterpret_cast<Vec3_491830*>(moved + 0x364);
            const int32_t mode = *reinterpret_cast<int32_t*>(self + 0x4ac);
            if (mode == 1 || mode == 2) {
                const float* camera = reinterpret_cast<const float*>(*reinterpret_cast<uint8_t**>(self + 0x99bc) + 0x18);
                float* shifted = reinterpret_cast<float*>(&position);
                const float scale = GP4_GLOBAL(float, 0x005f04d8);
                shifted[0] = camera[0] * scale + shifted[0];
                shifted[2] = camera[2] * scale + shifted[2];
            }
            const int32_t record = list->Entries[i].RecordIndex;
            if (record == -1) {
                const Vec3_491830 direction = *reinterpret_cast<Vec3_491830*>(*reinterpret_cast<uint8_t**>(self + 0x99bc) + 0x18);
                gp4::thiscall_<0x00491c90, int>(self, position, matrix, GP4_GLOBAL(uint32_t, 0x006450b8),
                                                static_cast<int32_t>(-1), direction, last);
            } else if (GP4_GLOBAL(int32_t, 0x00a66468) == 3 && *reinterpret_cast<uint32_t*>(self + 0x4d8) != 0) {
                const Vec3_491830 direction = *reinterpret_cast<Vec3_491830*>(*reinterpret_cast<uint8_t**>(self + 0x99bc) + 0x18);
                const int32_t value = gp4::thiscall_<0x0045e770, int32_t>(
                    *reinterpret_cast<void**>(self + 0x18), *reinterpret_cast<int32_t*>(self + 0x69c + record * 0xa8));
                gp4::thiscall_<0x00491c90, int>(self, position, matrix, GP4_GLOBAL(uint32_t, 0x006450b8),
                                                value, direction, last);
            } else {
                const Vec3_491830 direction = *reinterpret_cast<Vec3_491830*>(*reinterpret_cast<uint8_t**>(self + 0x99bc) + 0x18);
                const int32_t value = gp4::thiscall_<0x0045e770, int32_t>(
                    *reinterpret_cast<void**>(self + 0x18), *reinterpret_cast<int32_t*>(self + 0x698 + record * 0xa8));
                gp4::thiscall_<0x00491c90, int>(self, position, matrix, GP4_GLOBAL(uint32_t, 0x006450b8),
                                                value, direction, last);
            }
        }
        list = *reinterpret_cast<List_491830**>(self + 0x14);
    }
}
GP4_IMPL(0x00491830, FUN_00491830, "thiscall(ptr[0x9a00]:{*bytes, 0x14:ptr[0x3e00]:{0x3c48:u32[0..3], 0x3c4c:u32{=0,1}, 0x3c64*16/4:f32[-2..2], 0x3ca4:u32{=0xffffffff,0,1,2}, 0x3cbb:u8{=0,1,1,1}, 0x3cc4:u32{=0,1}, 0x3cdc*16/4:f32[-2..2], 0x3d1c:u32{=0xffffffff,0,1,2}, 0x3d33:u8{=0,1,1,1}, 0x3d3c:u32{=0,1}, 0x3d54*16/4:f32[-2..2], 0x3d94:u32{=0xffffffff,0,1,2}, 0x3dab:u8{=0,1,1,1}}, 0x18:ptr[0x20]:{0xc:ptr[0x100]:bytes}, 0x4ac:u32{=0,1,2,3}, 0x4d8:u32{=0,1}, 0x698:u32{=0,1,2,3}, 0x69c:u32{=4,5,6,7}, 0x740:u32{=0,1,2,3}, 0x744:u32{=4,5,6,7}, 0x7e8:u32{=0,1,2,3}, 0x7ec:u32{=4,5,6,7}, 0x15f4:ptr[4]:i32, 0x15f8:ptr[8]:{0*2/4:ptr[0x4a58]:{*bytes, 0x334*12/4:f32[-1..1], 0x344:f32{=0.0,0.01}, 0x348:f32{=1.0,0.99,0.5,-1.0}, 0x34c:f32{=0.0,-0.01}, 0x364:f32[-41000..41000], 0x368:f32[-100000..100000], 0x36c:f32[-41000..41000], 0x370:f32{=1.0}, 0x4a38:f32{=-1.0,0.0,1.0,2.0,3.5,1000.0,0.001}, 0x4a4c:u8{=0,1}}}, 0x9948:ptr[0x4000]:bytes, 0x994c:i32{=0,4,64}, 0x9954:i32[0..8], 0x99bc:ptr[0x28]:{0x18:f32[-100..100], 0x1c:f32[-100..100], 0x20:f32[-100..100]}}) -> void; globals=fuzz:i32+layout=mesh_00453330; gfields={0x006450b8:f32{=0.0}, 0x00a66468:u32{=3,0}, 0x009fb058:u32{=0}, 0x009fb054:u32{=0}}")
