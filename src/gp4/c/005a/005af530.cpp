#include <gp4/gp4.h>
#include <gp4/types/Class_005f9e28.h>
#include <string.h>

typedef void(__fastcall* SaveEntry_t)(Class_005f9e28*, void*, int, int);

// Writes one preset of the mix file: the "***PRESET***" header line, one section per line entry (virtual
// slot 0x34) up to `columns`, one per slot 0x30 entry up to `lines`, then the two bytes at 0x009ed138.
// FUNCTION: GP4 0x005af530
void __fastcall FUN_005af530(Class_005f9e28* self, void* /*edx*/, int32_t preset) {
    char line[100];
    gp4::cdecl_<0x005db088, int>(line, GP4_ARRAY(const char, 0x009ed13c), preset);
    gp4::cdecl_<0x004d47b0, uint32_t>(self->stream_030, line, static_cast<uint32_t>(strlen(line)));
    for (int i = 0; i < self->columns; i++) {
        (*reinterpret_cast<SaveEntry_t* const*>(self))[0x34 / 4](self, 0, preset, i);
    }
    for (int j = 0; j < self->lines; j++) {
        (*reinterpret_cast<SaveEntry_t* const*>(self))[0x30 / 4](self, 0, preset, j);
    }
    gp4::cdecl_<0x004d47b0, uint32_t>(self->stream_030, GP4_ARRAY(const char, 0x009ed138), 2);
}
GP4_IMPL(0x005af530, FUN_005af530, "thiscall(ptr[0x40]:{0:u32{=0x005f9e28}, 8:i32[0..3], 0xc:i32[0..3], 0x20:ptr[0x40]:{0*4/0x10:ptr[0x100]:bytes, 4*4/0x10:ptr[0x100]:bytes, 8*4/0x10:ptr[0x100]:bytes}, 0x24:ptr[0x10]:{0*4/4:ptr[0x20]:{0*4/4:ptr[0x40]:bytes}}, 0x28:ptr[0x40]:bytes, 0x2c:ptr[0x40]:bytes, 0x30:u32{=0x009edc80}}, i32[0..3]) -> void")
