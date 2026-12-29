#include <gp4/gp4.h>
#include <gp4/x87.h>

using gp4::x87::Ext;
using gp4::x87::ext_f32;

#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)   // 0.0
#define DAT_005f0424 GP4_GLOBAL(float, 0x005f0424)   // 0.5
#define DAT_005f0564 GP4_GLOBAL(float, 0x005f0564)   // -FLT_MAX

#pragma pack(push, 1)
struct Vec3_0045c2e0 {
    float x, y, z;
};
struct Box_0045c2e0 {
    Vec3_0045c2e0 lo;
    Vec3_0045c2e0 hi;
};
// Node of the bounding tree. child[0] == -1 marks a leaf, whose child[2] and child[3] are the first
// index and the count; an absent child of an inner node is -2.
struct Node_0045c2e0 {
    int32_t child[4];
    Vec3_0045c2e0 center;
    float radius;
    Box_0045c2e0 bounds;
    uint8_t Unknown38[4];
};
struct Shape_0045c2e0 {
    uint8_t Unknown00[4];
    float radius;
    Vec3_0045c2e0 position;
    Box_0045c2e0 bounds;
    uint8_t Unknown2c[0x10];
};
struct ShapeList_0045c2e0 {
    uint8_t Unknown00[4];
    Shape_0045c2e0* shapes;
};
struct Entry_0045c2e0 {
    uint8_t Unknown00[8];
    ShapeList_0045c2e0* list;
    int32_t shapeIndex;
    uint8_t Unknown10[4];
    int32_t hasShape;
    uint8_t Unknown18[0x1c];
};
struct Model_0045c2e0 {
    uint8_t Unknown00[0x1b0];
    uint32_t entryCount;
    Entry_0045c2e0* entries;
};
#pragma pack(pop)

static __forceinline Entry_0045c2e0* EntryAt_0045c2e0(Model_0045c2e0* model, uint32_t index) {
    return index < model->entryCount ? &model->entries[index] : 0;
}

static __declspec(noinline) void EmptyBox_0045c2e0(Box_0045c2e0* box) {
    box->lo.x = 3.402823466e+38f;
    box->lo.y = 3.402823466e+38f;
    box->lo.z = 3.402823466e+38f;
    box->hi.x = -3.402823466e+38f;
    box->hi.y = -3.402823466e+38f;
    box->hi.z = DAT_005f0564;
}

static __declspec(noinline) void GrowBox_0045c2e0(Box_0045c2e0* box, const Box_0045c2e0* other) {
    if (!(box->lo.x < other->lo.x)) box->lo.x = other->lo.x;
    if (!(box->lo.y < other->lo.y)) box->lo.y = other->lo.y;
    if (!(box->lo.z < other->lo.z)) box->lo.z = other->lo.z;
    if (!(box->hi.x > other->hi.x)) box->hi.x = other->hi.x;
    if (!(box->hi.y > other->hi.y)) box->hi.y = other->hi.y;
    if (!(box->hi.z > other->hi.z)) box->hi.z = other->hi.z;
}

// Takes over the box and puts the centre in its middle; the z of the centre is also returned unrounded.
static __declspec(noinline) void SetBounds_0045c2e0(Node_0045c2e0* node, const Box_0045c2e0* box, Ext* centerZ) {
    node->bounds = *box;
    Ext half = ext_f32(DAT_005f0424);
    node->center.x = gp4::x87::narrow_f32((ext_f32(box->hi.x) + ext_f32(box->lo.x)) * half);
    node->center.y = gp4::x87::narrow_f32((ext_f32(box->hi.y) + ext_f32(box->lo.y)) * half);
    *centerZ = (ext_f32(box->hi.z) + ext_f32(box->lo.z)) * half;
    node->center.z = gp4::x87::narrow_f32(*centerZ);
    node->radius = 0.0f;
}

// Grows the node's sphere until it holds the sphere (position, radius).
static __declspec(noinline) void GrowSphere_0045c2e0(Node_0045c2e0* node, const Ext* centerZ,
                                                     const Vec3_0045c2e0* position, float radius) {
    Ext dx = ext_f32(node->center.x) - ext_f32(position->x);
    Ext dy = ext_f32(node->center.y) - ext_f32(position->y);
    Ext dz = *centerZ - ext_f32(position->z);
    Ext reach = gp4::x87::fsqrt(dz * dz + dy * dy + dx * dx) + ext_f32(radius);
    if (gp4::x87::fcom(reach, ext_f32(node->radius)) == 0) {
        node->radius = gp4::x87::narrow_f32(reach);
    }
}

static __declspec(noinline) bool HasVolume_0045c2e0(const Node_0045c2e0* node) {
    return node->radius > DAT_005f0420;
}

// Recomputes the bounding box and bounding sphere of a tree node, children first.
// FUNCTION: GP4 0x0045c2e0
void __cdecl FUN_0045c2e0(Model_0045c2e0* model, Node_0045c2e0* nodes, uint32_t* indices, int32_t nodeIndex) {
    Node_0045c2e0* node = &nodes[nodeIndex];
    Box_0045c2e0 box;
    Ext centerZ;
    if (node->child[0] == -1) {
        uint32_t* first = &indices[node->child[2]];
        Box_0045c2e0 entryBox;
        Vec3_0045c2e0 position;
        EmptyBox_0045c2e0(&box);
        for (int i = 0; i < node->child[3]; i++) {
            Entry_0045c2e0* entry = EntryAt_0045c2e0(model, first[i]);
            // An entry without a shape keeps the values of the one before.
            if (entry->hasShape != 0) {
                Shape_0045c2e0* shape = &entry->list->shapes[entry->shapeIndex];
                entryBox = shape->bounds;
                position = shape->position;
            }
            entryBox.lo.x = position.x + entryBox.lo.x;
            entryBox.lo.y = position.y + entryBox.lo.y;
            entryBox.lo.z = position.z + entryBox.lo.z;
            entryBox.hi.x = position.x + entryBox.hi.x;
            entryBox.hi.y = position.y + entryBox.hi.y;
            entryBox.hi.z = position.z + entryBox.hi.z;
            GrowBox_0045c2e0(&box, &entryBox);
        }
        if (node->child[3] > 0) {
            SetBounds_0045c2e0(node, &box, &centerZ);
            int32_t count = node->child[3];
            for (int i = 0; i < count; i++) {
                Entry_0045c2e0* entry = EntryAt_0045c2e0(model, first[i]);
                if (entry->hasShape != 0) {
                    Shape_0045c2e0* shape = &entry->list->shapes[entry->shapeIndex];
                    GrowSphere_0045c2e0(node, &centerZ, &shape->position, shape->radius);
                }
            }
            return;
        }
    } else {
        for (int i = 0; i < 4; i++) {
            if (node->child[i] != -2) {
                gp4::cdecl_<0x0045c2e0, void>(model, nodes, indices, node->child[i]);
            }
        }
        EmptyBox_0045c2e0(&box);
        int32_t used = 0;
        for (int i = 0; i < 4; i++) {
            if (node->child[i] != -2 && HasVolume_0045c2e0(&nodes[node->child[i]])) {
                GrowBox_0045c2e0(&box, &nodes[node->child[i]].bounds);
                used++;
            }
        }
        if (used != 0) {
            SetBounds_0045c2e0(node, &box, &centerZ);
            for (int i = 0; i < 4; i++) {
                if (node->child[i] != -2 && HasVolume_0045c2e0(&nodes[node->child[i]])) {
                    Node_0045c2e0* child = &nodes[node->child[i]];
                    GrowSphere_0045c2e0(node, &centerZ, &child->center, child->radius);
                }
            }
            return;
        }
    }
    node->center.z = 0.0f;
    node->center.y = 0.0f;
    node->center.x = 0.0f;
    node->radius = 0.0f;
}
GP4_IMPL(0x0045c2e0, FUN_0045c2e0, "cdecl(ptr[0x1b8]:{0x1b0:u32{=2}, 0x1b4:ptr[0x68]:{0x8:ptr[8]:{4:ptr[0xb4]:f32{=0.25,-1.5,3.0,100.0,-0.1,7.3}}, 0xc:u32[0..2], 0x14:u32{=1}, 0x3c:ptr[8]:{4:ptr[0xb4]:f32{=0.3,-2.5,33.0,-100.0,0.7}}, 0x40:u32[0..2], 0x48:u32{=0,1}}}, ptr[0x12c]:{0:u32{=0xffffffff,1,0xfffffffe}, 4:u32{=4,0xfffffffe}, 8:u32{=2,0xfffffffe}, 0xc:u32{=3,0xfffffffe}, 0x3c:u32{=0xffffffff}, 0x44:u32{=2,0xfffffffe}, 0x48:u32[0..3], 0x78:u32{=0xffffffff}, 0x80:u32{=2,0xfffffffe}, 0x84:u32[0..3], 0xb4:u32{=0xffffffff}, 0xbc:u32{=2,0xfffffffe}, 0xc0:u32[0..3], 0xf0:u32{=0xffffffff}, 0xf8:u32{=2,0xfffffffe}, 0xfc:u32[0..3]}, ptr[0x30]+8:{0:u32{=0}, 4:u32{=0,1}, 8:u32{=0,1}, 0xc:u32{=0,1}, 0x10:u32{=0}, 0x14:u32{=0,1}, 0x18:u32{=0,1}}, u32{=0}) -> void")
