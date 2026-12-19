#include <gp4/gp4.h>

// FUNCTION: GP4 0x004fd0f0
void __cdecl FUN_004fd0f0(gp4::Regs* r) {
    gp4::Regs call = *r;
    uint32_t count = GP4_GLOBAL(uint32_t, 0x0083157c);
    call.eax = count;
    if (count == 0) {
        call.ecx = (uint32_t)GP4_GLOBAL(int32_t, 0x00835f42);
        const uint32_t args[3] = {0x1be, 0, call.ecx};
        gp4::call_regs_cdecl(0x005b4bd0, call, args);
    } else {
        uint32_t i = 0;
        do {
            call.eax = (uint32_t)GP4_ARRAY(int32_t, 0x00aa2d18)[i];
            const uint32_t args[3] = {0x1be, i, call.eax};
            gp4::call_regs_cdecl(0x005b4bd0, call, args);
            i++;
            call.eax = GP4_GLOBAL(uint32_t, 0x0083157c);
        } while (i < call.eax);
    }
    r->eax = call.eax;
    r->ecx = call.ecx;
    r->edx = call.edx;
}
GP4_IMPL(0x004fd0f0, FUN_004fd0f0, "regs(ecx:u32, edx:u32) -> (eax, ecx, edx); globals=fuzz:i32; gfields={0x0083157c:u32[0..8]}")
