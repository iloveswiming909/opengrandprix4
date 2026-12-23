#include <gp4/gp4.h>
#include <gp4/types/Class_005fa9d4.h>

typedef void(__fastcall* Slot60_005d7880)(void* self, void* /*edx*/, int32_t a, int32_t b, int32_t c, int32_t d);
typedef void(__fastcall* Slot44_005d7880)(void* self, void* /*edx*/, int32_t* out);
typedef void(__fastcall* Slot3c_005d7880)(void* self, void* /*edx*/, uint8_t* out);

// Slot 25 of Class_005fa9d4: for a kind (+0x710) of 6 or 7, asks the object for the index at +0x738 (when
// its flag in the table at 0x00b304d4 is set) for a value (slot +0x44) or a flag (slot +0x3c), and sets
// +0x40 to whether it matches +0x73c (kind 6) or is 1 (kind 7), after restarting the matching animation
// (0x005c3aa0 on the object at +0xbc or +0xc0). Kind 6 also redraws through its own slot +0x60.
// Always ends with 0x005c0050 on the member at +0x120 and 0x005cebf0.
// FUNCTION: GP4 0x005d7880
int32_t __fastcall FUN_005d7880(Class_005fa9d4* self, void* /*edx*/) {
    const int32_t kind = self->field_710;
    const int32_t state = static_cast<int32_t>(self->field_4c);
    if (kind == 6) {
        if (self->field_738 != 0 && GP4_ARRAY(uint8_t, 0x00b304d4)[self->field_738] != 0) {
            (*reinterpret_cast<Slot60_005d7880**>(self))[0x60 / 4](self, 0, 0, 0, 1, 1);
            void* obj = reinterpret_cast<void*>(gp4::thiscall_<0x005bcd00, int32_t>(
                reinterpret_cast<void*>(GP4_GLOBAL(uint32_t, 0x00b471c4)), self->field_738));
            int32_t value;
            (*reinterpret_cast<Slot44_005d7880**>(obj))[0x44 / 4](obj, 0, &value);
            if (value == GP4_FIELD(int32_t, self, 0x73c)) {
                if (self->field_9c[8] != 0) {
                    gp4::thiscall_<0x005c3aa0, int32_t>(reinterpret_cast<void*>(self->field_9c[8]), self, 1);
                }
                self->field_40 = 1;
                (*reinterpret_cast<Slot60_005d7880**>(self))[0x60 / 4](self, 0, state, 0, 1, 1);
            } else {
                if (self->field_9c[9] != 0) {
                    gp4::thiscall_<0x005c3aa0, int32_t>(reinterpret_cast<void*>(self->field_9c[9]), self, 1);
                }
                self->field_40 = 0;
                (*reinterpret_cast<Slot60_005d7880**>(self))[0x60 / 4](self, 0, state, 0, 1, 1);
            }
        }
    } else if (kind == 7) {
        if (self->field_738 != 0 && GP4_ARRAY(uint8_t, 0x00b304d4)[self->field_738] != 0) {
            void* obj = reinterpret_cast<void*>(gp4::thiscall_<0x005bcd00, int32_t>(
                reinterpret_cast<void*>(GP4_GLOBAL(uint32_t, 0x00b471c4)), self->field_738));
            uint8_t flag;
            (*reinterpret_cast<Slot3c_005d7880**>(obj))[0x3c / 4](obj, 0, &flag);
            if (flag == 1) {
                if (self->field_9c[8] != 0) {
                    gp4::thiscall_<0x005c3aa0, int32_t>(reinterpret_cast<void*>(self->field_9c[8]), self, 1);
                }
                self->field_40 = 1;
            } else {
                if (self->field_9c[9] != 0) {
                    gp4::thiscall_<0x005c3aa0, int32_t>(reinterpret_cast<void*>(self->field_9c[9]), self, 1);
                }
                self->field_40 = 0;
            }
        }
    }
    if (self->field_28 == 0x6d) {
        self->field_28 = 0x6d;
    }
    gp4::thiscall_<0x005c0050, void>(&self->member_120);
    return gp4::thiscall_<0x005cebf0, int32_t>(self);
}
GP4_IMPL(0x005d7880, FUN_005d7880, "thiscall(ptr[0x744]:{0:u32{=0x005fa9d4}, 0x28:u32{=0x6d,0,5}, 0x4c:u32{=0,1,2,5}, 0x9c*13/4:nptr[0x100]:{4:f32{=0.0,1.0}, 8:u8{=0,1}, 0xc:f32{=0.0,1000000.0}, 0x10:u32{=0}, 0x18:u32{=0}, 0x1c:u32{=0,1,2}}, 0x298:u32{=0,1,2,3}, 0x710:u32{=6,7,0}, 0xbc:nptr[0x100]:{4:f32{=0.0,1.0}, 8:u8{=0,1}, 0xc:f32{=0.0,1000000.0}, 0x10:u32{=0}, 0x18:u32{=0}, 0x1c:u32{=0,1,2}}, 0x738:u32{=0,1,2}, 0x73c:u32{=0,1,2}}) -> i32; gfields={0x00b304d5:u8{=0,1}, 0x00b304d6:u8{=0,1}, 0x00b308e0*4/4:u32{=0}, 0x00b471c4:ptr[0x40]:{0x14:ptr[0x40]:{0:ptr[0x80]:{0x3c:u32{=0x005cbd80}, 0x44:u32{=0x005cbd00}}, 0x18:u8{=0,1}, 0x24:u32{=0,1,2}}, 0x18:ptr[0x40]:{0:ptr[0x80]:{0x3c:u32{=0x005cbd80}, 0x44:u32{=0x005cbd00}}, 0x18:u8{=0,1}, 0x24:u32{=0,1,2}}}}")
