#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004eb850 {
    uint8_t Unknown00[0x20];
    uint8_t* Manager20;   // its +8 dword is passed first to 0x00464bb0
    uint8_t Unknown24[4];
    uint32_t* Table28;    // array of dwords; &Table28[index] is the last argument
};
#pragma pack(pop)

// Converts `value` with 0x0046b070 and forwards it with fixed parameters to 0x00464bb0; returns
// 0x80004005 (E_FAIL) when that returns non-zero, else 0.
// FUNCTION: GP4 0x004eb850
int32_t __fastcall FUN_004eb850(Unknown_004eb850* self, void* /*edx*/, int32_t value, int32_t index) {
    const int32_t a = *(int32_t*)(self->Manager20 + 8);
    uint32_t* slot = self->Table28 + index;
    const int32_t b = gp4::stdcall_<0x0046b070, int32_t>(value);
    const int32_t r = gp4::cdecl_<0x00464bb0, int32_t>(a, b, -1, -1, 1, 0, 0x15, 1, 2, 1, 0, 0, 0, (int32_t)slot);
    return r != 0 ? (int32_t)0x80004005 : 0;
}
GP4_IMPL(0x004eb850, FUN_004eb850, "thiscall(ptr[0x40]:{0x20:ptr[0x20]:{8:ptr[16]:com=IDirect3DDevice8}, 0x28:ptr[0x40]:u32{=0}}, ptr[0x40]:{0:u8{=0x61,0x62}, 1:u32{=0x6167742e}, 5:u8{=0}}, i32[0..7]) -> i32; files={a*!:buf[0x1012]:{*bytes, 0:u32{=0x00020000}, 4:u32{=0}, 8:u32{=0}, 0xc:u16{=16,32}, 0xe:u16{=8,16,32}, 0x10:u16{=0x2820}}, *!:buf[0x20]:{0*8/4:u32{=0}}}; wall=1800")
