#include <gp4/gp4.h>

#pragma pack(push, 1)
// Owner global: its +4 is the resource/texture manager passed to every callee.
struct ResMgrOwner_0048d8d0 {
    uint8_t Unknown00[4];
    uint8_t* Manager04;
};
#pragma pack(pop)

// Vtable slot 0 of the popped car objects: a deleting destructor (thiscall, flags on the stack).
typedef void(__fastcall* DelDtor_0048d8d0)(void* self, void* /*edx*/, int flags);

// Copies a 0-terminated string into a 0x20-byte table entry (the tail is already zeroed).
static void CopyName32_0048d8d0(char* dst, const char* src) {
    do {
        *dst++ = *src;
    } while (*src++ != 0);
}

// Renderer teardown: pops the object table at 0x00a51fd8 (count 0x00a53a94) calling each object's
// deleting destructor, drains the pending-release queues through the manager at [0x00a4dc28]+4,
// frees the wheel and other resource handles plus their texture indexes, then looks up each
// bundled texture name in the manager's table and releases the record while it stays in use.
// FUNCTION: GP4 0x0048d8d0
int __cdecl FUN_0048d8d0(void) {
    int n = GP4_GLOBAL(int32_t, 0x00a53a94);
    while (n != 0) {
        void* obj = GP4_ARRAY(void*, 0x00a51fd4)[n];
        GP4_GLOBAL(int32_t, 0x00a53a94) = n - 1;
        if (obj != nullptr) {
            DelDtor_0048d8d0 dtor = reinterpret_cast<DelDtor_0048d8d0>(
                (*reinterpret_cast<uint32_t**>(obj))[0]);
            dtor(obj, nullptr, 1);
        }
        n = GP4_GLOBAL(int32_t, 0x00a53a94);
        GP4_ARRAY(void*, 0x00a51fd8)[n] = nullptr;
    }
    ResMgrOwner_0048d8d0* owner = GP4_GLOBAL(ResMgrOwner_0048d8d0*, 0x00a4dc28);
    gp4::cdecl_<0x004841d0, void>(owner->Manager04);
    owner = GP4_GLOBAL(ResMgrOwner_0048d8d0*, 0x00a4dc28);
    uint8_t* mgr = owner->Manager04;
    if (GP4_GLOBAL(uint32_t, 0x00a4d698) != 0) {
        gp4::thiscall_<0x0044f350, int>(mgr, &GP4_GLOBAL(uint32_t, 0x00a4d698));
        gp4::thiscall_<0x0044f3d0, int>(mgr, &GP4_GLOBAL(uint32_t, 0x00a4d69c));
        GP4_GLOBAL(uint32_t, 0x00a4d698) = 0;
        GP4_GLOBAL(uint32_t, 0x00a4d69c) = 0;
    }
    if (GP4_GLOBAL(int32_t, 0x00644bbc) != -1) {
        gp4::thiscall_<0x00451220, int>(mgr, GP4_GLOBAL(int32_t, 0x00644bbc));
    }
    owner = GP4_GLOBAL(ResMgrOwner_0048d8d0*, 0x00a4dc28);
    mgr = owner->Manager04;
    if (GP4_GLOBAL(uint32_t, 0x00a4d6a4) != 0) {
        gp4::thiscall_<0x0044f350, int>(mgr, &GP4_GLOBAL(uint32_t, 0x00a4d6a4));
        gp4::thiscall_<0x0044f3d0, int>(mgr, &GP4_GLOBAL(uint32_t, 0x00a4d6a8));
        GP4_GLOBAL(uint32_t, 0x00a4d6a4) = 0;
        GP4_GLOBAL(uint32_t, 0x00a4d6a8) = 0;
    }
    if (GP4_GLOBAL(int32_t, 0x00644c08) != -1) {
        gp4::thiscall_<0x00451220, int>(mgr, GP4_GLOBAL(int32_t, 0x00644c08));
    }
    char names[11][32] = {{0}};
    CopyName32_0048d8d0(names[0], GP4_ARRAY(const char, 0x0064503c));
    CopyName32_0048d8d0(names[1], GP4_ARRAY(const char, 0x00645024));
    CopyName32_0048d8d0(names[2], GP4_ARRAY(const char, 0x00645004));
    CopyName32_0048d8d0(names[3], GP4_ARRAY(const char, 0x00644ff0));
    CopyName32_0048d8d0(names[4], GP4_ARRAY(const char, 0x00644fdc));
    CopyName32_0048d8d0(names[5], GP4_ARRAY(const char, 0x00644fc4));
    CopyName32_0048d8d0(names[6], GP4_ARRAY(const char, 0x00644fac));
    CopyName32_0048d8d0(names[7], GP4_ARRAY(const char, 0x00644c84));
    CopyName32_0048d8d0(names[8], GP4_ARRAY(const char, 0x00644f9c));
    CopyName32_0048d8d0(names[9], GP4_ARRAY(const char, 0x00644f8c));
    names[10][0] = GP4_GLOBAL(char, 0x009fb2d4);
    mgr = GP4_GLOBAL(ResMgrOwner_0048d8d0*, 0x00a4dc28)->Manager04;
    for (const char* name = names[0]; *name != 0; name += 0x20) {
        const int32_t index = gp4::thiscall_<0x004513b0, int32_t>(mgr, name);
        if (index != -1) {
            while (*reinterpret_cast<uint32_t*>(GP4_FIELD(uint8_t*, mgr, 0x24) + index * 0x4c) != 0) {
                gp4::thiscall_<0x00451220, int>(mgr, index);
            }
        }
    }
    return 0;
}
GP4_IMPL(0x0048d8d0, FUN_0048d8d0, "cdecl() -> i32; gfields={0x00a53a94:u32[0..3], 0x00a51fd8*4/4:nptr[8]:{0:ptr[8]:{0:u32{=0x005a82b0,0x005a8270}}}, 0x00a4dc28:ptr[8]:{4:ptr[0xba0]:{8:u32[0..8], 0x24:ptr[0x260]:{0*8/0x4c:u32{=0,1,2}, 4*8/0x4c:u32{=0x0064503c,0x00644ff0,0x00644f9c,0x00644f8c,0x00644c84,0x00644c94,0}, 0x38*8/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x40*8/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x44*8/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}}, 0xb80:u32{=0,1,2,3}, 0xb84:u32[0..3], 0xb90:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}}, 0xb94:ptr[0x40]:{8:u32{=0,0x00a58b88},0x14:u32{=0,0x00a58b88},0x20:u32{=0,0x00a58b88}}}}, 0x00a4d698:u32{=0x00a80100,0x00a80200,0x00a80400,0}, 0x00a4d69c:u32{=0,0x00a58b88}, 0x00a4d6a4:u32{=0x00a80100,0x00a80200,0x00a80400,0}, 0x00a4d6a8:u32{=0,0x00a58b88}, 0x00644bbc:i32{=0xffffffff,0,1,2,3}, 0x00644c08:i32{=0xffffffff,0,1,2,3}, 0x009fb2d4:u8{=0}, 0x00643b20*9/4:i32{=-1,0,1}, 0x00643b48*12/4:i32{=-1,0,1}, 0x00a58b88:ptr[0x40]:{8:u32{=0x0046b3c0}}, 0x00a80000*0x500/1:u8, 0x00a80100:u32{=0x00a80300}, 0x00a80200:u32{=0x00a80300}, 0x00a80308:u32{=0x0046b3c0}}")
