#include <gp4/gp4.h>
#include <gp4/flags.h>

// FUNCTION: GP4 0x0051cfa7
void __cdecl Pcx_LoadAndDecode8bit_ESI_EDX_EDI_CF(gp4::Regs* r) {
    const uint32_t in_eax = r->eax;
    const uint32_t in_ecx = r->ecx;
    const uint32_t in_edx = r->edx;
    const uint32_t in_ebx = r->ebx;
    const uint32_t in_ebp = r->ebp;
    const uint32_t in_esi = r->esi;
    const uint32_t in_edi = r->edi;

    gp4::Regs c = *r;
    c.eax = in_esi;
    c.edx = in_edx;
    c.esi = in_esi;
    gp4::call_regs(0x0051cf63, c); // File_LoadWholeFile_EAXname_EDXbuf_CF

    uint32_t flags = c.eflags;
    if ((flags & gp4::flags::CF) != 0) {
        r->eax = in_eax; r->ecx = in_ecx; r->edx = in_edx; r->ebx = in_ebx; r->ebp = in_ebp; r->esi = in_esi; r->edi = in_edi;
        r->eflags = (flags | gp4::flags::CF);
        return;
    }

    uint8_t* base = reinterpret_cast<uint8_t*>(in_edx);
    // cmp byte ptr [esi+0x41], 1
    flags = gp4::flags::merge(flags, gp4::flags::sub8(base[0x41], 1));
    if (base[0x41] != 1) {
        r->eax = in_eax; r->ecx = in_ecx; r->edx = in_edx; r->ebx = in_ebx; r->ebp = in_ebp; r->esi = in_esi; r->edi = in_edi;
        r->eflags = (flags | gp4::flags::CF);
        return;
    }

    const uint16_t xMin = *reinterpret_cast<uint16_t*>(base + 4);
    const uint16_t yMin = *reinterpret_cast<uint16_t*>(base + 6);
    const uint16_t xMax = *reinterpret_cast<uint16_t*>(base + 8);
    const uint16_t yMax = *reinterpret_cast<uint16_t*>(base + 10);
    const uint16_t bytesPerLine = *reinterpret_cast<uint16_t*>(base + 0x42);

    const uint16_t w1 = (uint16_t)(xMax - xMin);
    const uint16_t width16 = (uint16_t)(w1 + 1);
    const uint16_t h1 = (uint16_t)(yMax - yMin);
    const uint16_t height16 = (uint16_t)(h1 + 1);
    const uint32_t pixelCount = (uint32_t)width16 * (uint32_t)height16; // mul dx -> dx:ax

    uint8_t* src = base + 0x80;
    uint8_t* dst = reinterpret_cast<uint8_t*>(in_edi);
    uint8_t* lineEnd = dst + bytesPerLine;
    uint8_t* dstEnd = dst + pixelCount;

    for (;;) {
        const uint8_t b = *src;
        // mov al,[esi]; and al,0xC0; cmp al,0xC0
        const uint8_t al = (uint8_t)(b & 0xC0);
        flags = gp4::flags::merge(flags, gp4::flags::sub8(al, 0xC0));
        if (al == 0xC0) {
            // lodsb ; and eax,0x3f
            const uint32_t count = (uint32_t)(b & 0x3Fu);
            flags = gp4::flags::merge(flags, gp4::flags::logic32(count)); // and eax,0x3f
            if (count == 0) {
                r->eax = in_eax; r->ecx = in_ecx; r->edx = in_edx; r->ebx = in_ebx; r->ebp = in_ebp; r->esi = in_esi; r->edi = in_edi;
                r->eflags = (flags | gp4::flags::CF);
                return;
            }
            const uint8_t val = src[1];
            // rep stosb leaves ecx 0, edi advanced, esi advanced by 2 total
            for (uint32_t i = 0; i < count; ++i) {
                *dst++ = val;
            }
            src += 2;
            // flags after rep stosb are not well-defined here but next is cmp edi,edx which overwrites
        } else {
            *dst++ = b;
            src += 1;
        }

        // cmp edi, edx
        flags = gp4::flags::merge(flags, gp4::flags::sub32((uint32_t)(uintptr_t)dst, (uint32_t)(uintptr_t)lineEnd));
        if ((uintptr_t)dst < (uintptr_t)lineEnd) {
            continue;
        }
        // add edx, ebp
        lineEnd += bytesPerLine;
        flags = gp4::flags::merge(flags, gp4::flags::add32((uint32_t)((uintptr_t)lineEnd - (uintptr_t)bytesPerLine), (uint32_t)bytesPerLine));
        // cmp edi, ebx
        flags = gp4::flags::merge(flags, gp4::flags::sub32((uint32_t)(uintptr_t)dst, (uint32_t)(uintptr_t)dstEnd));
        if ((uintptr_t)dst < (uintptr_t)dstEnd) {
            continue;
        }
        break;
    }

    // lodsb ; cmp al,0x0c
    const uint8_t marker = *src++;
    flags = gp4::flags::merge(flags, gp4::flags::sub8(marker, 0x0C));
    if (marker != 0x0C) {
        r->eax = in_eax; r->ecx = in_ecx; r->edx = in_edx; r->ebx = in_ebx; r->ebp = in_ebp; r->esi = in_esi; r->edi = in_edi;
        r->eflags = (flags | gp4::flags::CF);
        return;
    }

    // mov ecx,0x300; add esi,ecx
    src += 0x300u;
    flags = gp4::flags::merge(flags, gp4::flags::add32((uint32_t)(uintptr_t)(src - 0x300u), 0x300u));

    const uint32_t fileSize = GP4_GLOBAL(uint32_t, 0x009e7d3c);
    uint8_t* expectedEnd = base + fileSize;
    // add edx, dword ptr [0x9e7d3c]
    const uint32_t edxVal = (uint32_t)(uintptr_t)base;
    const uint32_t edxAdded = edxVal + fileSize;
    flags = gp4::flags::merge(flags, gp4::flags::add32(edxVal, fileSize));
    // cmp esi, edx
    flags = gp4::flags::merge(flags, gp4::flags::sub32((uint32_t)(uintptr_t)src, edxAdded));
    if ((uintptr_t)src != (uintptr_t)expectedEnd) {
        r->eax = in_eax; r->ecx = in_ecx; r->edx = in_edx; r->ebx = in_ebx; r->ebp = in_ebp; r->esi = in_esi; r->edi = in_edi;
        r->eflags = (flags | gp4::flags::CF);
        return;
    }

    r->eax = in_eax; r->ecx = in_ecx; r->edx = in_edx; r->ebx = in_ebx; r->ebp = in_ebp; r->esi = in_esi; r->edi = in_edi;
    r->eflags = (flags & ~gp4::flags::CF);
}
GP4_IMPL(0x0051cfa7, Pcx_LoadAndDecode8bit_ESI_EDX_EDI_CF, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32{=0x00a10000}, esi:u32, edi:u32{=0x00a20000}, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x51cf63")
