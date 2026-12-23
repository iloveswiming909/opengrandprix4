#include <gp4/gp4.h>
#include <gp4/types/Class_005fa228.h>

#define g_nMenuGpm_FileVersion GP4_GLOBAL(int32_t, 0x00b2ec24)

static __forceinline void Read(void* dest, int32_t size, int32_t stream) {
    gp4::cdecl_<0x005c2890, void>(dest, size, 1, stream);  // Stream_ReadBuffer
}

// Loads the object from the menu file stream: the base class part (0x005ce4e0), then this class's own fields,
// depending on g_nMenuGpm_FileVersion. Finally converts the two integers at +0x38c and +0x388 to floats at
// +0x3d0 and +0x3d4 and calls virtual slot +0x30 (0x005c5430 in this class's vtable).
// FUNCTION: GP4 0x005c5870
int32_t __fastcall FUN_005c5870(Class_005fa228* self, void* /*edx*/, int32_t stream) {
    gp4::thiscall_<0x005ce4e0, void>(self, stream);
    Read(&self->field_398, 4, stream);
    Read(&GP4_FIELD(int32_t, self, 0xf0), 4, stream);
    Read(&GP4_FIELD(int32_t, self, 0xf4), 4, stream);
    Read(&GP4_FIELD(int32_t, self, 0x294), 4, stream);
    Read(&GP4_FIELD(int32_t, self, 0x298), 4, stream);
    Read(&GP4_FIELD(int32_t, self, 0x29c), 4, stream);
    Read(&GP4_FIELD(int32_t, self, 0x2a0), 4, stream);
    int32_t* const value388 = &GP4_FIELD(int32_t, self, 0x388);
    Read(value388, 4, stream);
    Read(&GP4_FIELD(int32_t, self, 0x38c), 4, stream);
    Read(&GP4_FIELD(int32_t, self, 0x390), 4, stream);
    Read(&GP4_FIELD(int32_t, self, 0x394), 4, stream);
    Read(&self->field_3a8, 4, stream);
    if (g_nMenuGpm_FileVersion >= 0x3f9) {
        Read(&self->field_398, 4, stream);
    }
    if (g_nMenuGpm_FileVersion >= 0x423) {
        Read(&GP4_FIELD(int32_t, self, 0x3b0), 4, stream);
        Read(&GP4_FIELD(int32_t, self, 0x3ac), 4, stream);
    }
    if (g_nMenuGpm_FileVersion >= 0x439) {
        Read(&GP4_FIELD(int32_t, self, 0x384), 4, stream);
    }
    if (g_nMenuGpm_FileVersion >= 0x43b) {
        Read(&GP4_FIELD(int32_t, self, 0x3b4), 4, stream);
        Read(&GP4_FIELD(int32_t, self, 0x3b8), 4, stream);
    }
    if (g_nMenuGpm_FileVersion >= 0x43c) {
        Read(&GP4_FIELD(int32_t, self, 0x3bc), 4, stream);
        Read(&GP4_FIELD(int32_t, self, 0x3c0), 4, stream);
    }
    if (g_nMenuGpm_FileVersion >= 0x43d) {
        Read(&GP4_FIELD(int32_t, self, 0x3c4), 4, stream);
    }
    if (g_nMenuGpm_FileVersion >= 0x450) {
        Read(&GP4_FIELD(int32_t, self, 0x3c8), 4, stream);
    }
    if (g_nMenuGpm_FileVersion >= 0x451) {
        Read(&GP4_FIELD(uint8_t, self, 0x3cc), 1, stream);
    }
    GP4_FIELD(float, self, 0x3d0) = static_cast<float>(GP4_FIELD(int32_t, self, 0x38c));
    GP4_FIELD(float, self, 0x3d4) = static_cast<float>(*value388);
    typedef int32_t(__fastcall * Slot)(Class_005fa228*);
    return (*reinterpret_cast<Slot* const*>(self))[0x30 / 4](self);
}
GP4_IMPL(0x005c5870, FUN_005c5870, "thiscall(ptr[0x3e0]:layout=type_Class_005fa228, i32[0..3]) -> i32; gfields={0x00b2ec24:i32{=0x3e9,0x3f3,0x3f8,0x3f9,0x422,0x423,0x438,0x439,0x43a,0x43b,0x43c,0x43d,0x44f,0x450,0x451,0x500}, 0x00b4771b*4/1:u8{=0,1}, 0x00b476b0*4/4:i32{=0x1000}, 0x00b476d0*4/4:i32{=0,4,8}, 0x00b47670*4/4:ptr[0x1000]:u8[0x80..0xff], 0x00b4761c:i32[0..3], 0x00b47620:ptr[0x800]:{0:u8{=0}}, 0x00b47610:i32[0..2], 0x00b47614:ptr[0x2000]:{0:u8{=0}}}")
