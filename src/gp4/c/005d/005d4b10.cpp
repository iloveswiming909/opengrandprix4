#include <gp4/gp4.h>
#include <gp4/types/Class_005fa8cc.h>
#include <gp4/x87.h>

#define DAT_009ed5b8 GP4_GLOBAL(int32_t, 0x009ed5b8)
#define DAT_009ed5bc GP4_GLOBAL(int32_t, 0x009ed5bc)
#define g_nMenuGpm_FileVersion GP4_GLOBAL(int32_t, 0x00b2ec24)

typedef void(__fastcall* Slot30Fn)(void* self, void* edx);

// Loader slot 6 of the 0x005fa8cc class: runs the base loader 0x005ce4e0 on the stream handle, reads
// +0x178..+0x184, +0x1c4, +0x1b8, +0x1b4, +0x168 (then +0x170 and +0x16c for newer file versions) with
// the stream reader 0x005c2890, runs vtable slot 0x30 (12), stores +0x1c4 scaled by DAT_009ed5b8 and
// DAT_009ed5bc as floats at +0x1a8/+0x1ac, and finishes with Gadget_SplitRect 0x005d5140 and 0x005d50e0.
// The file version is the global 0x00b2ec24.
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_nMenuGpm_FileVersion.
// FUNCTION: GP4 0x005d4b10
void __fastcall FUN_005d4b10(Class_005fa8cc* self, void* /*edx*/, int32_t handle) {
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    gp4::thiscall_<0x005ce4e0, int32_t>(self, handle);
    gp4::cdecl_<0x005c2890, uint32_t>(&self->field_178, 4, 1, handle);
    gp4::cdecl_<0x005c2890, uint32_t>(&self->field_17c, 4, 1, handle);
    gp4::cdecl_<0x005c2890, uint32_t>(&self->field_180, 4, 1, handle);
    gp4::cdecl_<0x005c2890, uint32_t>(&self->field_184, 4, 1, handle);
    gp4::cdecl_<0x005c2890, uint32_t>(base + 0x1c4, 4, 1, handle);
    gp4::cdecl_<0x005c2890, uint32_t>(base + 0x1b8, 4, 1, handle);
    gp4::cdecl_<0x005c2890, uint32_t>(base + 0x1b4, 4, 1, handle);
    gp4::cdecl_<0x005c2890, uint32_t>(base + 0x168, 4, 1, handle);
    if (g_nMenuGpm_FileVersion >= 0x424) {
        gp4::cdecl_<0x005c2890, uint32_t>(&self->field_170, 4, 1, handle);
    }
    if (g_nMenuGpm_FileVersion >= 0x44a) {
        gp4::cdecl_<0x005c2890, uint32_t>(base + 0x16c, 4, 1, handle);
    }
    reinterpret_cast<Slot30Fn>(reinterpret_cast<const uint32_t*>(self->vtable)[0x30 / 4])(self, nullptr);
    gp4::x87::Ext scaled = gp4::x87::ext_i32(GP4_FIELD(int32_t, self, 0x1c4));
    GP4_FIELD(float, self, 0x1a8) = gp4::x87::narrow_f32(scaled / gp4::x87::ext_i32(DAT_009ed5b8));
    GP4_FIELD(float, self, 0x1ac) = gp4::x87::narrow_f32(scaled / gp4::x87::ext_i32(DAT_009ed5bc));
    gp4::thiscall_<0x005d5140, void>(self);
    gp4::thiscall_<0x005d50e0, void>(self);
}
GP4_IMPL(0x005d4b10, FUN_005d4b10, "thiscall(ptr[0x1dc]:layout=type_Class_005fa8cc, i32[0..7]) -> void; gfields={0x009ed5b8:i32{=640,480}, 0x009ed5bc:i32{=480,640}, 0x00b2ec24:u32{=0x3fa,0x424,0x44a}, 0x00b47610:i32[0..2], 0x00b47614:ptr[0x1000]:bytes, 0x00b47670*32/4:ptr[0x400]:u8{=0}, 0x00b476b0*32/4:i32{=0x400}, 0x00b476d0*32/4:i32{=0}, 0x00b476f3*8/1:u8{=0}, 0x00b4771b*8/1:u8{=0}}")
