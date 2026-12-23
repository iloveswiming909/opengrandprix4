#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005faa50.h>

// Offers the two arguments to the GUI screen at +0xfc (0x005c11e0); when it declines, feeds the scaled step value
// (0x005d57b0, times the constant at 0x005fa210) to the control at +0x104 (flag set) or +0x100 (negated) through
// 0x005d4c80. Returns false only when +0x11c is null.
// FUNCTION: GP4 0x005d8790
uint8_t __fastcall FUN_005d8790(Class_005faa50* self, void* /*edx*/, int32_t value, int32_t flag) {
    if (self->field_11c == nullptr) {
        return 0;
    }
    if (gp4::thiscall_<0x005c11e0, uint8_t>(GP4_ARRAY(void*, 0x00b35afc)[self->field_0fc], value, flag) != 0) {
        return 1;
    }
    const int32_t alternate = GP4_FIELD(int32_t, self, 0x104);
    if (static_cast<uint8_t>(flag) != 0 && alternate != 0) {
        void* control = GP4_ARRAY(void*, 0x00b3d52c)[alternate];
        if (control != nullptr) {
            const float step = static_cast<float>(
                gp4::thiscall_<0x005d57b0, double>(control, static_cast<float>(value))
                * GP4_GLOBAL(float, 0x005fa210));
            gp4::thiscall_<0x005d4c80, void>(GP4_ARRAY(void*, 0x00b3d52c)[GP4_FIELD(int32_t, self, 0x104)], step);
            return 1;
        }
    } else {
        const int32_t index = GP4_FIELD(int32_t, self, 0x100);
        if (index != 0) {
            void* control = GP4_ARRAY(void*, 0x00b3d52c)[index];
            if (control != nullptr) {
                const float step = static_cast<float>(
                    -(gp4::thiscall_<0x005d57b0, double>(control, static_cast<float>(value))
                      * GP4_GLOBAL(float, 0x005fa210)));
                gp4::thiscall_<0x005d4c80, void>(GP4_ARRAY(void*, 0x00b3d52c)[GP4_FIELD(int32_t, self, 0x100)], step);
            }
        }
    }
    return 1;
}
GP4_IMPL(0x005d8790, FUN_005d8790, "thiscall(ptr[0x140]:{0xfc:i32{=0,1}, 0x100:i32{=0,1,2}, 0x104:i32{=0,1,2}, 0x11c:u32{=0,1,2}}, i32{=0,1,-3,100}, i32{=0,1,0x100,0x101}) -> u8; gfields={0x00b35afc*2/4:ptr[0x30]:{0x1c:nptr[0x40]:{0:ptr[0x70]:{0x58:u32{=0x005a82a0}}}}, 0x00b3d52c*3/4:nptr[0x220]:{0x84:f32, 0x88:f32, 0x160:nptr[0x120]:{0x11c:u32{=0,1}}, 0x164:nptr[0x120]:{0x11c:u32{=0,1}}, 0x170:u32{=0,1}, 0x174:f32{=-1.0,0.5,2.0}, 0x198:i32, 0x19c:i32, 0x1a8:f32, 0x1ac:f32, 0x1b4:f32{=-1.0,0.0,1.0}, 0x1b8:f32{=-2.0,0.5,3.0}, 0x1bc:f32{=-1.0,0.0,2.0}, 0x1d9:u8{=0,1}}}")
