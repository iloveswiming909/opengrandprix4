#include <gp4/gp4.h>
#include <gp4/types/Class_005faa50.h>

typedef void(__fastcall* Slot30Fn)(void* self, void* edx);

// Loader slot 6 of the 0x005faa50 class: runs the base loader 0x005ce4e0 on the stream handle, then reads the
// members +0xfc, +0x100, +0x104 (always), +0x108/+0x10c (file version >= 0x3fb), +0x120..+0x12c (>= 0x449) and the
// byte +0x131 (>= 0x44d) with the stream reader 0x005c2890, and finishes through vtable slot 0x30 (12).
// The file version is the global 0x00b2ec24. The bytes +0x100, +0x104 and +0x131 lie in padding of the type.
// FUNCTION: GP4 0x005d8b90
void __fastcall FUN_005d8b90(Class_005faa50* self, void* /*edx*/, int32_t handle) {
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    gp4::thiscall_<0x005ce4e0, int>(self, handle);
    gp4::cdecl_<0x005c2890, uint32_t>(&self->field_0fc, 4, 1, handle);
    gp4::cdecl_<0x005c2890, uint32_t>(base + 0x100, 4, 1, handle);
    gp4::cdecl_<0x005c2890, uint32_t>(base + 0x104, 4, 1, handle);
    if (GP4_GLOBAL(int32_t, 0x00b2ec24) >= 0x3fb) {
        gp4::cdecl_<0x005c2890, uint32_t>(&self->field_108, 4, 1, handle);
        gp4::cdecl_<0x005c2890, uint32_t>(&self->field_10c, 4, 1, handle);
    }
    if (GP4_GLOBAL(int32_t, 0x00b2ec24) >= 0x449) {
        gp4::cdecl_<0x005c2890, uint32_t>(&self->field_120, 4, 1, handle);
        gp4::cdecl_<0x005c2890, uint32_t>(&self->field_124, 4, 1, handle);
        gp4::cdecl_<0x005c2890, uint32_t>(&self->field_128, 4, 1, handle);
        gp4::cdecl_<0x005c2890, uint32_t>(&self->field_12c, 4, 1, handle);
    }
    if (GP4_GLOBAL(int32_t, 0x00b2ec24) >= 0x44d) {
        gp4::cdecl_<0x005c2890, uint32_t>(base + 0x131, 1, 1, handle);
    }
    reinterpret_cast<Slot30Fn>(reinterpret_cast<const uint32_t*>(self->vtable)[0x30 / 4])(self, nullptr);
}
GP4_IMPL(0x005d8b90, FUN_005d8b90, "thiscall(ptr[0x140]:{0:u32{=0x005faa50}}, i32[0..7]) -> void; gfields={0x00b2ec24:u32{=0x3fa,0x3fb,0x448,0x449,0x44c,0x44d}, 0x00b47670*32/4:ptr[0x400]:u8{=0}, 0x00b476b0*32/4:i32{=0x400}, 0x00b476d0*32/4:i32{=0}, 0x00b4771b*8/1:u8{=0}}")
