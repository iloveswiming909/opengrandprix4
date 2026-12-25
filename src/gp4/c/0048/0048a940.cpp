#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Vec3_0048a940 { uint32_t x, y, z; };
// 0x2a0-byte record; the object holds 25 of them.
struct Node_0048a940 {
    uint8_t Unknown00[0x2a0];
};
#pragma pack(pop)

// Tests the object's sphere against the view frustum; when it only partly intersects and `perNode` is set, each of
// the 25 nodes is tested on its own. A node's hidden byte (+0x2d5) is set when it is outside.
// FUNCTION: GP4 0x0048a940
void __fastcall FUN_0048a940(uint8_t* self, void* /*edx*/, void* frustum, uint32_t radius, uint32_t perNode) {
    gp4::thiscall_<0x004877e0, void>(self);
    Vec3_0048a940 centre = *reinterpret_cast<Vec3_0048a940*>(self + 0x3a4);
    const int result = gp4::cdecl_<0x00446620, int>(frustum, &radius, &centre, 0, 0, 0);
    self[0x4a06] = 0;
    if (result == 0) {
        self[0x4a05] = 1;
    } else {
        self[0x4a05] = 0;
        if (result == 1) {
            self[0x4a06] = 1;
        }
    }
    if (self[0x4a05] != 0) {
        uint8_t* hidden = self + 0x2d5;
        for (int i = 0; i < 25; i++, hidden += 0x2a0) {
            *hidden = 1;
        }
        return;
    }
    if (static_cast<uint8_t>(perNode) != 0 && result != 2) {
        uint8_t* pos = self + 0x3a8;
        for (int i = 0; i < 25; i++, pos += 0x2a0) {
            Vec3_0048a940 nodeCentre = *reinterpret_cast<Vec3_0048a940*>(pos - 4);
            perNode = *reinterpret_cast<uint32_t*>(pos - 0x90);
            if (gp4::cdecl_<0x00446620, int>(frustum, &perNode, &nodeCentre, 0, 0, 0) == 0) {
                pos[-0xd3] = 1;
            } else {
                pos[-0xd3] = 0;
            }
        }
        return;
    }
    uint8_t* hidden = self + 0x2d5;
    for (int i = 0; i < 25; i++, hidden += 0x2a0) {
        *hidden = 0;
    }
}
GP4_IMPL(0x0048a940, FUN_0048a940, "thiscall(ptr[0x5000]:layout=scenegraph_00487750, ptr[0x200]:f32, u32{=0x3dcccccd,0x40a00000,0x44fa0000}, i32{=0,1}) -> void")
