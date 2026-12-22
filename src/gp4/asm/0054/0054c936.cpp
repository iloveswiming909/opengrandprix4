#include <gp4/gp4.h>

// Builds "ldata\<language>.str" at 0x008389fc, reads it through the seeded Win32 file API and
// rebuilds the text table; on any failure it closes the file and shows the built-in warning text.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054c936
void __cdecl Lang_LoadStrFileAndBuildTextTable(gp4::Regs* r) {
    gp4::Regs c = *r;
    const uint32_t saved_esi = c.esi;
    const uint32_t saved_edi = c.edi;
    const uint32_t saved_ebp = c.ebp;

    const char* src = GP4_ARRAY(const char, 0x008339b4);
    char* dst = GP4_ARRAY(char, 0x008389fc);
    while (*src != '\0') {
        *dst++ = *src++;
    }
    const char* ext = GP4_ARRAY(const char, 0x00838a16);
    for (int i = 0; i < 5; ++i) {
        *dst++ = *ext++;
    }
    c.esi = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(ext));
    c.edi = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(dst));
    c.ecx = 0;
    c.eax = 1;
    gp4::call_regs(0x005367b9, c);

    {
        const uint32_t args[7] = {
            static_cast<uint32_t>(reinterpret_cast<uintptr_t>(GP4_ARRAY(const char, 0x008389f6))),
            0x80000000u, 0u, 0u, 3u, 0x80u, 0u};
        gp4::call_regs_stdcall(0x005a48b8, c, args);
    }
    if (c.eax == 0xffffffffu) {
        goto error_path;
    }

    GP4_GLOBAL(uint32_t, 0x0081ea28) = c.eax;
    GP4_GLOBAL(uint8_t, 0x0081ea2c) = 0xff;
    gp4::call_regs(0x0053644d, c);
    if ((c.eflags & 1u) != 0u) {
        goto error_path;
    }

    const uint32_t size = c.eax;
    if (size != GP4_GLOBAL(uint32_t, 0x00838bc8)) {
        if (GP4_GLOBAL(uint32_t, 0x00838bc8) != 0u) {
            c.edx = GP4_GLOBAL(uint32_t, 0x00838bcc);
            c.eax = 0x75u;
            const uint32_t args[1] = { size };
            gp4::call_regs_cdecl(0x00531f9c, c, args);
            gp4::call_regs(0x0054cd69, c);
            c.eax = size;
        }
        GP4_GLOBAL(uint32_t, 0x00838bc8) = size;
        c.edx = size;
        c.eax = 0x74u;
        gp4::call_regs(0x00531f9c, c);
        GP4_GLOBAL(uint32_t, 0x00838bcc) = c.eax;
    }

    {
        const uint32_t args[5] = {
            GP4_GLOBAL(uint32_t, 0x0081ea28),
            GP4_GLOBAL(uint32_t, 0x00838bcc),
            GP4_GLOBAL(uint32_t, 0x00838bc8),
            static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&GP4_GLOBAL(uint32_t, 0x0081ea38))),
            0u};
        gp4::call_regs_stdcall(0x005a48f4, c, args);
    }
    if (c.eax != 1u) {
        goto error_path;
    }

    {
        const uint32_t args[1] = { GP4_GLOBAL(uint32_t, 0x0081ea28) };
        gp4::call_regs_stdcall(0x005a48ee, c, args);
    }
    GP4_GLOBAL(uint8_t, 0x0081ea2c) = 0;
    gp4::call_regs(0x0054cd93, c);
    goto done;

error_path:
    gp4::call_regs(0x0053646a, c);
    c.edi = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(GP4_ARRAY(char, 0x00822300)));
    c.esi = 2;
    gp4::call_regs(0x0054d798, c);
    c.esi = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(GP4_ARRAY(const char, 0x008389f6)));
    gp4::call_regs(0x0054d7c0, c);
    *reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(c.edi)) = 0x0d;
    c.edi += 1;
    c.esi = 3;
    gp4::call_regs(0x0054d798, c);
    c.esi = 1;
    gp4::call_regs(0x0054d1ad, c);
    c.edi = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(GP4_ARRAY(char, 0x00822300)));
    {
        const uint32_t args[2] = { c.edi, c.esi };
        gp4::call_regs_stdcall(0x0054c257, c, args);
    }
    r->eax = 0;
    r->ebx = c.ebx;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->esi = saved_esi;
    r->edi = saved_edi;
    r->ebp = saved_ebp;
    r->eflags = c.eflags;
    return;

done:
    r->eax = c.eax;
    r->ebx = c.ebx;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->esi = saved_esi;
    r->edi = saved_edi;
    r->ebp = saved_ebp;
    r->eflags = c.eflags;
}
GP4_IMPL(0x0054c936, Lang_LoadStrFileAndBuildTextTable,
         "regs() -> (eax, edx, cf, pf, af, zf, sf, of); globals=layout=script_0054d798; gfields={0x00838bc8:u32{=0x7fffffff}, 0x00838bcc:u32{=0}}")
