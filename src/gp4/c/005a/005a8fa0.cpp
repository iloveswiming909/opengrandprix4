#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005a8fa0 {
    uint8_t Unknown00[0xc0];
    uint32_t Value_c0;
    uint32_t Value_c4;
    uint32_t Value_c8;
    uint8_t Unknowncc[4];
    uint32_t Value_d0;
    uint8_t Unknownd4[4];
    uint32_t Value_d8;
    uint32_t Value_dc;
    uint32_t Value_e0;
    uint32_t Value_e4;
};
#pragma pack(pop)

// Property setter: stores `value` into the field selected by `id` (2 -> +0xc0, 3 -> +0xc4, 4 -> +0xc8,
// 6 -> +0xd0, 8 -> +0xd8, 9 -> +0xdc, 10 -> +0xe0, 11 -> +0xe4) and returns 0; any other id returns 1.
// FUNCTION: GP4 0x005a8fa0
int32_t __fastcall FUN_005a8fa0(Unknown_005a8fa0* self, void* /*edx*/, uint32_t id, uint32_t value) {
    switch (id) {
    case 2: self->Value_c0 = value; return 0;
    case 3: self->Value_c4 = value; return 0;
    case 4: self->Value_c8 = value; return 0;
    case 6: self->Value_d0 = value; return 0;
    case 8: self->Value_d8 = value; return 0;
    case 9: self->Value_dc = value; return 0;
    case 10: self->Value_e0 = value; return 0;
    case 11: self->Value_e4 = value; return 0;
    default: return 1;
    }
}
GP4_IMPL(0x005a8fa0, FUN_005a8fa0, "thiscall(ptr[0x100]:bytes, u32{0,1,2,3,4,5,6,7,8,9,10,11,12,0xffffffff}, u32) -> i32")
