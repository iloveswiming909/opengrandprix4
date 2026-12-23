#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005d3f10 {
    uint8_t Unknown00[0x7d8];
    uint32_t Value7d8;   // 0x7d8
    uint32_t Value7dc;
    uint8_t Unknown7e0[8];
    uint32_t Value7e8;
    uint32_t Value7ec;
    uint8_t Unknown7f0[8];
    uint32_t Value7f8;
    uint32_t Value7fc;
    uint8_t Unknown800[8];
    uint32_t Value808;
    uint32_t Value80c;
};
#pragma pack(pop)

// Stores a value into one of four two-dword entries (index 0..3). The second dword is always written and, for
// indices 0..2, the value is passed to 0x005cd6f0 on the matching sub-object; a non-zero flag also writes the
// first dword.
// FUNCTION: GP4 0x005d3f10
void __fastcall FUN_005d3f10(Unknown_005d3f10* self, void* /*edx*/, int index, uint32_t value, uint8_t flag) {
    if (flag) {
        if (index == 0) {
            self->Value7d8 = value;
            goto first;
        }
        if (index == 1) {
            self->Value7e8 = value;
            goto second;
        }
        if (index == 2) {
            self->Value7f8 = value;
            goto third;
        }
        if (index == 3) {
            self->Value808 = value;
            self->Value80c = value;
            return;
        }
    }
    if (index == 0) {
    first:
        self->Value7dc = value;
        gp4::thiscall_<0x005cd6f0, int>(reinterpret_cast<uint8_t*>(self) + 0xe4, value);
    } else if (index == 1) {
    second:
        self->Value7ec = value;
        gp4::thiscall_<0x005cd6f0, int>(reinterpret_cast<uint8_t*>(self) + 0x124, value);
    } else if (index == 2) {
    third:
        self->Value7fc = value;
        gp4::thiscall_<0x005cd6f0, int>(reinterpret_cast<uint8_t*>(self) + 0x164, value);
    } else if (index == 3) {
        self->Value80c = value;
    }
}
GP4_IMPL(0x005d3f10, FUN_005d3f10, "thiscall(ptr[0x820]:{0xe4:u32{=0},0xf4:u32{=5,6},0xf8:u32{=0},0x124:u32{=0},0x134:u32{=5,6},0x138:u32{=0},0x164:u32{=0},0x174:u32{=5,6},0x178:u32{=0}}, i32{0,1,2,3,4}, u32{=5}, u8{=0,1}) -> void; globals=layout=d3ddev_00b2e808; comfail=off")
