#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_004819e0 {
    uint8_t Unknown00[0x10];
    void* Mesh10;
    uint8_t Unknown14[4];
    int32_t Frozen18;
};
#pragma pack(pop)

// Animates the pit lollipop: counts down the timer at 0x00a4b930 (its blink flag goes to 0x00a4b92c),
// builds the swing matrix at 0x00a4b8a8 from the animation position (unless the object is frozen),
// combines it with the given matrix into 0x00a4b868 and applies the result to the mesh.
// FUNCTION: GP4 0x004819e0
void __fastcall FUN_004819e0(Unknown_004819e0* self, void* /*edx*/, const void* parent) {
    uint16_t position = GP4_GLOBAL(uint16_t, 0x0066d886);
    if (position != 0x8000) {
        int32_t timer = GP4_GLOBAL(int32_t, 0x00a4b930);
        if (timer != 0) {
            --timer;
            GP4_GLOBAL(int32_t, 0x00a4b930) = timer;
            GP4_GLOBAL(uint8_t, 0x00a4b92c) = static_cast<int8_t>(timer & 0x1f) < 0x1a;
        } else {
            GP4_GLOBAL(uint8_t, 0x00a4b92c) = 0;
        }
        uint16_t holdPosition = GP4_GLOBAL(uint16_t, 0x0088f6be);
        int32_t hold = holdPosition;
        int32_t travel;
        if (position > holdPosition) {
            travel = position + hold - 0x800;
        } else {
            travel = hold - position;
        }
        gp4::x87::Ext ratio = gp4::x87::ext_i32(travel) / gp4::x87::ext_i32(hold);
        if (self->Frozen18 == 0) {
            float angle = gp4::x87::narrow_f32(ratio * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f08f8)) +
                                               gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f08f4)));
            gp4::stdcall_<0x0055cd4b, void>(GP4_ARRAY(float, 0x00a4b8a8), 0, angle, 0x3ee66666);
        }
    }
    gp4::stdcall_<0x0055c3ee, void>(GP4_ARRAY(float, 0x00a4b868), GP4_ARRAY(float, 0x00a4b8a8), parent);
    gp4::thiscall_<0x004578c0, void>(self->Mesh10, GP4_ARRAY(float, 0x00a4b868), -1);
    gp4::thiscall_<0x00457e70, void>(self->Mesh10, -1, 0);
}
GP4_IMPL(0x004819e0, FUN_004819e0, "thiscall(ptr[0x20]:{0x10:ptr[0x2a0]:{0x1b0:u32{=0}, 0x1b4:u32{=0}, 0x1c4:ptr[0x40]:bytes, 0x1f8:u8{=0}, 0x1fc:i32{=0}, 0x294:u8{=0,1}}, 0x18:u32{=0,0,1}}, ptr[0x40]:f32[-10..10]) -> void; gfields={0x0066d886:u16{=0x8000,0,0x100,0x800,0x900,0x4000,0xffff}, 0x0088f6be:u16{=0,0x800,0x900,0x1000,0x4000}, 0x00a4b930:i32{=0,1,2,0x1b,0x20,0x3f}, 0x00a4b92c:u8, 0x00a4b8a8*16/4:f32[-10..10]}")
