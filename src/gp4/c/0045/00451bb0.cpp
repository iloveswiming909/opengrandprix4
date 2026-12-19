#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00451bb0 {
    uint8_t Unknown00[0xb80];
    uint32_t VbCount0b80;
    uint32_t IbCount0b84;
    uint8_t Unknown0b88[8];
    uint8_t* VbEntries0b90;
    uint8_t* IbEntries0b94;
};
#pragma pack(pop)

typedef void(__stdcall* OutputDebugStringA_t)(const char* text);

// Dumps the active vertex buffers and index buffers (entries of 0xc bytes: name, size, live flag) to the debug output.
// FUNCTION: GP4 0x00451bb0
void __fastcall CGP4Manager_DebugBuffers(Unknown_00451bb0* self, void* /*edx*/) {
    char buf[256];
    OutputDebugStringA_t dbg = GP4_IAT(OutputDebugStringA_t, 0x005f0290);
    dbg(GP4_ARRAY(const char, 0x0063ecc8));
    dbg(GP4_ARRAY(const char, 0x0063ec78));
    dbg(GP4_ARRAY(const char, 0x0063ecc8));
    for (uint32_t i = 0; i < self->VbCount0b80; i++) {
        uint8_t* e = self->VbEntries0b90 + i * 0xc;
        if (*(int32_t*)(e + 8) != 0) {
            gp4::cdecl_<0x005db088, int>(buf, GP4_ARRAY(const char, 0x0063ec64), *(int32_t*)e, *(int32_t*)(e + 4));
            dbg(buf);
        }
    }
    for (uint32_t i = 0; i < self->IbCount0b84; i++) {
        uint8_t* e = self->IbEntries0b94 + i * 0xc;
        if (*(int32_t*)(e + 8) != 0) {
            gp4::cdecl_<0x005db088, int>(buf, GP4_ARRAY(const char, 0x0063ec54), *(int32_t*)e, *(int32_t*)(e + 4));
            dbg(buf);
        }
    }
    dbg(GP4_ARRAY(const char, 0x0063ec08));
}
GP4_IMPL(0x00451bb0, CGP4Manager_DebugBuffers, "thiscall(ptr[0xba0]:{0xb80:u32[0..5], 0xb84:u32[0..5], 0xb90:ptr[0x40]:{0*5/0xc:nptr[0x10]:u8{=0x41,0x42,0}, 4*5/0xc:i32, 8*5/0xc:u32{=0,1}}, 0xb94:ptr[0x40]:{0*5/0xc:nptr[0x10]:u8{=0x41,0x42,0}, 4*5/0xc:i32, 8*5/0xc:u32{=0,1}}}) -> void")
