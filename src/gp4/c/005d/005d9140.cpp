#include <gp4/gp4.h>
#include <gp4/types/Class_005faacc.h>

typedef void(__fastcall* SlotFn)(Class_005faacc*, void*);

// Loads the item from the stream handle: base loader 0x005ce4e0, then the fields +0x120, +0x130, +0x134,
// +0x128 (file version above 0x3f8) and the byte +0x138 (version above 0x439); then virtual slot +0x30.
// FUNCTION: GP4 0x005d9140
void __fastcall FUN_005d9140(Class_005faacc* self, void* /*edx*/, int32_t stream) {
    gp4::thiscall_<0x005ce4e0, int>(self, stream);
    gp4::cdecl_<0x005c2890, uint32_t>(&self->field_120, 4, 1, stream);
    gp4::cdecl_<0x005c2890, uint32_t>(&self->field_130, 4, 1, stream);
    gp4::cdecl_<0x005c2890, uint32_t>(&self->field_134, 4, 1, stream);
    if (GP4_GLOBAL(int32_t, 0x00b2ec24) >= 0x3f9) {
        gp4::cdecl_<0x005c2890, uint32_t>(&self->field_128, 4, 1, stream);
    }
    if (GP4_GLOBAL(int32_t, 0x00b2ec24) >= 0x43a) {
        gp4::cdecl_<0x005c2890, uint32_t>(&GP4_FIELD(uint8_t, self, 0x138), 1, 1, stream);
    }
    const uint8_t* vt = (const uint8_t*)self->vtable;
    ((SlotFn)(*(const uint32_t*)(vt + 0x30)))(self, 0);
}
GP4_IMPL(0x005d9140, FUN_005d9140, "thiscall(ptr[0x140]:layout=type_Class_005faacc, i32[0..7]) -> void; gfields={0x00b2ec24:u32{=0x3f8,0x3f9,0x439,0x43a}, 0x00b47670*32/4:ptr[0x100]:bytes, 0x00b476b0*32/4:i32{=4,5,8,16,40}, 0x00b476d0*32/4:i32{=0,1,2,3}, 0x00b4771b*8/1:u8{=0,0,1}}")
