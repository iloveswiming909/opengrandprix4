#include <gp4/gp4.h>
#include <gp4/flags.h>

// Regs form: the original ends with `jmp 0x005a9e80` (sets [ecx+0xe8] = 1 and keeps every register), so
// its callers see eax, edx and the flags left by this body: eax = the last value tested, edx = the
// incoming edx (or whatever 0x004ce2e0 / 0x005a7460 / 0x00509f00 left there, or the list pointer after
// the loop runs out), flags = those of the last test/compare (or of 0x00509f00).
// FUNCTION: GP4 0x004d6b60
void __cdecl FUN_004d6b60(gp4::Regs* r) {
    uint8_t* self = (uint8_t*)r->ecx;
    uint8_t* a = GP4_FIELD(uint8_t*, self, 0x224);
    if (a != nullptr) {
        uint8_t* b = GP4_FIELD(uint8_t*, a, 0x6c);
        if (b != nullptr) {
            r->ecx = (uint32_t)(uintptr_t)b;
            gp4::call_regs(0x004ce2e0, *r);
        }
    }
    uint8_t* list = GP4_FIELD(uint8_t*, self, 0x248);
    uint32_t flags;
    if (list == nullptr) {
        r->eax = 0;
        flags = gp4::flags::logic32(0);
    } else {
        uint32_t i = 0;
        uint16_t count = GP4_FIELD(uint16_t, list, 4);
        flags = gp4::flags::sub16(count, 0);
        r->eax = (uint32_t)(uintptr_t)list;
        if (count != 0) {
            for (;;) {
                gp4::thiscall_<0x005a78d0, int>(GP4_FIELD(uint8_t*, GP4_FIELD(uint8_t*, self, 0x238), 8), (int)i);
                r->ecx = (uint32_t)(uintptr_t)GP4_FIELD(uint8_t*, GP4_FIELD(uint8_t*, self, 0x238), 8);
                { const uint32_t args[2] = {i, 10000u}; gp4::call_regs_stdcall(0x005a7460, *r, args); }
                if (r->eax != 0) {
                    gp4::call_regs(0x00509f00, *r);
                    flags = r->eflags;
                    break;
                }
                uint8_t* l = GP4_FIELD(uint8_t*, self, 0x248);
                r->edx = (uint32_t)(uintptr_t)l;
                i++;
                flags = gp4::flags::sub16(i, GP4_FIELD(uint16_t, l, 4));
                if (!((uint16_t)i < GP4_FIELD(uint16_t, l, 4))) break;
            }
        }
    }
    r->eflags = gp4::flags::merge(r->eflags, flags);
    r->ecx = (uint32_t)(uintptr_t)GP4_FIELD(uint8_t*, self, 0x238);
    gp4::call_regs(0x005a9e80, *r);
}
GP4_IMPL(0x004d6b60, FUN_004d6b60, "regs(ecx:ptr[0x260]:{0x224:nptr[0x80]:{0x6c:nptr[0x3e0]:{0x58:nptr[0x80]:{0x74:nptr[0x240]:{0x238:ptr[0x100]:{0:ptr[0x100]:{0xd8:u32{=0x005a85e0}}}}}, 0x3c8:u32, 0x3cc:u8{0,1,2}}}, 0x238:ptr[0x10]:{8:ptr[0x10]:{4:nptr[0x20]:{8:ptr[0x20]:{0:u32{=0x005f9a10}, 6:u16[0..3], 8:ptr[0x10]:{0*4/4:nptr[0xb0]:{0x1c:nptr[0x2a0]:{0:u32{=0x005f9eb8}, 0x10:nptr[0x38]:{4:u32{=0,1}, 8:u32[0..4], 0x1c:u8[0..3], 0x20:ptr[0x40]:{0*4/0x10:ptr[0x14]:{0*4/5:u8, 2*4/5:u8{=0,1,2,3,255}, 3*4/5:u8{=0,1}}, 4*4/0x10:ptr[0x10]:{0*4/4:u8, 1*4/4:u8{=0,1,2,3,255}, 2*4/4:u8{=0,1}}, 8*4/0x10:ptr[4]:bytes}, 0x28:ptr[8]:u8{=0,1}, 0x2c:ptr[8]:u8{=0,1}}, 0x4c:u32{=0,1,2}, 0x190*4/1:u8{=0,1,2,3,255}, 0x25c:ptr[0x80]:{0*32/4:nptr[16]:com=IDirectSoundBuffer}}, 0x3b:u8{=0,1}, 0x54:u16[0..31], 0x56:u8{=0,1}, 0x72:u8{=0,1}, 0x76:u8{=0,1}, 0x8c:i8{=-1,0,1,2,3}, 0xa2:u16}}, 0xc:ptr[8]:bytes}}}}, 0x248:nptr[8]:{4:u16[0..3]}}, edx:u32) -> (eax, ecx, edx, cf, pf, af, zf, sf, of)")
