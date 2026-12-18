#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00451c90 {
    uint8_t Unknown00[0xba0];
    uint32_t Count0ba0;
    uint8_t Unknown0ba4[4];
    uint8_t* Entries0ba8;
};
#pragma pack(pop)

typedef void(__stdcall* OutputDebugStringA_t)(const char* text);

// Dumps the active generic entities (entries of 0xc bytes at +0xba8) to the debug output.
// FUNCTION: GP4 0x00451c90
void __fastcall CGP4Manager_DebugGenericEntities(Unknown_00451c90* self, void* /*edx*/) {
    char buf[256];
    OutputDebugStringA_t dbg = GP4_IAT(OutputDebugStringA_t, 0x005f0290);
    dbg(GP4_ARRAY(const char, 0x0063ed88));
    dbg(GP4_ARRAY(const char, 0x0063ed28));
    dbg(GP4_ARRAY(const char, 0x0063ed88));
    for (uint32_t i = 0; i < self->Count0ba0; i++) {
        uint8_t* e = self->Entries0ba8 + i * 0xc;
        if (*(int32_t*)(e + 4) != 0) {
            gp4::cdecl_<0x005db088, int>(buf, GP4_ARRAY(const char, 0x0063ed14), *(int32_t*)e, *(int32_t*)(e + 4), *(int32_t*)(e + 8));
            dbg(buf);
        }
    }
    dbg(GP4_ARRAY(const char, 0x0063ec08));
}
GP4_IMPL(0x00451c90, CGP4Manager_DebugGenericEntities, "thiscall(ptr[0xbb0]:{0xba0:u32[0..5], 0xba8:ptr[0x100]:{0*6/0xc:nptr[0x40]:bytes, 4*6/0xc:nptr[0x40]:bytes}}) -> void")
