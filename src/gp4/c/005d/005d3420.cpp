#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa7d4.h>

typedef void(__fastcall* Slot30Fn)(void* self, void* edx);

// Loader slot 6 of the 0x005fa7d4 class: runs the base loader 0x005ce4e0 on the stream handle, then reads the
// members at +0x7ac, +0x7b4, +0x7c4, +0x7d0, +0x7d8, +0x7e0, +0x7e8, +0x7f0, +0x7f8, +0x810 (always), +0x818 (byte, file
// version >= 0x41d), +0x7c0 (4 x 1 byte, >= 0x437), +0x800/+0x808 (>= 0x43f), with the stream reader 0x005c2890.
// Then it derives three floats from +0x7ac and +0x7b4 divided by the globals 0x009ed5b8/0x009ed5bc and finishes
// through vtable slot 0x30. The file version is the global 0x00b2ec24.
// FUNCTION: GP4 0x005d3420
void __fastcall FUN_005d3420(Class_005fa7d4* self, void* /*edx*/, int32_t handle) {
    using namespace gp4::x87;
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    gp4::thiscall_<0x005ce4e0, int>(self, handle);
    gp4::cdecl_<0x005c2890, uint32_t>(base + 0x7ac, 4, 1, handle);
    gp4::cdecl_<0x005c2890, uint32_t>(base + 0x7b4, 4, 1, handle);
    gp4::cdecl_<0x005c2890, uint32_t>(base + 0x7c4, 4, 1, handle);
    gp4::cdecl_<0x005c2890, uint32_t>(base + 0x7d0, 4, 1, handle);
    gp4::cdecl_<0x005c2890, uint32_t>(base + 0x7d8, 4, 1, handle);
    gp4::cdecl_<0x005c2890, uint32_t>(base + 0x7e0, 4, 1, handle);
    gp4::cdecl_<0x005c2890, uint32_t>(base + 0x7e8, 4, 1, handle);
    gp4::cdecl_<0x005c2890, uint32_t>(base + 0x7f0, 4, 1, handle);
    gp4::cdecl_<0x005c2890, uint32_t>(base + 0x7f8, 4, 1, handle);
    gp4::cdecl_<0x005c2890, uint32_t>(base + 0x810, 4, 1, handle);
    if (GP4_GLOBAL(int32_t, 0x00b2ec24) >= 0x41d) {
        gp4::cdecl_<0x005c2890, uint32_t>(base + 0x818, 1, 1, handle);
    }
    if (GP4_GLOBAL(int32_t, 0x00b2ec24) >= 0x437) {
        gp4::cdecl_<0x005c2890, uint32_t>(base + 0x7c0, 1, 4, handle);
    }
    if (GP4_GLOBAL(int32_t, 0x00b2ec24) >= 0x43f) {
        gp4::cdecl_<0x005c2890, uint32_t>(base + 0x800, 4, 1, handle);
        gp4::cdecl_<0x005c2890, uint32_t>(base + 0x808, 4, 1, handle);
    }
    const int32_t a = *reinterpret_cast<int32_t*>(base + 0x7ac);
    const int32_t b = *reinterpret_cast<int32_t*>(base + 0x7b4);
    const int32_t d0 = GP4_GLOBAL(int32_t, 0x009ed5b8);
    const int32_t d1 = GP4_GLOBAL(int32_t, 0x009ed5bc);
    *reinterpret_cast<float*>(base + 0x7b0) = narrow_f32(ext_i32(a) / ext_i32(d0));
    const Ext eb = ext_i32(b);
    *reinterpret_cast<float*>(base + 0x7b8) = narrow_f32(eb / ext_i32(d0));
    *reinterpret_cast<float*>(base + 0x7bc) = narrow_f32(eb / ext_i32(d1));
    reinterpret_cast<Slot30Fn>(reinterpret_cast<const uint32_t*>(self->vtable)[0x30 / 4])(self, nullptr);
}
GP4_IMPL(0x005d3420, FUN_005d3420, "thiscall(ptr[0x820]:{0:u32{=0x005fa7d4}}, i32[0..7]) -> void; gfields={0x00b2ec24:u32{=0x41c,0x41d,0x436,0x437,0x43e,0x43f}, 0x009ed5b8:i32{=3,7,100}, 0x009ed5bc:i32{=2,5,60}, 0x00b47670*32/4:ptr[0x400]:u8{=0}, 0x00b476b0*32/4:i32{=0x400}, 0x00b476d0*32/4:i32{=0}, 0x00b4771b*8/1:u8{=0}}")
