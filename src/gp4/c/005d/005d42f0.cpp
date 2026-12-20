#include <gp4/gp4.h>
#include <gp4/types/Class_005fa850.h>

// Calls the base reader 0x005ce4e0(handle); when the file version (0x00b2ec24) is at least 0x413 it reads
// a zero-terminated string byte by byte into the buffer at +0x2bc (Stream_ReadBuffer), then copies it
// (with its terminator) to the buffer at +0x2c0. Finally calls virtual slot 0x30 on the object.
// FUNCTION: GP4 0x005d42f0
void __fastcall FUN_005d42f0(Class_005fa850* self, void* /*edx*/, int32_t handle) {
    gp4::thiscall_<0x005ce4e0, int32_t>(self, handle);
    if (GP4_GLOBAL(uint32_t, 0x00b2ec24) >= 0x413) {
        uint8_t* p = (uint8_t*)self->field_2bc - 1;
        do {
            p++;
            gp4::cdecl_<0x005c2890, int32_t>((int32_t)p, 1, 1, handle);
        } while (*p != 0);
        const uint8_t* src = (const uint8_t*)self->field_2bc;
        uint8_t* dst = GP4_FIELD(uint8_t*, self, 0x2c0);
        uint32_t n = 0;
        while (src[n] != 0) n++;
        n++;
        for (uint32_t i = 0; i < n; i++) dst[i] = src[i];
    }
    typedef void(__fastcall * Slot30)(void*, void*);
    ((Slot30)((uint32_t*)self->vtable)[0x30 / 4])(self, nullptr);
}
GP4_IMPL(0x005d42f0, FUN_005d42f0, "thiscall(ptr[0x300]:{0:u32{=0x005fa850}, 0x2bc:ptr[0x40]:u8{=0}, 0x2c0:ptr[0x40]:bytes}, i32[0..7]) -> void; gfields={0x00b2ec24:u32{=0x40a,0x412,0x413,0x420,0x44c}, 0x00b47670*32/4:ptr[0x400]:u8{=0}, 0x00b476b0*32/4:i32{=0x400}, 0x00b476d0*32/4:i32{=0}, 0x00b4771b*8/1:u8{=0}}")
