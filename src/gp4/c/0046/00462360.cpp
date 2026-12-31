#include <gp4/gp4.h>

// Forwards to 0x004623a0 on the same object with fixed middle arguments.
// FUNCTION: GP4 0x00462360
void __fastcall FUN_00462360(void* self, void* /*edx*/, void* a1, int a2, int a3, void* a4) {
    gp4::thiscall_<0x004623a0, void>(self, a1, a2, a3, 0.5f, 1.2f, 0.7f, 0.8f,
                                     0.2f, 0.0f, a4, 0);
}
GP4_IMPL(0x00462360, FUN_00462360,
         "thiscall(ptr[0x40]:{0x38:ptr[16]:com=IDirect3DCubeTexture8{w=2|4|8,h=2|4|8,"
         "fmt=0x15|0x16|0x17|0x31545844|0x35545844}}, ptr[0x14]:f32, i32, i32,"
         " ptr[0x10]:{0x8:ptr[16]:com=IDirect3DDevice8}) -> void; maxinsn=1000000000; wall=3600; comfail=off:IDirect3DDevice8::GetDisplayMode")
