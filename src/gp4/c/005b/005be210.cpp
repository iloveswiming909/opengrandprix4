#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa138.h>

// Toggles the element's focus: with the object at +0x5d4 set, a second call (global 0x00b47650 already equal to +0x28)
// clears the global and refreshes through 0x005be1d0 and 0x005be310(0); otherwise it stores +0x28 in the global,
// selects the entry through 0x005bb230, places the cursor with 0x005cb7d0 (-1, flag of the active object at
// 0x00b3d52c[global] +0x5dc), runs 0x005be310(arg) and stores the scaled clock 0x005c0260 as a float at +0xe8.
// Always returns 0 in al.
// FUNCTION: GP4 0x005be210
uint8_t __fastcall FUN_005be210(Class_005fa138* self, void* /*edx*/, int32_t arg) {
    if (static_cast<uint32_t>(self->field_5d4) != 0) {
        if (GP4_GLOBAL(int32_t, 0x00b47650) == self->field_28) {
            GP4_GLOBAL(int32_t, 0x00b47650) = 0;
            gp4::thiscall_<0x005be1d0, int>(self);
            gp4::thiscall_<0x005be310, int>(self, 0);
            return 0;
        }
        GP4_GLOBAL(int32_t, 0x00b47650) = self->field_28;
        gp4::thiscall_<0x005bb230, int>(reinterpret_cast<void*>(0x00b36aa0), static_cast<uint32_t>(self->field_5d4));
        uint8_t* active = GP4_ARRAY(uint8_t*, 0x00b3d52c)[GP4_GLOBAL(int32_t, 0x00b47650)];
        uint32_t rec = gp4::thiscall_<0x005bcd00, uint32_t>(GP4_GLOBAL(void*, 0x00b471c4), static_cast<uint32_t>(self->field_5d4));
        gp4::thiscall_<0x005cb7d0, int>(reinterpret_cast<void*>(rec), -1, active[0x5dc]);
        gp4::thiscall_<0x005be310, int>(self, arg);
        gp4::Regs c = {};
        c.ecx = reinterpret_cast<uint32_t>(&self->member_0e0);
        c.st_out = 1;                   // 0x005c0260 returns the time on the x87 stack
        gp4::call_regs(0x005c0260, c);
        *reinterpret_cast<float*>(&self->member_0e0.data[8]) = gp4::x87::narrow_f32(gp4::x87::out_st(c, 0));
        self->member_0e0.data[0x10] = 0;
    }
    return 0;
}
GP4_IMPL(0x005be210, FUN_005be210, "thiscall(ptr[0x600]:{0x28:u32{=0,1}, 0x138:ptr[0x20080]:{0*4/2:i16[-1..3], 0x20000*4/0x14:f32, 0x20004*4/0x14:f32, 0x20008*4/0x14:f32, 0x2000c*4/0x14:f32, 0x20010*4/0x14:f32}, 0x5d4:i32[0..0x38], 0x168:f32[0..50], 0x16c:f32[0..50], 0x184:f32[0..2], 0x8c:f32[0..50], 0x90:f32[0..50]}, i32) -> u8; globals=fuzz:i32; gfields={0x009ed5b8:i32[1..4], 0x009ed5c0:f32[0..2], 0x009ed5cd:u8{=0,1}, 0x00b47650:u32{=0,1}, 0x00b471c4:ptr[0x400]:{0x10*57/4:ptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=4,4,5}, 0x1c:i32[0..8], 0x20:i32[0..8], 0x24:ptr[0x40]:u16{0,0,1,2,3,0x41}, 0x28:ptr[0x20]:u32{=0,1,2,3,4,5,6,7}}}, 0x00b36aa0:ptr[0x20]:{4:nptr[0x40]:bytes}, 0x00b3d52c*2/4:ptr[0x600]:bytes}")
