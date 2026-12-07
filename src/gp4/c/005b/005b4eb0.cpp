#include <gp4/gp4.h>
#include <gp4/flags.h>

// When the object pointer at 0x00b2dd0c is set, calls the stdcall routine 0x005b6b40 with the argument
// (eax holds the argument as the original loads it); otherwise eax is the caller's. ecx is the pointer.
// FUNCTION: GP4 0x005b4eb0
void __cdecl FUN_005b4eb0(gp4::Regs* r, int32_t arg0) {
    void* object = GP4_GLOBAL(void*, 0x00b2dd0c);
    r->ecx = (uint32_t)(uintptr_t)object;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(r->ecx));
    if (object != nullptr) {
        gp4::Regs c = *r;
        c.eax = (uint32_t)arg0;
        const uint32_t args[1] = {(uint32_t)arg0};
        gp4::call_regs_stdcall(0x005b6b40, c, args);
        r->eax = c.eax;
        r->ecx = c.ecx;
        r->edx = c.edx;
        r->eflags = c.eflags;
    }
}
GP4_IMPL(0x005b4eb0, FUN_005b4eb0, "regs(eax:u32, arg0:i32{=0,1,2,3,0x10001,0x20002,0x10003}) -> (eax); gfields={0x00b2dd0c:nptr[0x58]:bytes, 0x00b3d52c*4/4:ptr[0x200]:{0:u32{=0x005fa138}, 0x2c:i32{=0,1}, 0x30:i32{=0,3,4}, 0x3c:i32{=0,1}, 0x40:i32{=0,1}, 0x44:i32{=0,1}, 0x4c:i32{=0,1,5,6}}, 0x00b35afc*2/4:ptr[0x40]:{0x1c:nptr[0x200]:{0:u32{=0x005fa138}, 0x2c:i32{=0,1}, 0x30:i32{=0,3,4}, 0x3c:i32{=0,1}, 0x40:i32{=0,1}, 0x44:i32{=0,1}, 0x4c:i32{=0,1,5,6}}}}")
