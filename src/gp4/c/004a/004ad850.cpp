#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#define DAT_00a66234 GP4_GLOBAL(IDirect3DVertexBuffer8*, 0x00a66234)
#define DAT_00a66238 GP4_GLOBAL(uint8_t*, 0x00a66238)

// FUNCTION: GP4 0x004ad850
void __cdecl FUN_004ad850() {
    if (DAT_00a66238 != nullptr) {
        DAT_00a66234->Unlock();
        DAT_00a66238 = nullptr;
    }
}
GP4_IMPL(0x004ad850, FUN_004ad850, "cdecl() -> void; gfields={0x00a66234:ptr[16]:com=IDirect3DVertexBuffer8, 0x00a66238:u32{=0,1}}")
