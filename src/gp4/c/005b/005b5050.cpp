#include <gp4/gp4.h>
#include <gp4/d3d8.h>

// Stores the device and its parameters, creates the D3D engine object unless one is supplied
// (and marks the wrapper as owning it), sets render state 0x89 to 0 and returns 0.
// FUNCTION: GP4 0x005b5050
int __fastcall FUN_005b5050(uint8_t* self, void* /*edx*/, IDirect3DDevice8* device, int arg2,
                            int haveEngine, int flag) {
    GP4_GLOBAL(uint8_t, 0x00b4764b) = (uint8_t)flag;
    GP4_GLOBAL(IDirect3DDevice8*, 0x00b2e808) = device;
    GP4_GLOBAL(int, 0x00b2e80c) = arg2;
    if (haveEngine == 0) {
        void* memory = (void*)gp4::cdecl_<0x00446a40, int>(0x2ba0);
        int engine = 0;
        if (memory != 0) {
            engine = gp4::thiscall_<0x0044a310, int>(memory, GP4_GLOBAL(IDirect3DDevice8*, 0x00b2e808));
        }
        GP4_GLOBAL(int, 0x00b2e810) = engine;
        *self = 1;
    }
    gp4::thiscall_<0x005b8b10, void>((void*)0x00b2dd28);
    GP4_D3D_DEVICE->SetRenderState(0x89, 0);
    gp4::cdecl_<0x005b4f20, void>((void*)0x00b2e7c8);
    return 0;
}
GP4_IMPL(0x005b5050, FUN_005b5050, "thiscall(ptr[0x10]:bytes, ptr[16]:com=IDirect3DDevice8, i32, i32{=0,1}, i32) -> i32; globals=fuzz:i32; allocfail=1")
