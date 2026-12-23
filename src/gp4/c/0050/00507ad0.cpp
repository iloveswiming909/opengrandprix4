#include <gp4/gp4.h>

typedef void* (__stdcall* GlobalFree_t)(void* mem);
typedef void* (__stdcall* GlobalAlloc_t)(uint32_t flags, uint32_t bytes);

// If the selected printer's name differs from the one last set up, frees the old DEVMODE and builds a
// new one (OpenPrinterA, DocumentPropertiesA twice, ClosePrinter through the import thunks).
// Callers read ecx/edx.
// FUNCTION: GP4 0x00507ad0
void __cdecl FUN_00507ad0(gp4::Regs* r) {
    gp4::Regs c = *r;
    gp4::call_regs(0x005448eb, c);
    const uint8_t* name = reinterpret_cast<const uint8_t*>(c.eax);
    r->ecx = c.ecx;
    r->edx = c.edx;
    if (name == nullptr) return;
    const uint8_t* previous = GP4_GLOBAL(const uint8_t*, 0x00b1bf8c);
    if (previous == nullptr) return;

    uint8_t ch;
    bool differs = false;
    for (;;) {
        ch = *previous;
        if (ch != *name) {
            differs = true;
            break;
        }
        if (ch == 0) break;
        ++previous;
        ++name;
    }
    c.ecx = (c.ecx & ~0xffu) | ch;
    c.edx = (c.edx & ~0xffu) | ch;
    r->ecx = c.ecx;
    r->edx = c.edx;
    if (!differs) return;

    void* devmode = GP4_GLOBAL(void*, 0x00b1bfac);
    if (devmode != nullptr) {
        GP4_IAT(GlobalFree_t, 0x005f0244)(devmode);
        GP4_GLOBAL(void*, 0x00b1bfac) = nullptr;
        c.ecx = 0;
        c.edx = 0;
    }
    gp4::call_regs(0x005448eb, c);
    r->ecx = c.ecx;
    r->edx = c.edx;
    const uint32_t printer = c.eax;
    if (printer == 0) return;

    const uint32_t openArgs[3] = { printer, 0x00b1bfa8, 0 };
    gp4::call_regs_stdcall(0x005a4996, c, openArgs);
    r->ecx = c.ecx;
    r->edx = c.edx;
    if (c.eax == 0) return;

    const uint32_t sizeArgs[6] = { GP4_GLOBAL(uint32_t, 0x00b1c7f0), GP4_GLOBAL(uint32_t, 0x00b1bfa8),
                                   printer, 0, 0, 0 };
    gp4::call_regs_stdcall(0x005a4990, c, sizeArgs);
    GP4_GLOBAL(uint32_t, 0x00b1bf44) = c.eax;
    void* block = GP4_IAT(GlobalAlloc_t, 0x005f0248)(0, c.eax + 0x200);
    GP4_GLOBAL(void*, 0x00b1bfac) = block;
    c.ecx = 0;
    c.edx = 0;
    if (block != nullptr) {
        const uint32_t fillArgs[6] = { GP4_GLOBAL(uint32_t, 0x00b1c7f0), GP4_GLOBAL(uint32_t, 0x00b1bfa8),
                                       printer, reinterpret_cast<uint32_t>(block),
                                       reinterpret_cast<uint32_t>(block), 2 };
        gp4::call_regs_stdcall(0x005a4990, c, fillArgs);
        GP4_GLOBAL(uint32_t, 0x00b1bf8c) = printer;
    }
    const uint32_t closeArgs[1] = { GP4_GLOBAL(uint32_t, 0x00b1bfa8) };
    gp4::call_regs_stdcall(0x005a498a, c, closeArgs);
    r->ecx = c.ecx;
    r->edx = c.edx;
}
GP4_IMPL(0x00507ad0, FUN_00507ad0, "regs(ecx:u32, edx:u32) -> (ecx, edx); globals=layout=lang_005448eb; gfields={0x0083157c:u32{=0,1}, 0x007ab538:u32{=0,1,2,3}, 0x00838766*4/4:ptr[0x20]:{0:u32{=0x20345047}, 4:u32{=0x6e697250}, 8:u32{=0x20726574}, 0xc:u8{=0x30,0x31}}, 0x00b1bf8c:nptr[0x20]:{0:u32{=0x20345047}, 4:u32{=0x6e697250}, 8:u32{=0x20726574}, 0xc:u8{=0x30,0x31}}, 0x00b1bfac:nptr[0x10]:bytes}")
