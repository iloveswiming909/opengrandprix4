#include <gp4/gp4.h>
#include <gp4/types/Class_005fa9d4.h>

#define g_nMenuGpm_FileVersion GP4_GLOBAL(int32_t, 0x00b2ec24)

static __forceinline void Read(void* dest, int32_t size, int32_t stream) {
    gp4::cdecl_<0x005c2890, void>(dest, size, 1, stream);  // Stream_ReadBuffer
}

typedef void(__fastcall* Slot30)(void* self, void* /*edx*/);

// Loads the object from the menu file stream: the base part (0x005ce4e0), then the fields present for
// g_nMenuGpm_FileVersion, then virtual +0x30 and a copy of the dword at +0x704 to +0x298.
// FUNCTION: GP4 0x005d7e10
int32_t __fastcall FUN_005d7e10(Class_005fa9d4* self, void* /*edx*/, int32_t stream) {
    gp4::thiscall_<0x005ce4e0, void>(self, stream);
    Read(&self->field_710, 4, stream);
    Read(&GP4_FIELD(int32_t, self, 0x734), 4, stream);
    int32_t* field704 = &GP4_FIELD(int32_t, self, 0x704);
    Read(field704, 4, stream);
    Read(&self->field_718, 4, stream);
    Read(&self->field_708, 4, stream);
    Read(&self->field_720, 4, stream);
    Read(&GP4_FIELD(int32_t, self, 0x730), 4, stream);
    if (g_nMenuGpm_FileVersion >= 0x3f9) {
        Read(&self->field_728, 4, stream);
    }
    if (g_nMenuGpm_FileVersion >= 0x3ff) {
        Read(&self->field_738, 4, stream);
    }
    if (g_nMenuGpm_FileVersion >= 0x418) {
        Read(&GP4_FIELD(int32_t, self, 0x73c), 4, stream);
    }
    if (g_nMenuGpm_FileVersion >= 0x435) {
        Read(&GP4_FIELD(uint8_t, self, 0x740), 1, stream);
    }
    if (g_nMenuGpm_FileVersion >= 0x44e) {
        Read(&GP4_FIELD(uint8_t, self, 0x700), 1, stream);
    }
    ((Slot30)(*reinterpret_cast<void***>(self))[0x30 / 4])(self, nullptr);
    int32_t value = *field704;
    self->member_120.field_178 = value;
    return value;
}
GP4_IMPL(0x005d7e10, FUN_005d7e10, "thiscall(ptr[0x744]:layout=type_Class_005fa9d4, i32[0..3]) -> i32; gfields={0x00b2ec24:i32{=0x3e9,0x3f6,0x3f8,0x3f9,0x3fe,0x3ff,0x417,0x418,0x434,0x435,0x44d,0x44e,0x500}, 0x00b4771b*4/1:u8{=0,1}, 0x00b476b0*4/4:i32{=0x1000}, 0x00b476d0*4/4:i32{=0,4,8}, 0x00b47670*4/4:ptr[0x1000]:u8[0x80..0xff], 0x00b4761c:i32[0..3], 0x00b47620:ptr[0x800]:{0:u8{=0}}, 0x00b47610:i32[0..2], 0x00b47614:ptr[0x2000]:{0:u8{=0}}}")
