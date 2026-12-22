#include <gp4/gp4.h>
#include <gp4/flags.h>

#pragma pack(push, 1)
// Error/report record at 0x00829384: this wrapper supplies the file status value
// at +0x10 and the file record's +0x34 value at +0x0c before running 0x0053c8c8.
struct ErrorReport_00829384 {
    uint8_t  Unknown00[0x0c];
    uint32_t Value0c;
    uint32_t Status10;
};
#pragma pack(pop)

static inline ErrorReport_00829384* ErrorReport() {
    return reinterpret_cast<ErrorReport_00829384*>(static_cast<uintptr_t>(0x00829384u));
}

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00535ccf
void __cdecl File_ReadWithErrorBox_CF(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    gp4::call_regs(0x00535d14, c);   // FileRecord_Load
    if ((c.eflags & gp4::flags::CF) == 0u) {
        *r = c;
        return;
    }

    GP4_GLOBAL(uint32_t, 0x0081ea40) = GP4_GLOBAL(uint32_t, 0x0081ea40) + 1u;

    const uint32_t record = GP4_GLOBAL(uint32_t, 0x00826d11);
    ErrorReport_00829384* const report = ErrorReport();
    report->Value0c = GP4_FIELD(uint32_t, record, 0x34);

    const uint32_t status = GP4_GLOBAL(uint8_t, 0x00824566);
    c.eax = status;
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(status, 0x1au));
    if (status == 0x1au) {
        c.eax = 0x0b22u;             // mov: the cmp flags above reach the callee
    } else {
        c.eax = status + 0x2e6u;
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::add32(status, 0x2e6u));
    }
    report->Status10 = c.eax;
    c.esi = 0x00829384u;
    gp4::call_regs(0x0053c8c8, c);

    const uint32_t before = GP4_GLOBAL(uint32_t, 0x0081ea40);
    GP4_GLOBAL(uint32_t, 0x0081ea40) = before - 1u;
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::dec32(before, c.eflags));
    c.eflags |= gp4::flags::CF;
    *r = c;
}
GP4_IMPL(0x00535ccf, File_ReadWithErrorBox_CF, "regs() -> (eax, ecx, edx, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=pool_005389b9+surfcopy_00549d55+case_0054fd4d+anim_0052822a+slots_005388ed+cells_00527eae+slot8_005388ba+frame_0082fd70; gfields={0x00826d11:ptr[0x60]:{0*12/1:u8{=0x61,0x62,0x63,0x64,0x65,0x6e,0x73,0x74,0x2e,0x30,0x39,0,0x5c},0x38:ptr[0x40]:bytes,0x44:i32{=0},0x48:i32{=0,1,2,4,0x10,0x20},0x4c:u32{0x40000,0},0x53:u8{=0},0x54:u8{=0,0,0xff}},0x0081ea28:u32{=0,0x1234},0x0081ea2c:u8{=0,0xff},0x00829276:u8{=0,0xff},0x0082927c:u32{=0,0x40},0x00826d25:u32{=0xabadfeed,0,1},0x00826d29:u8{=0,0x80,0x82,0x8d,0x90,0x91,0x92,0x02,0x0d,0x10,0x11,0x12,0x41,0xff},0x00829272:u16{=0,0xffff,0x1234},0x00829274:u16{=0,0xffff,0x5678},0x007c2bfc:u8{=0x6a,0x20},0x007c2bfd:u8{=0x61,0x20},0x007c2bfe:u8{=0x63,0x20},0x007c2bff:u8{=0x71,0x20},0x007c2c00:u8{=0x75,0x20},0x007c2c05*43/1:u8,0x0082fcc0:u32{=0,1,0xffffffff},0x0082fcc8:u32[0..7],0x0082fccc:u32[0..7],0x00835846*8/4:ptr[0x40]:u8{=0,0,0,0x11,0x20,0x41,0xff},0x00829384*8/4:u32{=0},0x00829388:u32{=0xffffffff,0,1},0x00a562e9:u8{=1},0x00b2cefc:u32{=0,1},0x00b2cf04:u32{=0,0x1234}}; emu=skip:win32 PeekMessageA")
