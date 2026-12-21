#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Obj_005c8740 {
    uint8_t Unknown00[0x40];
    uint32_t* Record40;
    uint8_t Unknown44[0x54];
    void* Mutex98;
};
#pragma pack(pop)

typedef uint32_t(__stdcall* WaitForSingleObject_t)(void*, uint32_t);
typedef int(__stdcall* ReleaseMutex_t)(void*);

// Under the mutex at +0x98: frees the 0x1c-byte record at +0x40, stores a fresh copy of the
// seven dwords at src there and notifies 0x005c87a0.
// FUNCTION: GP4 0x005c8740
int __fastcall FUN_005c8740(Obj_005c8740* self, void* /*edx*/, const uint32_t* src) {
    GP4_IAT(WaitForSingleObject_t, 0x5f0284)(self->Mutex98, 0xffffffff);
    if (self->Record40) {
        gp4::cdecl_<0x00446a60, int>((int)(uintptr_t)self->Record40);
        self->Record40 = nullptr;
    }
    uint32_t* rec = (uint32_t*)(uintptr_t)gp4::cdecl_<0x00446a40, int>(0x1c);
    self->Record40 = rec;
    for (int i = 0; i < 7; i++) rec[i] = src[i];
    gp4::thiscall_<0x005c87a0, int>(self);
    return GP4_IAT(ReleaseMutex_t, 0x5f0288)(self->Mutex98);
}
GP4_IMPL(0x005c8740, FUN_005c8740, "thiscall(ptr[0x100]:{0x40:nptr[0x20]:bytes, 0x98:u32{=0x3001,0x3002}}, ptr[0x20]:bytes) -> i32; emu=skip:win32 WaitForSingleObject+ReleaseMutex")
