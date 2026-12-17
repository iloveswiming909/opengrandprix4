#include <gp4/gp4.h>
#include <gp4/types/Class_005fa6b0.h>

// Advances the state machine at +0x4c: states 0, 2, 4, 7 and 10 are resting states and stay. For
// any other state, the object registered for it in the table at +0x9c (if any) is notified
// (0x005c3aa0 with this and 1) and finished (0x005c3b60); then the state moves on:
// 1 -> 0; 3, 6, 12 -> 2; 5, 9 -> 4; 8 -> 7; 11 -> 10.
// FUNCTION: GP4 0x005ce880
void __fastcall FUN_005ce880(Class_005fa6b0* self, void* /*edx*/) {
    int32_t state = self->field_4c;
    if (state == 0 || state == 2 || state == 4 || state == 7 || state == 10) {
        return;
    }
    if (self->field_9c[state] != 0) {
        gp4::thiscall_<0x005c3aa0, int32_t>(reinterpret_cast<void*>(self->field_9c[state]), self, 1);
        gp4::thiscall_<0x005c3b60, uint8_t>(reinterpret_cast<void*>(self->field_9c[self->field_4c]));
    }
    switch (self->field_4c) {
    case 1:
        self->field_4c = 0;
        break;
    case 3:
    case 6:
    case 12:
        self->field_4c = 2;
        break;
    case 5:
    case 9:
        self->field_4c = 4;
        break;
    case 8:
        self->field_4c = 7;
        break;
    case 11:
        self->field_4c = 10;
        break;
    }
}
GP4_IMPL(0x005ce880, FUN_005ce880, "thiscall(ptr[0x100]:{0x4c:u32[0..13], 0x9c*13/4:nptr[0x40]:{8:u8{=0,1}, 0xc:f32{=-1.0,0.0,1000000.0}, 0x10:u32{=0}, 0x1c:u32{=0,1,2}}}) -> void")
