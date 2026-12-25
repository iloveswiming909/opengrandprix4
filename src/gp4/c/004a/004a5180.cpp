#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Matrix4 {
    float m[16];
};
struct Vec3f {
    float x, y, z;
};
// One drawable block: its matrix-table index, world position, cull byte, radius and world matrix.
struct SlotObject {
    uint8_t Unknown00[4];
    int32_t Index;          // +0x04
    uint8_t Unknown08[8];
    Vec3f Position;         // +0x10
    uint8_t Unknown1c[0x14];
    uint8_t Culled;         // +0x30
    uint8_t Unknown31[3];
    float Radius;           // +0x34
    uint8_t Unknown38[0x84];
    Matrix4 World;          // +0xbc
};
struct SlotEntry {
    uint8_t InUse;
    uint8_t Unknown01[3];
    SlotObject* Block;
};
struct SlotOwner {
    uint8_t Unknown00[4];
    uint8_t* Camera;        // +0x04
    uint8_t** Models;       // +0x08
    uint8_t Unknown0c[0x10];
    SlotEntry Slots[22];    // +0x1c
};
#pragma pack(pop)

static __forceinline void MatrixIdentity(Matrix4* o) {
    o->m[14] = 0.0f;
    o->m[13] = 0.0f;
    o->m[12] = 0.0f;
    o->m[11] = 0.0f;
    o->m[9] = 0.0f;
    o->m[8] = 0.0f;
    o->m[7] = 0.0f;
    o->m[6] = 0.0f;
    o->m[4] = 0.0f;
    o->m[3] = 0.0f;
    o->m[2] = 0.0f;
    o->m[1] = 0.0f;
    o->m[15] = 1.0f;
    o->m[10] = 1.0f;
    o->m[5] = 1.0f;
    o->m[0] = 1.0f;
}

// For every used slot: rebuilds the block's world matrix (camera matrix at +0x1fd8, then its
// position), brings `direction` into the model's frame and queues the block for drawing by depth.
// The direction is transformed in place, so it carries over from one slot to the next.
// FUNCTION: GP4 0x004a5180
void __fastcall FUN_004a5180(SlotOwner* self, void* /*edx*/, void* view, Vec3f direction) {
    for (int i = 0; i < 22; i++) {
        if (self->Slots[i].InUse == 0) {
            continue;
        }
        gp4::cdecl_<0x00446620, void>(view, &self->Slots[i].Block->Radius,
                                      &self->Slots[i].Block->Position, 0, 0, 0);
        self->Slots[i].Block->Culled = 0;
        SlotObject* block = self->Slots[i].Block;
        if (block->Culled != 0) {
            continue;
        }
        Matrix4 viewProjection = *reinterpret_cast<Matrix4*>(self->Camera + 0x2058);
        Matrix4 identity;
        MatrixIdentity(&identity);
        MatrixIdentity(&block->World);
        Matrix4 model = *reinterpret_cast<Matrix4*>(self->Models[self->Slots[i].Block->Index] + 0x4b74);
        Matrix4 rotation = model;
        Matrix4 inverse;
        rotation.m[14] = 0.0f;
        rotation.m[13] = 0.0f;
        rotation.m[12] = 0.0f;
        gp4::stdcall_<0x0055c8fa, void>(&inverse, static_cast<float*>(nullptr), &rotation);
        gp4::stdcall_<0x0055bdef, void>(&direction, &direction, &inverse);
        gp4::stdcall_<0x0055bad9, void>(&direction, &direction);
        Matrix4 camera = *reinterpret_cast<Matrix4*>(self->Camera + 0x1fd8);
        gp4::stdcall_<0x0055c3ee, void>(&self->Slots[i].Block->World, &identity, &camera);
        Matrix4 translation;
        gp4::stdcall_<0x0055cd4b, void>(&translation, self->Slots[i].Block->Position.x,
                                        self->Slots[i].Block->Position.y,
                                        self->Slots[i].Block->Position.z);
        gp4::stdcall_<0x0055c3ee, void>(&self->Slots[i].Block->World, &self->Slots[i].Block->World,
                                        &translation);
        float projected[4];
        gp4::stdcall_<0x0055bd51, void>(projected, &self->Slots[i].Block->Position, &viewProjection);
        gp4::thiscall_<0x0044bf00, void>(self->Camera, 0x004a4de0, projected[2], self->Slots[i].Block);
    }
}
GP4_IMPL(0x004a5180, FUN_004a5180, "thiscall(ptr[0x100]:{4:ptr[0x2100]:{0x1fd8*48/4:f32[-4.0..4.0]}, 8:ptr[0x20]:{0*4/4:ptr[0x4bc0]:{0x4b74*16/4:f32[-4.0..4.0]}}, 0x1c*22/8:u8{=0,1}, 0x20*22/8:ptr[0x100]:{4:u32{=0,1,2,3}, 0x10*3/4:f32[-100.0..100.0], 0x34:f32[0.0..10.0]}}, ptr[0x200]:bytes, f32[-1.0..1.0], f32[-1.0..1.0], f32[-1.0..1.0]) -> void")
