#include <gp4/gp4.h>

struct Unknown_005b5110_Hook {
    virtual int Slot0(int flag) = 0;
};

// Releases the global object at 0x00b2e810 (virtual slot 0 with 1) when the first byte of the owner is set,
// then empties the resource cache 0x00b2e5b0 (0x005b81e0) and tail-jumps to the pool teardown 0x005b8ac0 on 0x00b2dd28.
// FUNCTION: GP4 0x005b5110
void __cdecl FUN_005b5110(gp4::Regs* r) {
    const uint8_t* owner = reinterpret_cast<const uint8_t*>(r->ecx);
    Unknown_005b5110_Hook* hook = GP4_GLOBAL(Unknown_005b5110_Hook*, 0x00b2e810);
    if (*owner != 0 && hook != nullptr) {
        hook->Slot0(1);
    }
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.ecx = 0x00b2e5b0;
    gp4::call_regs(0x005b81e0, c);
    c.ecx = 0x00b2dd28;
    gp4::call_regs(0x005b8ac0, c);
    r->ecx = c.ecx;
    r->edx = c.edx;
}
GP4_IMPL(0x005b5110, FUN_005b5110, "regs(ecx:ptr[0x10]:{0:u8{=0,1}}) -> (ecx, edx); gfields={0x00b2e810:nptr[0x20]:{0:ptr[0x20]:{0:u32{=0x005a82b0}}}}")
