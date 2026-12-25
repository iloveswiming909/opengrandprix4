#include <gp4/gp4.h>
#include <gp4/x87.h>

#define DAT_005fa134 GP4_GLOBAL(float, 0x005fa134)

#pragma pack(push, 1)
struct Unknown_005bcae0 {
    uint32_t Unknown00;
    uint32_t Unknown04;
    float Unknown08[4];
    uint32_t Unknown18[4];
    float Unknown28[4];
    float Unknown38[4];
    uint32_t Unknown48;
    Unknown_005bcae0* Next4c;
};

struct Unknown_005bcae0_Owner {
    uint8_t Unknown00[0x28];
    Unknown_005bcae0* Head28;
};
#pragma pack(pop)

// Allocates a 0x50-byte node, stores the two arguments, expands the packed bytes of the
// second argument into four scaled floats (+0x38, copied to +0x08 and +0x28), and appends
// the node to the singly linked list headed at owner+0x28 (next links at +0x4c).
// FUNCTION: GP4 0x005bcae0
int32_t __fastcall FUN_005bcae0(Unknown_005bcae0_Owner* self, void* /*edx*/, int32_t arg0, int32_t arg1) {
    const uint32_t node_addr = gp4::cdecl_<0x00446a40, uint32_t>(0x50u);
    Unknown_005bcae0* node = reinterpret_cast<Unknown_005bcae0*>(static_cast<uintptr_t>(node_addr));
    const uint32_t packed = static_cast<uint32_t>(arg1);
    node->Unknown00 = static_cast<uint32_t>(arg0);
    node->Unknown04 = packed;
    const float c0 = gp4::x87::narrow_f32(gp4::x87::ext_i64(static_cast<uint64_t>(packed & 0xffu)) * gp4::x87::ext_f32(DAT_005fa134));
    const float c1 = gp4::x87::narrow_f32(gp4::x87::ext_i64(static_cast<uint64_t>((packed >> 8) & 0xffu)) * gp4::x87::ext_f32(DAT_005fa134));
    const float c2 = gp4::x87::narrow_f32(gp4::x87::ext_i64(static_cast<uint64_t>((packed >> 16) & 0xffu)) * gp4::x87::ext_f32(DAT_005fa134));
    const float c3 = gp4::x87::narrow_f32(gp4::x87::ext_i64(static_cast<uint64_t>(packed >> 24)) * gp4::x87::ext_f32(DAT_005fa134));
    node->Unknown18[0] = 0;
    node->Unknown18[1] = 0;
    node->Unknown18[2] = 0;
    node->Unknown18[3] = 0x3f800000u;
    node->Unknown38[0] = c2;
    node->Unknown38[1] = c1;
    node->Unknown38[2] = c0;
    node->Unknown38[3] = c3;
    for (int i = 0; i < 4; ++i) {
        node->Unknown08[i] = node->Unknown38[i];
        node->Unknown28[i] = node->Unknown38[i];
    }
    node->Unknown48 = 0;
    node->Next4c = nullptr;
    if (self->Head28 == nullptr) {
        self->Head28 = node;
    } else {
        Unknown_005bcae0* last = self->Head28;
        while (last->Next4c != nullptr) last = last->Next4c;
        last->Next4c = node;
    }
    return static_cast<int32_t>(node_addr);
}
GP4_IMPL(0x005bcae0, FUN_005bcae0, "thiscall(ptr[0x30]:{0x28:nptr[0x50]:{0x4c:nptr[0x50]:{0x4c:nptr[0x50]:{0x4c:u32{=0}}}}}, i32, i32) -> i32")
