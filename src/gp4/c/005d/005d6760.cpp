#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa958.h>

#define DAT_005fa0d0 GP4_GLOBAL(float, 0x005fa0d0)
#define DAT_009ed5b8 GP4_GLOBAL(int32_t, 0x009ed5b8)
#define DAT_009ed5bc GP4_GLOBAL(int32_t, 0x009ed5bc)

// Vtable slot 1 (+4) of a gadget: set its position (x, y, commit).
typedef void (__thiscall *SetPosition_t)(void* self, uint32_t x, uint32_t y, uint32_t commit);

static __forceinline uint32_t bits_of(float value) {
    union { float f; uint32_t u; } u;
    u.f = value;
    return u.u;
}

// Moves the gadget to (x, y): stores the pair at +0x64/+0x68 too when `commit` is set, updates the
// layout rectangle and moves the two child gadgets (the second one offset by one pixel).
// FUNCTION: GP4 0x005d6760
void __fastcall FUN_005d6760(Class_005fa958* self, void* /*edx*/, uint32_t x, uint32_t y, uint32_t commit) {
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    if (static_cast<uint8_t>(commit) != 0) {
        GP4_FIELD(uint32_t, p, 0x64) = x;
        GP4_FIELD(uint32_t, p, 0x68) = y;
    }
    GP4_FIELD(uint32_t, p, 0x84) = x;
    GP4_FIELD(uint32_t, p, 0x88) = y;
    gp4::thiscall_<0x005d6690, void>(self);  // Gadget_UpdateLayoutRect

    Class_005fa138* first = &self->member_160[0];
    (*(SetPosition_t*)((const uint8_t*)first->vtable + 4))(
        first, GP4_FIELD(uint32_t, p, 0x84), GP4_FIELD(uint32_t, p, 0x88), commit);

    Class_005fa138* second = &self->member_160[1];
    (*(SetPosition_t*)((const uint8_t*)second->vtable + 4))(
        second,
        bits_of(gp4::x87::narrow_f32(
            gp4::x87::ext_f32(DAT_005fa0d0) / gp4::x87::ext_i32(DAT_009ed5b8) +
            gp4::x87::ext_f32(GP4_FIELD(float, p, 0x84)))),
        bits_of(gp4::x87::narrow_f32(
            gp4::x87::ext_f32(DAT_005fa0d0) / gp4::x87::ext_i32(DAT_009ed5bc) +
            gp4::x87::ext_f32(GP4_FIELD(float, p, 0x88)))),
        commit);

    gp4::thiscall_<0x005cd400, int>(&self->member_0e0, GP4_FIELD(uint32_t, p, 0x84), GP4_FIELD(uint32_t, p, 0x88));
    gp4::thiscall_<0x005cd400, int>(&self->member_120, GP4_FIELD(uint32_t, p, 0x1f24), GP4_FIELD(uint32_t, p, 0x1f28));
}
GP4_IMPL(0x005d6760, FUN_005d6760, "thiscall(ptr[0x1f60]:{*bytes, 0x84:f32[-100..100], 0x88:f32[-100..100], 0x8c:f32[-100..100], 0x90:f32[-100..100], 0x1ed4:i32{=0,1}, 0x1f34:f32[-10..10], 0x1f38:f32[-10..10], 0x1f3c:f32[-4..4], 0x160:u32{=0x005fa138}, 0x2b4:nptr[0x100]:bytes, 0x740:u32{=0x005fa138}, 0x894:nptr[0x100]:bytes}, f32, f32, u32{=0,1,2,0x100,0xffffff00}) -> void; gfields={0x00b4766c:f32[-100..100], 0x009ed5b8:i32{=640,800,1024}, 0x009ed5bc:i32{=480,600,768}}")
