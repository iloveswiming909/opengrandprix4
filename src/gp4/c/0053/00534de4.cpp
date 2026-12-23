#include <gp4/gp4.h>
#include <gp4/flags.h>

// Writes a script string into the buffer at edi.
static __forceinline void put3(gp4::Regs& c, uint8_t b0, uint8_t b1, uint8_t b2) {
    uint8_t* p = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(c.edi));
    p[0] = b0;
    p[1] = b1;
    p[2] = b2;
    c.edi += 3u;
}

// Builds the calibration summary of the device whose index is at [ebx+4]: for each of the six axes
// present in the required-axis mask, its name, Min, Centre and Max, as one text script per axis in the
// scratch buffer 0x00823200 (the script pointers go to 0x0082821c).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp) (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x00534de4
void __cdecl JoyCal_BuildAxisSummaryText_EBX(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    gp4::call_regs(0x0053414a, c);

    c.esi = GP4_FIELD(uint32_t, c.ebx, 4) == 0u ? 0x3e0u : 0x3ebu;
    c.eax = 0u;
    gp4::call_regs(0x00534123, c);
    c.esi = 0x175u;
    c.eax = 1u;
    gp4::call_regs(0x00534123, c);

    c.esi = 0xa18u;
    c.ecx = 0u;
    c.edi = 0x00823200u;
    c.edx = 0x0082821cu;
    do {
        const uint32_t savedEbx = c.ebx;
        const uint32_t savedEcx = c.ecx;
        const uint32_t savedEdx = c.edx;
        const uint32_t savedEsi = c.esi;

        GP4_FIELD(uint32_t, c.edx, 0) = c.edi;
        put3(c, 0x13, 0, 0xb8);
        gp4::call_regs(0x0054d798, c);

        c.edx = 1u;
        if (GP4_FIELD(uint32_t, c.ebx, 4) == 1u) {
            c.edx <<= 6;
        }
        c.edx <<= (c.ecx & 31u);
        if ((GP4_GLOBAL(uint32_t, 0x00828164) & c.edx) != 0u) {
            put3(c, 0x13, 1, 0);
            c.esi = 0xa1eu;
            gp4::call_regs(0x0054d798, c);

            put3(c, 0xe, 1, 8);
            c.eax = (GP4_FIELD(uint32_t, c.ebx, 4) * 6u + c.ecx) * 16u + 0x007ab02cu;
            c.edx = c.eax;
            c.eax = GP4_FIELD(uint32_t, c.edx, 4);
            c.ebx = (c.ebx & 0xffff0000u) | 0x6016u;
            c.ecx = (c.ecx & 0xffffff00u) | 6u;
            gp4::call_regs(0x0054dad5, c);

            put3(c, 0x13, 1, 0x90);
            c.esi = 0xa1fu;
            gp4::call_regs(0x0054d798, c);

            put3(c, 0xe, 1, 0x98);
            c.eax = GP4_FIELD(uint32_t, c.edx, 8);
            c.ebx = (c.ebx & 0xffff0000u) | 0x6016u;
            c.ecx = (c.ecx & 0xffffff00u) | 6u;
            gp4::call_regs(0x0054dad5, c);

            put3(c, 0x13, 2, 0x20);
            c.esi = 0xa20u;
            gp4::call_regs(0x0054d798, c);

            put3(c, 0xe, 2, 0x28);
            c.eax = GP4_FIELD(uint32_t, c.edx, 0xc);
            c.ebx = (c.ebx & 0xffff0000u) | 0x6016u;
            c.ecx = (c.ecx & 0xffffff00u) | 6u;
            gp4::call_regs(0x0054dad5, c);
        }
        GP4_FIELD(uint8_t, c.edi, 0) = 0;
        c.edi += 1u;

        c.esi = savedEsi + 1u;
        c.edx = savedEdx + 4u;
        c.ecx = savedEcx + 1u;
        c.ebx = savedEbx;
    } while (c.ecx != 6u);

    c.eax = 0x8000u;
    c.esi = 0x00852837u;
    gp4::call_regs(0x0053e612, c);

    r->eax = c.eax;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->esi = c.esi;
    r->edi = c.edi;
    r->eflags = gp4::flags::merge(r->eflags, c.eflags);
}
GP4_IMPL(0x00534de4, JoyCal_BuildAxisSummaryText_EBX, "regs(ebx:u32{=0x82870b,0x828b7b}) -> (eax, ecx, edx, esi, edi, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=tab_00835846+script_00534de4+mask_00828164+head_00852837+rows_007ab02c")
