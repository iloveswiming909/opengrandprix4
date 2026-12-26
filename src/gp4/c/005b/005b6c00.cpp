#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005b6c00 {
    uint8_t Unknown00[0x640];
    int32_t Value640;
    int32_t Value644;
    uint8_t Flag648;
    uint8_t Unknown649[0x26c5 - 0x649];
    uint8_t Value26c5;
};
struct Unknown_005b6c00_Screen {
    uint8_t Unknown00[0x10];
    int32_t Type10;
    uint8_t Unknown14[0x4c - 0x14];
    int32_t Value4c;
    int32_t Value50;
};
#pragma pack(pop)

// Clears the +0x648 flag via 0x005b6f80/0x005bb350 when set, stores the low byte of the
// third argument at +0x26c5, then records the screen selected by the first argument
// (table 0x00b35afc) at +0x640/+0x644, or hands off to 0x005b6ee0 for type-2 screens
// (pinned out of the spec below: that callee's chain has no short path).
// Callers read eax/ecx/edx after the call, so this is a regs routine threading the
// live registers through every callee and exit path.
// FUNCTION: GP4 0x005b6c00
void __cdecl FUN_005b6c00(gp4::Regs* r, int32_t arg0, int32_t arg1, int32_t arg2) {
    (void)arg1;
    Unknown_005b6c00* self = reinterpret_cast<Unknown_005b6c00*>(r->ecx);
    uint32_t curEax = r->eax;
    uint32_t curEcx = r->ecx;
    uint32_t curEdx = r->edx;
    if (self->Flag648 != 0) {
        gp4::Regs c{};
        c.eax = curEax;
        c.ecx = curEcx;
        c.edx = curEdx;
        gp4::call_regs(0x005b6f80, c);
        curEax = c.eax;
        curEcx = c.ecx;
        curEdx = c.edx;
        self->Flag648 = 0;
        curEcx = 0x00b36aa0u;
        c.eax = curEax;
        c.ecx = curEcx;
        c.edx = curEdx;
        gp4::call_regs(0x005bb350, c);
        curEax = c.eax;
        curEcx = c.ecx;
        curEdx = c.edx;
    }
    curEax = (curEax & 0xffffff00u) | (uint32_t)(uint8_t)arg2;
    self->Value26c5 = (uint8_t)arg2;
    const uint32_t screen = GP4_ARRAY(uint32_t, 0x00b35afc)[arg0];
    curEax = screen;
    if (screen == 0) {
        goto finish;
    }
    {
        Unknown_005b6c00_Screen* scr =
            reinterpret_cast<Unknown_005b6c00_Screen*>(uintptr_t(screen));
        if (scr->Type10 == 2) {
            gp4::Regs c{};
            c.eax = curEax;
            c.ecx = (uint32_t)(uintptr_t)self;
            c.edx = curEdx;
            const uint32_t args[4] = {(uint32_t)arg0, 0u, 0u, 0u};
            gp4::call_regs_stdcall(0x005b6ee0, c, args);
            curEax = c.eax;
            curEcx = c.ecx;
            curEdx = c.edx;
            self->Flag648 = 1;
            goto finish;
        }
        curEcx = (uint32_t)scr->Value50;
        curEdx = GP4_GLOBAL(uint32_t, 0x009ed5b4);
        if (curEcx != 0 && curEdx == 4) {
            self->Value640 = (int32_t)curEcx;
            self->Value644 = (int32_t)curEdx;
            goto finish;
        }
        curEax = (uint32_t)scr->Value4c;
        if (curEax != 0 && curEdx == 2) {
            self->Value640 = (int32_t)curEax;
            self->Value644 = (int32_t)curEdx;
            goto finish;
        }
        self->Value640 = arg0;
        self->Value644 = 1;
    }
finish:
    r->eax = curEax;
    r->ecx = curEcx;
    r->edx = curEdx;
}
GP4_IMPL(0x005b6c00, FUN_005b6c00, "regs(eax:u32, ecx:ptr[0x26c6]:{0x640:i32[0..3], 0x644:i32[0..3], 0x648:u8{=0,1}, 0x26c5:u8{=0,1}}, edx:u32, arg0:i32{=0,1,2}, arg1:i32, arg2:i32) -> (eax, ecx, edx); pop=12; gfields={0x00b35afc*3/4:nptr[0x54]:{0x10:i32{=0,1}, 0x4c:i32{=0,1,2}, 0x50:i32{=0,1,2}}, 0x009ed5b4:u32{=0,2,4}, 0x00b36aa4:nptr[0x40]:{0xc:nptr[0x40]:bytes}}")
