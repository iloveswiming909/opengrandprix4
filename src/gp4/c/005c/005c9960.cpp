#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa2f8.h>

#define g_nMenuGpm_FileVersion GP4_GLOBAL(int32_t, 0x00b2ec24)
#define DAT_009ed5b8 GP4_GLOBAL(int32_t, 0x009ed5b8)
#define DAT_009ed5bc GP4_GLOBAL(int32_t, 0x009ed5bc)

static __forceinline void Read(void* dest, int32_t size, int32_t stream) {
    gp4::cdecl_<0x005c2890, void>(dest, size, 1, stream);  // Stream_ReadBuffer
}

// Loads the object from the menu file stream: the base fields (0x005ce4e0), then its own fields, the
// list of +0x3c4 entries (arrays at +0x3c8/+0x3cc/+0x3d0, resized by 0x005ca040; files older than
// 0x42b hold a single entry whose second value is 100.0f) and finally three ratios of the read integers
// to the globals 0x009ed5b8/0x009ed5bc.
// FUNCTION: GP4 0x005c9960
void __fastcall FUN_005c9960(uint8_t* self, void* /*edx*/, int32_t stream) {
    gp4::thiscall_<0x005ce4e0, void>(self, stream);
    Read(self + 0x360, 4, stream);
    Read(self + 0x364, 4, stream);
    Read(self + 0x370, 4, stream);
    Read(self + 0x374, 4, stream);
    Read(self + 0x380, 4, stream);
    Read(self + 0x384, 4, stream);
    Read(self + 0x390, 4, stream);
    Read(self + 0x3ac, 4, stream);
    Read(self + 0x3b8, 4, stream);
    Class_005fa2f8* obj = reinterpret_cast<Class_005fa2f8*>(self);
    if (g_nMenuGpm_FileVersion >= 0x42b) {
        int32_t* count = &obj->field_3c4;
        Read(count, 4, stream);
        gp4::thiscall_<0x005ca040, void>(self, *count);
        for (int32_t i = 0; i < *count; i++) {
            Read(reinterpret_cast<int32_t*>(obj->field_3c8) + i, 4, stream);
            Read(GP4_FIELD(int32_t*, self, 0x3cc) + i, 4, stream);
            if (g_nMenuGpm_FileVersion >= 0x42c) {
                Read(GP4_FIELD(uint8_t*, self, 0x3d0) + i, 1, stream);
            }
        }
    } else {
        obj->field_3c4 = 1;
        gp4::thiscall_<0x005ca040, void>(self, 1);
        Read(obj->field_3c8, 4, stream);
        *GP4_FIELD(uint32_t*, self, 0x3cc) = 0x42c80000;
    }
    Read(self + 0x3c0, 4, stream);
    if (g_nMenuGpm_FileVersion >= 0x438) {
        Read(self + 0x3a4, 1, stream);
    }
    if (g_nMenuGpm_FileVersion >= 0x44f) {
        Read(self + 0x398, 4, stream);
    }
    GP4_FIELD(float, self, 0x3bc) = gp4::x87::narrow_f32(
        gp4::x87::ext_i32(GP4_FIELD(int32_t, self, 0x3b8)) / gp4::x87::ext_i32(DAT_009ed5b8));
    const gp4::x87::Ext value = gp4::x87::ext_i32(GP4_FIELD(int32_t, self, 0x3ac));
    GP4_FIELD(float, self, 0x3b0) = gp4::x87::narrow_f32(value / gp4::x87::ext_i32(DAT_009ed5b8));
    GP4_FIELD(float, self, 0x3b4) = gp4::x87::narrow_f32(value / gp4::x87::ext_i32(DAT_009ed5bc));
}
GP4_IMPL(0x005c9960, FUN_005c9960, "thiscall(ptr[0x400]:{*bytes, 0x3c4:i32[0..4], 0x3c8:nptr[0x48]:bytes, 0x3cc:nptr[0x48]:bytes, 0x3d0:nptr[0x48]:bytes}, i32[0..3]) -> void; gfields={0x00b2ec24:i32{=0x3e9,0x3f6,0x42a,0x42b,0x42c,0x437,0x438,0x44e,0x44f,0x500}, 0x00b4771b*4/1:u8{=0}, 0x00b476b0*4/4:i32{=0x1000}, 0x00b476d0*4/4:i32{=0}, 0x00b47670*4/4:ptr[0x1000]:{169:i32{=1,2,3,100,0x7fffffff,0}, 173:i32{=1,2,3,0}, 177:i32{=0,1,2,3}, 181:i32{=0,1,2,3}, 185:i32{=0,1,2,3}}, 0x00b4761c:i32[0..3], 0x00b47620:ptr[0x800]:{0:u8{=0}}, 0x00b47610:i32[0..2], 0x00b47614:ptr[0x2000]:{0:u8{=0}}, 0x009ed5b8:i32{=1,3,7,640,0,-5}, 0x009ed5bc:i32{=1,3,7,480,0,-5}}")
