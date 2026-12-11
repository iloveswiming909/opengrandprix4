#include <gp4/gp4.h>
#include <gp4/types/Class_005fa958.h>

// Slot 25 of Class_005fa958: looks up the object for the index at +0x1f50 (when its enable
// flag in the table at 0x00b304d4 is set), asks it for a value through virtual slot +0x44 and,
// when that differs from the cached value at +0x1ecc, stores it and resynchronises the length
// (0x005d6c10) and position (0x005d6aa0). Always ends with 0x005cebf0.
// FUN_005bcd00 is the table lookup; 0x005d1fa0 runs when the object at +0xd4 is set.
// FUNCTION: GP4 0x005d7140
void __fastcall FUN_005d7140(Class_005fa958* self, void* /*edx*/) {
    int32_t newValue;
    int32_t index = GP4_FIELD(int32_t, self, 0x1f50);
    if (GP4_ARRAY(uint8_t, 0x00b304d4)[index] != 0) {
        uint32_t* obj = reinterpret_cast<uint32_t*>(
            gp4::thiscall_<0x005bcd00, int32_t>(reinterpret_cast<void*>(GP4_GLOBAL(uint32_t, 0x00b471c4)), index));
        if (obj != nullptr) {
            typedef void(__fastcall * Slot44)(void*, void*, int32_t*);
            (*reinterpret_cast<Slot44**>(obj))[0x44 / 4](obj, 0, &newValue);
            if (GP4_FIELD(int32_t, self, 0x1ecc) != newValue) {
                GP4_FIELD(int32_t, self, 0x1ecc) = newValue;
                if (self->field_d0[1] != nullptr) {
                    gp4::thiscall_<0x005d1fa0, int32_t>(self->field_d0[1], 0, 1);
                }
                int32_t kind = static_cast<int32_t>(obj[1]);
                int32_t len;
                if (kind == 1) {
                    len = static_cast<int32_t>(obj[7] - obj[6]);
                    if (len != GP4_FIELD(int32_t, self, 0x1f4c)) {
                        gp4::thiscall_<0x005d6c10, int32_t>(self, len);
                    }
                } else if (kind == 4) {
                    len = static_cast<int32_t>(obj[8] - obj[7]);
                    if (len != GP4_FIELD(int32_t, self, 0x1f4c)) {
                        gp4::thiscall_<0x005d6c10, int32_t>(self, len);
                    }
                }
                int32_t base = (static_cast<int32_t>(obj[1]) == 1) ? static_cast<int32_t>(obj[6])
                                                                  : static_cast<int32_t>(obj[7]);
                gp4::thiscall_<0x005d6aa0, int32_t>(self, newValue - base);
            }
        }
    }
    gp4::thiscall_<0x005cebf0, int32_t>(self);
}
GP4_IMPL(0x005d7140, FUN_005d7140, "thiscall(ptr[0x1f60]:{0x4c:u32{=0}, 0x9c:u32{=0}, 0xd4:nptr[0x20]:{0xc:u32{=0}}, 0x1ecc:u32{=0,1,2}, 0x1f4c:i32[0..5], 0x1f50:u32{=0,1,2}}) -> void; gfields={0x00b304d4:u8{=0,1}, 0x00b304d5:u8{=0,1}, 0x00b304d6:u8{=0,1}, 0x00b471c4:ptr[0x40]:{0x14:nptr[0x80]:{0*4/4:ptr[0x100]:{0x44:u32{=0x0046b3c0}}, 4:u32{=1,4,0}, 0x18:i32[0..5], 0x1c:i32[0..5], 0x20:i32[0..5]}, 0x18:nptr[0x80]:{0*4/4:ptr[0x100]:{0x44:u32{=0x0046b3c0}}, 4:u32{=1,4,0}, 0x18:i32[0..5], 0x1c:i32[0..5], 0x20:i32[0..5]}}}; globals=layout=d3ddev_00b2e808; comfail=off")
