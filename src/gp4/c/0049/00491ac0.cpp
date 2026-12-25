#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Vec3_00491ac0 {
    uint32_t w[3];
    Vec3_00491ac0() {}
    Vec3_00491ac0(const Vec3_00491ac0& src) { gp4::thiscall_<0x00491c50, uint32_t>(this, &src); }
};
struct Zero3_00491ac0 { uint32_t x, y, z; };
struct MatData_00491ac0 { uint32_t w[16]; };
struct Mat_00491ac0 {
    MatData_00491ac0 d;
    Mat_00491ac0(const Mat_00491ac0& src) { gp4::thiscall_<0x00491c70, uint32_t>(this, &src); }
};
struct Scene_00491ac0 {
    uint8_t Unknown00[0x14];
    int32_t* GroupSizes;              // 0x14
    uint8_t Unknown18[0x30 - 0x18];
    int32_t GroupCount;               // 0x30
    uint8_t Unknown34[0x1fc - 0x34];
    uint8_t* GroupFlagsA;             // 0x1fc
    uint8_t* GroupFlagsB;             // 0x200
    uint8_t Unknown204[0x20c - 0x204];
    uint8_t* ItemFlagsA;              // 0x20c
    MatData_00491ac0* Matrices;       // 0x210
    uint8_t* ItemFlagsB;              // 0x214
    uint8_t* Items;                   // 0x218
    uint8_t Unknown21c[0x630 - 0x21c];
    uint32_t Value630;                // 0x630
};
#pragma pack(pop)

#define DAT_00a539bc GP4_GLOBAL(Scene_00491ac0*, 0x00a539bc)

typedef void (__fastcall* Draw_00491c90)(void* self, int edx, Vec3_00491ac0 position, Mat_00491ac0 transform,
                                         float scale, uint32_t value, Zero3_00491ac0 offset, float range);

// The caller reads ecx afterwards: it stays `this` when there is no scene, otherwise it ends as the
// group loop counter (0 when there are no groups). Hence the register convention.
// FUNCTION: GP4 0x00491ac0
void __cdecl FUN_00491ac0(gp4::Regs* r) {
    void* self = reinterpret_cast<void*>(r->ecx);
    Scene_00491ac0* scene = DAT_00a539bc;
    if (scene == 0)
        return;
    uint8_t* items = scene->Items;
    int index = 0;
    int group;
    for (group = 0; group < scene->GroupCount; group++) {
        if (scene->GroupFlagsA[group] && scene->GroupFlagsB[group]) {
            for (int i = 0; i < scene->GroupSizes[group]; i++, index++) {
                if (scene->ItemFlagsA[index] && scene->ItemFlagsB[index]) {
                    MatData_00491ac0 matrix = scene->Matrices[index];
                    Zero3_00491ac0 zero = { 0, 0, 0 };
                    matrix.w[12] = 0;
                    matrix.w[13] = 0;
                    matrix.w[14] = 0;
                    reinterpret_cast<Draw_00491c90>(0x00491c90)(
                        self, 0,
                        *reinterpret_cast<const Vec3_00491ac0*>(items + index * 0xa0 + 0x74),
                        *reinterpret_cast<const Mat_00491ac0*>(&matrix),
                        0.65f, scene->Value630, zero, 1000000.0f);
                    scene = DAT_00a539bc;
                }
            }
        } else {
            index += scene->GroupSizes[group];
        }
    }
    r->ecx = static_cast<uint32_t>(group);
}
GP4_IMPL(0x00491ac0, FUN_00491ac0, "regs(ecx:ptr[0x9960]:{0x15f4:ptr[0x10]:u32[0..3],0x9948:ptr[0x800]:u32[0..3],0x994c:u32[0..3]}) -> (ecx); globals=layout=mesh_00453330; gfields={0x00a539bc:nptr[0x640]:{0x14:ptr[0x20]:u32[0..2],0x30:i32[0..3],0x1fc:ptr[0x20]:u8{0,1,1},0x200:ptr[0x20]:u8{0,1,1},0x20c:ptr[0x20]:u8{0,1,1},0x210:ptr[0x200]:f32{=0.0,1.0,2.0},0x214:ptr[0x20]:u8{0,1,1},0x218:ptr[0x500]:f32{=0.0,1.0,2.0},0x630:u32[0..3]}}")
