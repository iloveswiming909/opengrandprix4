#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00451b20 {
    uint8_t Unknown00[8];
    uint32_t Count08;
    uint8_t Unknown0c[0x18];
    uint8_t* Entries24;
};
#pragma pack(pop)

typedef void(__stdcall* OutputDebugStringA_t)(const char* text);

// Dumps the loaded textures (entries of 0x4c bytes at +0x24) to the debug output.
// FUNCTION: GP4 0x00451b20
void __fastcall CGP4Manager_DebugTextures(Unknown_00451b20* self, void* /*edx*/) {
    char buf[256];
    OutputDebugStringA_t dbg = GP4_IAT(OutputDebugStringA_t, 0x005f0290);
    dbg(GP4_ARRAY(const char, 0x0063ec08));
    dbg(GP4_ARRAY(const char, 0x0063ebb8));
    dbg(GP4_ARRAY(const char, 0x0063ec08));
    for (uint32_t i = 0; i < self->Count08; i++) {
        uint8_t* e = self->Entries24 + i * 0x4c;
        if (*(int32_t*)e != 0 || *(int32_t*)(e + 0x38) != 0) {
            gp4::cdecl_<0x005db088, int>(buf, GP4_ARRAY(const char, 0x0063eba8), *(int32_t*)(e + 4), *(int32_t*)(e + 0x18), *(int32_t*)(e + 0x1c));
            dbg(buf);
        }
    }
    dbg(GP4_ARRAY(const char, 0x0063ec08));
}
GP4_IMPL(0x00451b20, CGP4Manager_DebugTextures, "thiscall(ptr[0x40]:{8:u32[0..5], 0x24:ptr[0x400]:{0*6/0x4c:u32{=0,1}, 4*6/0x4c:nptr[0x40]:bytes, 0x38*6/0x4c:u32{=0,1}}}) -> void")
