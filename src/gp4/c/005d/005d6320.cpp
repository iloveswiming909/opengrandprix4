#include <gp4/gp4.h>
#include <gp4/types/Class_005fa958.h>

typedef void(__fastcall* Slot30_005d6320)(Class_005fa958* self);

static inline void ReadField(void* dst, int32_t handle) {
    gp4::cdecl_<0x005c2890, uint32_t>(dst, 4, 1, handle);
}

// Deserialises the object from stream `handle` (the base part through 0x005ce4e0); which fields exist depends on
// the file version at 0x00b2ec24. Ends by resetting the float at +0x1f18, calling vtable slot +0x30 and copying
// the +0x1f48 field to +0x2d8. Fields the header leaves as padding are reached with GP4_FIELD.
// FUNCTION: GP4 0x005d6320
void __fastcall FUN_005d6320(Class_005fa958* self, void* /*edx*/, int32_t handle) {
    gp4::thiscall_<0x005ce4e0, int>(self, handle);
    if (GP4_GLOBAL(int32_t, 0x00b2ec24) < 0x3f4) {
        ReadField(&self->field_1ed8, handle);
    } else {
        ReadField(&self->field_1ed8, handle);
        ReadField(&self->field_1edc, handle);
        ReadField(&self->field_1ee0, handle);
        ReadField(&self->field_1ee4, handle);
    }
    ReadField(&GP4_FIELD(int32_t, self, 0x1f1c), handle);
    ReadField(&GP4_FIELD(int32_t, self, 0x1f20), handle);
    ReadField(&GP4_FIELD(int32_t, self, 0x1f40), handle);
    ReadField(&GP4_FIELD(int32_t, self, 0x1ed4), handle);
    int32_t* count = &GP4_FIELD(int32_t, self, 0x1f4c);
    ReadField(count, handle);
    if (GP4_GLOBAL(int32_t, 0x00b2ec24) >= 0x408) {
        ReadField(&GP4_FIELD(int32_t, self, 0x1f48), handle);
    } else {
        for (int32_t i = 0; *count >= 0; ) {
            ReadField(&GP4_FIELD(int32_t, self, 0x1f48), handle);
            i++;
            if (i > *count) break;
        }
    }
    if (GP4_GLOBAL(int32_t, 0x00b2ec24) >= 0x407) {
        ReadField(&GP4_FIELD(int32_t, self, 0x1f50), handle);
    }
    if (GP4_GLOBAL(int32_t, 0x00b2ec24) >= 0x440) {
        ReadField(&self->field_1ef8, handle);
        ReadField(&self->field_1f08, handle);
        ReadField(&self->field_1f00, handle);
        ReadField(&self->field_1f10, handle);
        ReadField(&GP4_FIELD(int32_t, self, 0x1f18), handle);
    }
    GP4_FIELD(uint32_t, self, 0x1f18) = 0x3ca3d70a;
    reinterpret_cast<const Slot30_005d6320*>(self->vtable)[0x30 / 4](self);
    self->member_160[0].field_178 = GP4_FIELD(int32_t, self, 0x1f48);
}
GP4_IMPL(0x005d6320, FUN_005d6320, "thiscall(ptr[0x1f60]:{0:ptr[0x40]:{0x30:u32{=0x005d6dd0}}, 0x1f4c:i32[0..3]}, i32[0..3]) -> void; gfields={0x00b2ec24:u32{=0x3f0,0x3f4,0x400,0x407,0x408,0x43f,0x440}, 0x00b4771b*4/1:u8{=0}, 0x00b476b0*4/4:i32[0x100..0x200], 0x00b476d0*4/4:i32{=0}, 0x00b47670*4/4:ptr[0x1000]:i32{=0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,1}}")
