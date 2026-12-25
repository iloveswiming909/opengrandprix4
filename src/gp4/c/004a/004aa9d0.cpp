#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Block16_004aa9d0 { uint32_t v[16]; };
#pragma pack(pop)

// Records the view parameters on the object (+0x3c38 view index or -1, car count, detail budget),
// then runs 0x004aaec0 and, if enabled, the budget distribution.
// FUNCTION: GP4 0x004aa9d0
void __fastcall FUN_004aa9d0(uint8_t* self, void* /*edx*/, uint8_t** cars, int count,
                             Block16_004aa9d0 m1, Block16_004aa9d0 m2, int a34, uint8_t* a35,
                             int viewIndex, int a37, int viewValid, int a39, int mode) {
    *(uint8_t*)(self + 0x3c38) = (uint8_t)((char)viewValid != 0 ? viewIndex : -1);
    *(uint8_t*)(self + 0x46a0) = (uint8_t)a37;
    int high = gp4::thiscall_<0x0048abe0, int>(*cars, 0x12);
    int low = gp4::thiscall_<0x0048abe0, int>(*cars, 0);
    *(int*)(self + 0x3c44) = count;
    *(uint8_t**)(self + 0x469c) = a35;
    *(int*)(self + 0x46a8) = (low + high * 4) * 22;
    GP4_GLOBAL(int, 0x00a64f20) = viewIndex;
    float scaled = (float)*(uint32_t*)(a35 + 0xf4) * GP4_GLOBAL(float, 0x005f04e4);
    gp4::thiscall_<0x004aaec0, void>(self, cars, m1, m2, a34, scaled, a39, mode);
    if (GP4_GLOBAL(uint8_t, 0x0064b350) != 0)
        gp4::thiscall_<0x004ab790, void>(self, cars, mode);
}
GP4_IMPL(0x004aa9d0, FUN_004aa9d0,
         "thiscall(ptr[0x4800]:bytes, ptr[8]:{0*2/4:ptr[0x4a60]:{*bytes, 0x178:ptr[0xb0]:bytes, 0x30b8:ptr[0xb0]:bytes}}, i32{=0}, "
         "i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, "
         "i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, ptr[0x20]:bytes, i32, i32, i32, "
         "ptr[0x20]:bytes, ptr[0x100]:bytes, i32{=0,1}, i32, i32, i32, i32{=0,1,2}) -> void; "
         "gfields={0x0064b350:u8{=0,1}}")
