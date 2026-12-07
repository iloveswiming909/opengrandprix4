#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_005d8310 {
    uint8_t Unknown00[0x120];
    uint32_t* Vtable120;
    uint8_t Unknown124[0x5e4];
    float Value708;
    float Value70c;
};
#pragma pack(pop)

typedef int32_t(__fastcall* Slot3c_t)(void* self, void* edx, int32_t a, int32_t b);

// Scales the int `value` by the float constant at 0x005fa12c, stores it at +0x70c (and at +0x708 when the
// low byte of `flag` is set), then forwards (value, flag) to virtual slot +0x3c of the sub-object at +0x120.
// FUNCTION: GP4 0x005d8310
int32_t __fastcall FUN_005d8310(Unknown_005d8310* self, void* /*edx*/, int32_t value, int32_t flag) {
    float scaled = gp4::x87::narrow_f32(gp4::x87::ext_i32(value) * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa12c)));
    self->Value70c = scaled;
    if ((uint8_t)flag != 0) {
        self->Value708 = scaled;
    }
    Slot3c_t fn = (Slot3c_t)self->Vtable120[0x3c / 4];
    return fn((uint8_t*)self + 0x120, nullptr, value, flag);
}
GP4_IMPL(0x005d8310, FUN_005d8310, "thiscall(ptr[0x720]:{0x120:ptr[0x40]:{0x3c:u32{=0x005a82a0}}}, i32[-1000..1000], i32{=0,1,0x100,5}) -> i32")
