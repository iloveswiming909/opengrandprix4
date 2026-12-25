#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Delta_4f2130 { float x, y, z; };
struct Point_4f2130 { uint8_t Unknown00[0x10]; float x, y, z; };
struct Object_4f2130 { uint8_t Unknown00[0x90]; Point_4f2130* out; uint8_t Unknown94[0x0c]; };
struct Node_4f2130 { int unused; int count; int* children; int unused2; };
struct Info_4f2130 { uint8_t Unknown00[0x28]; Node_4f2130* nodes; };
struct Self_4f2130 {
    uint8_t Unknown00[0x188];
    Info_4f2130* info;       // 0x188
    uint8_t Unknown18c[0x8c];
    Object_4f2130* objects;  // 0x218
};
#pragma pack(pop)

// Adds a translation to point `node` of object `frame`, then recursively to all its child nodes.
// FUNCTION: GP4 0x004f2130
void __fastcall FUN_004f2130(Self_4f2130* self, void* /*edx*/, Delta_4f2130 delta, int node, int frame) {
    self->objects[frame].out[node].x = delta.x + self->objects[frame].out[node].x;
    self->objects[frame].out[node].y = delta.y + self->objects[frame].out[node].y;
    self->objects[frame].out[node].z = delta.z + self->objects[frame].out[node].z;
    if (self->info->nodes[node].count != 0) {
        for (int i = 0; i < self->info->nodes[node].count; ++i) {
            gp4::thiscall_<0x004f2130, void>(self, delta, self->info->nodes[node].children[i], frame);
        }
    }
}
GP4_IMPL(0x004f2130, FUN_004f2130, "thiscall(ptr[0x220]:{0x188:ptr[0x30]:{0x28:ptr[0x30]:{4:i32{=0,-1,1,2},8:ptr[8]:{0:i32{=1,2},4:i32{=1,2}},0x14:i32{=0},0x24:i32{=0}}},0x218:ptr[0x140]:{0x90:ptr[0x60]:f32[-100..100],0x130:ptr[0x60]:f32[-100..100]}}, f32[-10..10], f32[-10..10], f32[-10..10], i32{=0}, i32{=0,1}) -> void")
