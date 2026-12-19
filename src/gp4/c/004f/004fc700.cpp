#include <gp4/gp4.h>

#define DAT_00aa0820 GP4_GLOBAL(uint32_t*, 0x00aa0820)
#define DAT_00aa1ae8 GP4_GLOBAL(uint32_t*, 0x00aa1ae8)

#pragma pack(push, 1)
struct Unknown_004fc700 {
    uint8_t Unknown00[0x30];
    int32_t End30;
    int32_t Start34;
};
#pragma pack(pop)

// FUNCTION: GP4 0x004fc700
void __fastcall FUN_004fc700(Unknown_004fc700* self, void* /*edx*/, int unused) {
    for (int i = self->Start34; i < self->End30; i++) {
        uint32_t* m = DAT_00aa1ae8 + i * 16;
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
        m[15] = 0x3f800000;
        m[10] = 0x3f800000;
        m[5] = 0x3f800000;
        m[0] = 0x3f800000;
        DAT_00aa0820[i * 3] = 0;
        DAT_00aa0820[i * 3 + 1] = 0;
        DAT_00aa0820[i * 3 + 2] = 0;
    }
}
GP4_IMPL(0x004fc700, FUN_004fc700, "thiscall(ptr[0x100]:{0x30:i32[0..4], 0x34:i32[0..4]}, i32) -> void; gfields={0x00aa1ae8:ptr[0x200]:bytes, 0x00aa0820:ptr[0x100]:bytes}")
