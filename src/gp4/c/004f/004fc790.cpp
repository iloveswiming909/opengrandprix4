#include <gp4/gp4.h>

#define DAT_00aa0820 GP4_GLOBAL(uint32_t*, 0x00aa0820)
#define DAT_00aa1ae8 GP4_GLOBAL(uint8_t*, 0x00aa1ae8)

#pragma pack(push, 1)
struct Unknown_004fc790 { uint8_t Unknown00[0x30]; int32_t Count30; };
#pragma pack(pop)

// Resets Count30 records: each 4x4 float matrix in the DAT_00aa1ae8 table to identity and each
// three-dword entry of the DAT_00aa0820 table to zero.
// FUNCTION: GP4 0x004fc790
void __fastcall FUN_004fc790(Unknown_004fc790* self) {
    for (int32_t i = 0; i < self->Count30; ++i) {
        uint32_t* m = reinterpret_cast<uint32_t*>(DAT_00aa1ae8 + i * 0x40);
        m[14] = 0;
        m[13] = 0;
        m[12] = 0;
        m[11] = 0;
        m[9] = 0;
        m[8] = 0;
        m[7] = 0;
        m[6] = 0;
        m[4] = 0;
        m[3] = 0;
        m[2] = 0;
        m[1] = 0;
        m[15] = 0x3f800000u;
        m[10] = 0x3f800000u;
        m[5] = 0x3f800000u;
        m[0] = 0x3f800000u;
        DAT_00aa0820[i * 3] = 0;
        DAT_00aa0820[i * 3 + 1] = 0;
        DAT_00aa0820[i * 3 + 2] = 0;
    }
}
GP4_IMPL(0x004fc790, FUN_004fc790, "thiscall(ptr[0x40]:{0x30:i32[0..4]}) -> void; gfields={0x00aa1ae8:ptr[0x108]:bytes, 0x00aa0820:ptr[0x40]:bytes}")
