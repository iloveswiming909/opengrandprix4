#include <gp4/gp4.h>
#include <gp4/flags.h>

// When the object pointer at 0x00b2dd0c is set, forwards the eight stack arguments unchanged to
// 0x005b7ac0 (thiscall on that object) and leaves its eax; otherwise leaves the caller's eax.
// FUNCTION: GP4 0x005b4670
void __cdecl FUN_005b4670(gp4::Regs* r, int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3,
                          int32_t arg4, int32_t arg5, int32_t arg6, int32_t arg7) {
    void* object = GP4_GLOBAL(void*, 0x00b2dd0c);
    r->ecx = (uint32_t)(uintptr_t)object;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(r->ecx));
    if (object != nullptr) {
        gp4::Regs c = *r;
        const uint32_t args[8] = {(uint32_t)arg0, (uint32_t)arg1, (uint32_t)arg2, (uint32_t)arg3,
                                  (uint32_t)arg4, (uint32_t)arg5, (uint32_t)arg6, (uint32_t)arg7};
        gp4::call_regs_stdcall(0x005b7ac0, c, args);
        r->eax = c.eax;
        r->ecx = c.ecx;
        r->edx = c.edx;
        r->eflags = c.eflags;
    }
}
GP4_IMPL(0x005b4670, FUN_005b4670, "regs(eax:u32, arg0:f32[-1000..1000], arg1:f32[-1000..1000], arg2:i32, arg3:i32, arg4:i32, arg5:i32, arg6:i32, arg7:ptr[0x40]:u8{=0x41,0x42,0x20,0}) -> (eax); pop=0; gfields={0x00b2dd0c:nptr[0x2800]:bytes}")
