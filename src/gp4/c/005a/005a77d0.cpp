#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005a77d0 { uint32_t Unknown00; void* Manager04; };
#pragma pack(pop)

typedef uint64_t(__fastcall* Run_t)(void* self, uint32_t edx, int32_t a, int32_t b);

// Looks entry `index` up in the manager at +4 (0x005b1b70), updates it (0x005ab0d0) and runs
// 0x005b1bc0. Returns 0x1b59 without a manager, 7000 when the entry is missing. edx (read by
// callers) is what the last call leaves, carried as the high half of a 64-bit return.
// FUNCTION: GP4 0x005a77d0
uint64_t __fastcall FUN_005a77d0(Unknown_005a77d0* self, uint32_t edx, int32_t index, int32_t arg) {
    if (self->Manager04 == nullptr) {
        return (static_cast<uint64_t>(edx) << 32) | 0x1b59;
    }
    gp4::Regs lookup = {};
    lookup.ecx = reinterpret_cast<uint32_t>(self->Manager04);
    lookup.edx = edx;
    const uint32_t a1[1] = {static_cast<uint32_t>(index)};
    gp4::call_regs_stdcall(0x005b1b70, lookup, a1);
    if (lookup.eax == 0) {
        return (static_cast<uint64_t>(lookup.edx) << 32) | 7000;
    }
    gp4::Regs upd = lookup;
    upd.ecx = lookup.eax;
    const uint32_t a2[1] = {static_cast<uint32_t>(arg)};
    gp4::call_regs_stdcall(0x005ab0d0, upd, a2);
    gp4::Regs run = upd;
    run.ecx = reinterpret_cast<uint32_t>(self->Manager04);
    const uint32_t a3[2] = {static_cast<uint32_t>(index), static_cast<uint32_t>(arg)};
    gp4::call_regs_stdcall(0x005b1bc0, run, a3);
    return (static_cast<uint64_t>(run.edx) << 32) | run.eax;
}
GP4_IMPL(0x005a77d0, FUN_005a77d0, "fastcall(ptr[0x10]:{4:nptr[0x20]:{8:ptr[0x20]:{0:u32{=0x005f9a10}, 6:u16[0..3], 8:ptr[0x10]:{0*4/4:nptr[0x100]:{0x1c:ptr[656]:layout=sound_005f9eb8, 0x3b:u8{=0}, 0x54:u16{=0xffff,0,1,2}, 0x56:u8{=0,1,2}}}, 0xc:ptr[8]:bytes}}}, u32, u32{=0,1,2,3,4,0x10001,0xffff0003}, u32{=0,1,2,0x101}) -> i64")
