#include <gp4/gp4.h>

typedef void (__stdcall *OutputDebugStringA_t)(const char*);

// FUNCTION: GP4 0x00500e50
void __cdecl FUN_00500e50(gp4::Regs* r, int32_t keep) {
    gp4::Regs c = *r;
    c.ecx = GP4_GLOBAL(uint32_t, 0x00a539c0);
    gp4::call_regs(0x004ddbe0, c);
    c.eax = static_cast<uint32_t>(keep);
    if (keep == 0) {
        gp4::cdecl_<0x004521d0, void>();
        gp4::thiscall_<0x00451b20, void>(GP4_FIELD(void*, GP4_GLOBAL(void*, 0x00a4dc28), 4));
        gp4::thiscall_<0x00451bb0, void>(GP4_FIELD(void*, GP4_GLOBAL(void*, 0x00a4dc28), 4));
        gp4::thiscall_<0x00451c90, void>(GP4_FIELD(void*, GP4_GLOBAL(void*, 0x00a4dc28), 4));
        const OutputDebugStringA_t debug = GP4_IAT(OutputDebugStringA_t, 0x005f0290);
        debug(GP4_ARRAY(const char, 0x0066a578));
        debug(GP4_ARRAY(const char, 0x0066a548));
        gp4::call_regs(0x00495ee0, c);
    }
    GP4_GLOBAL(uint8_t, 0x00abc09c) = 0;
    r->eax = c.eax;
    r->ecx = c.ecx;
    r->edx = c.edx;
}
GP4_IMPL(0x00500e50, FUN_00500e50, "regs(edx:u32, arg0:i32{=0,1}) -> (eax, ecx, edx); pop=4; gfields={0x00a539c0:ptr[0x100]:{4:ptr[0x100]:bytes}, 0x00a4dc28:ptr[0x20]:{4:ptr[0xbb0]:{0xb80:u32{=0}}, 8:ptr[0x10]:{0:ptr[0x10]:{4:u32{=0x005a82b0}, 8:u32{=0x005a82b0}}}}}")
