#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004be5c0 {
    uint8_t Unknown00[0x1b1c];
    void* Ptr1b1c;
    void* Ptr1b20;
    void* Ptr1b24;
    void* Ptr1b28;
    void* Ptr1b2c;
    void* Ptr1b30;
    void* Ptr1b34;
    void* Ptr1b38;
};
#pragma pack(pop)

// Destructor body (SEH try-levels 7..-1): releases the handle set through 0x004bea10, then frees
// the eight heap pointers held at +0x1b38 down to +0x1b1c through 0x00481710. The SEH epilogue
// leaves ecx holding the saved chain head (gp4::seh_head()); eax, edx and the flags are the last
// callee's leftovers.
// FUNCTION: GP4 0x004be5c0
void __cdecl FUN_004be5c0(gp4::Regs* r) {
    const uint32_t seh = gp4::seh_head();
    Unknown_004be5c0* self = reinterpret_cast<Unknown_004be5c0*>(r->ecx);
    gp4::thiscall_<0x004bea10, void>(self);
    gp4::thiscall_<0x00481710, void>(&self->Ptr1b38);
    gp4::thiscall_<0x00481710, void>(&self->Ptr1b34);
    gp4::thiscall_<0x00481710, void>(&self->Ptr1b30);
    gp4::thiscall_<0x00481710, void>(&self->Ptr1b2c);
    gp4::thiscall_<0x00481710, void>(&self->Ptr1b28);
    gp4::thiscall_<0x00481710, void>(&self->Ptr1b24);
    gp4::thiscall_<0x00481710, void>(&self->Ptr1b20);
    gp4::Regs last = {};
    last.ecx = reinterpret_cast<uint32_t>(&self->Ptr1b1c);
    gp4::call_regs(0x00481710, last);
    r->eax = last.eax;
    r->ecx = seh;
    r->edx = last.edx;
    r->eflags = last.eflags;
}
GP4_IMPL(0x004be5c0, FUN_004be5c0, "regs(ecx:ptr[0x1b40]:{*bytes, 0:ptr[0x10]:{4:ptr[0xba0]:{0xb80:u32{=0,1,2,3}, 0xb84:u32[0..3], 0xb90:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}}, 0xb94:ptr[0x40]:{8:u32{=0,0x00a58b88}, 0x14:u32{=0,0x00a58b88}, 0x20:u32{=0,0x00a58b88}}, 0x24:ptr[0xa0]:{0*2/0x4c:u32{=0,1,2}, 4*2/0x4c:nptr[0x10]:bytes, 0x38*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x40*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x44*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}}}}, 0x30:i32{=-1,0,1}, 0x34:i32{=-1,0,1}, 0x38:i32{=-1,0,1}, 0x50:i32{=-1,0,1}, 0x54:i32{=-1,0,1}, 0x58:i32{=-1,0,1}, 0x3c:u32{=0x00a80100,0x00a80200,0x00a80400,0}, 0x40:u32{=0x00a80100,0x00a80200,0x00a80400,0}, 0x5c:u32{=0x00a80100,0x00a80200,0x00a80400,0}, 0x60:u32{=0,0x00a58b88}}) -> (eax, ecx, edx, cf, pf, af, zf, sf, of); gfields={0x00a80000*0x500/1:u8, 0x00a80100:u32{=0x00a80300}, 0x00a80200:u32{=0x00a80300}, 0x00a80308:u32{=0x0046b3c0}, 0x00a58b88:ptr[0x40]:{8:u32{=0x0046b3c0}}}")
