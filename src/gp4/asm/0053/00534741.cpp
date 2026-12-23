#include <gp4/gp4.h>
#include <gp4/flags.h>

// Writes three label/number rows into the text buffer at edi (control codes 0x13/0x0e set the
// position), ending with a NUL. The numbers are the dword at 0x007ab038, edx and ebp.
// FUNCTION: GP4 0x00534741
void __cdecl FUN_00534741(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic8((c.eax ^ 0xb0u) & 0xffu));
    c.eax = GP4_GLOBAL(uint32_t, 0x007ab038);
    uint8_t* p = reinterpret_cast<uint8_t*>(c.edi);
    p[0] = 0x13;
    p[1] = 0;
    p[2] = 0xf0;
    c.edi += 3;
    c.esi = 0x179;
    gp4::call_regs(0x0054d798, c);
    p = reinterpret_cast<uint8_t*>(c.edi);
    p[0] = 0xe;
    p[1] = 0;
    p[2] = 0xf4;
    c.edi += 3;
    c.ebx = (c.ebx & 0xffff0000u) | 0x6016u;
    c.ecx = (c.ecx & 0xffffff00u) | 6u;
    gp4::call_regs(0x0054dad5, c);
    p = reinterpret_cast<uint8_t*>(c.edi);
    p[0] = 0x13;
    p[1] = 1;
    p[2] = 0x90;
    c.edi += 3;
    c.esi = 0x17a;
    gp4::call_regs(0x0054d798, c);
    p = reinterpret_cast<uint8_t*>(c.edi);
    p[0] = 0xe;
    p[1] = 1;
    p[2] = 0x94;
    c.edi += 3;
    c.eax = c.edx;
    c.ebx = (c.ebx & 0xffff0000u) | 0x6016u;
    c.ecx = (c.ecx & 0xffffff00u) | 6u;
    gp4::call_regs(0x0054dad5, c);
    p = reinterpret_cast<uint8_t*>(c.edi);
    p[0] = 0x13;
    p[1] = 2;
    p[2] = 0x30;
    c.edi += 3;
    c.esi = 0x17b;
    gp4::call_regs(0x0054d798, c);
    p = reinterpret_cast<uint8_t*>(c.edi);
    p[0] = 0xe;
    p[1] = 2;
    p[2] = 0x34;
    c.edi += 3;
    c.eax = c.ebp;
    c.ebx = (c.ebx & 0xffff0000u) | 0x6016u;
    c.ecx = (c.ecx & 0xffffff00u) | 6u;
    gp4::call_regs(0x0054dad5, c);
    *reinterpret_cast<uint8_t*>(c.edi) = 0;
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::inc32(c.edi, c.eflags));
    c.edi += 1;
    *r = c;
}
GP4_IMPL(0x00534741, FUN_00534741, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32{0,1,9,10,99,12345,0x7fffffff,0xffffffff}, esi:u32, edi:ptr[0x200]:bytes, ebp:u32{0,1,9,10,99,12345,0x80000000,0xffffffff}) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=script_0054d798; gfields={0x00835e2a:ptr[0x40]:u8{=0,1,2,3,5,6,7,8,9,0xa,0xb,0xc,0xd,0xe,0xf,0x10,0x11,0x12,0x13,0x14,0x20,0x41,0x7f,0x80,0xff}, 0x00835e2e:ptr[0x40]:u8{=0,1,2,3,5,6,7,8,9,0xa,0xb,0xc,0xd,0xe,0xf,0x10,0x11,0x12,0x13,0x14,0x20,0x41,0x7f,0x80,0xff}, 0x00835e32:ptr[0x40]:u8{=0,1,2,3,5,6,7,8,9,0xa,0xb,0xc,0xd,0xe,0xf,0x10,0x11,0x12,0x13,0x14,0x20,0x41,0x7f,0x80,0xff}, 0x007ab038:u32{0,1,9,10,99,12345,0x7fffffff,0xffffffff}}")
