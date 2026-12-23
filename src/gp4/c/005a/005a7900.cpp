#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005a7900 { uint32_t Unknown00; void* Manager04; };
#pragma pack(pop)

// Looks entry `index` up in the manager at +4 (0x005b1b70) and forwards the other six arguments to
// 0x005ab420 on it. Returns 0x1b59 with no manager and 7000 when the entry does not exist (`ret 0x1c`).
// FUNCTION: GP4 0x005a7900
int32_t __fastcall FUN_005a7900(Unknown_005a7900* self, void* /*edx*/, int32_t index, int32_t a1, int32_t a2,
                                int32_t a3, int32_t a4, int32_t a5, int32_t a6) {
    if (self->Manager04 == nullptr) {
        return 0x1b59;
    }
    void* entry = reinterpret_cast<void*>(gp4::thiscall_<0x005b1b70, int32_t>(self->Manager04, index));
    if (entry == nullptr) {
        return 7000;
    }
    return gp4::thiscall_<0x005ab420, int32_t>(entry, a1, a2, a3, a4, a5, a6);
}
GP4_IMPL(0x005a7900, FUN_005a7900, "thiscall(ptr[0x10]:{4:nptr[0x20]:{8:ptr[0x20]:{0:u32{=0x005f9a10}, 6:u16[0..3], 8:ptr[0x10]:{0*4/4:nptr[0x100]:{*bytes, 0x1c:ptr[0x290]:layout=sound_005f9eb8, 0x54:u16{=0xffff,0,1,7}, 0x8d:u8{=0,1,1}}}, 0xc:ptr[8]:bytes}}}, i32{=0,1,2,3,4,0x10001,0x20003}, i32, i32, i32, i32, i32, i32) -> i32")
