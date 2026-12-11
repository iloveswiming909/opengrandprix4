#include <gp4/gp4.h>

// FUNCTION: GP4 0x005052e0
void __cdecl D3D_DestroyD3DObject(gp4::Regs* r) {
    typedef int (__stdcall *ReleaseFn)(void*);
    typedef int (__stdcall *OutFn)(const char*);
    uint32_t eax = 0;
    if (GP4_GLOBAL(void*, 0x00a6c100) != nullptr) {
        void* obj = GP4_GLOBAL(void*, 0x00a6c100);
        int refs = (*(ReleaseFn**)obj)[2](obj);
        if (refs != 0) {
            char buf[200];
            gp4::cdecl_<0x005db088, int>((int)buf, (int)GP4_ARRAY(const char, 0x0066c1a8), refs);
            GP4_IAT(OutFn, 0x5f0290)(buf);
            do {
                obj = GP4_GLOBAL(void*, 0x00a6c100);
                refs = (*(ReleaseFn**)obj)[2](obj);
            } while (refs != 0);
            GP4_GLOBAL(int, 0x00a6c100) = refs;
            r->eax = refs; r->ecx = 0; r->edx = 0;
            return;
        }
        GP4_IAT(OutFn, 0x5f0290)(GP4_ARRAY(const char, 0x0066c18c));
        eax = refs;
        GP4_GLOBAL(int, 0x00a6c100) = 0; r->ecx = 0; r->edx = 0;
    }
    r->eax = eax;
}
GP4_IMPL(0x005052e0, D3D_DestroyD3DObject, "regs(eax:u32, ecx:u32, edx:u32) -> (eax, ecx, edx); pop=0; gfields={0x00a6c100:nptr[16]:com=IDirect3D8}; comfail=off")
