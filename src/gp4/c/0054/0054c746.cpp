#include <gp4/gp4.h>

// Measures the machine speed once at startup. With the multimedia timer the empty loop and the
// CPU benchmark loop are timed and stored; without it a debug message is issued and the stored
// (unmeasured) values are written to the debug log (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x0054c746
void __cdecl SpeedTest_MeasureMachineSpeedAtStartup(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;

    if (GP4_GLOBAL(uint8_t, 0x00838c4a) != 0) {
        gp4::call_regs(0x0054c8cd, c);
        const uint32_t empty = c.eax;
        GP4_GLOBAL(uint32_t, 0x00833c9c) = empty;
        uint32_t remainder = 0;
        // unsigned 64 by 32 division of the sign-extended time (faults on a negative time)
        c.eax = gp4::div64(
            static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(empty))), 1000u, &remainder);
        c.edx = remainder;
        c.ebx = 1000u;
        GP4_GLOBAL(uint32_t, 0x00833ca0) = c.eax;
        gp4::call_regs(0x0054c815, c);
        GP4_GLOBAL(uint32_t, 0x00833c98) = c.eax;
        GP4_GLOBAL(uint8_t, 0x00833c95) = 0xff;
        r->eax = c.eax;
        r->ebx = c.ebx;
        r->ecx = c.ecx;
        r->edx = c.edx;
        r->esi = c.esi;
        r->edi = c.edi;
        return;
    }

    c.esi = 0x0054c77e;  // "No MM Timer to perform speed test", stored inside the code
    gp4::call_regs(0x0054e232, c);

    char* const text = GP4_ARRAY(char, 0x00823100);

    c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.eax = GP4_GLOBAL(uint32_t, 0x00833c98);
    uint32_t value = c.eax;
    c.esi = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(GP4_ARRAY(const char, 0x00833ca4)));
    c.edi = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(text));
    gp4::call_regs(0x0054d7c0, c);
    c.eax = value;
    c.ebx &= 0xffff00ffu;
    gp4::call_regs(0x0054642c, c);
    char* end = reinterpret_cast<char*>(c.edi);
    end[0] = 0xd;
    end[1] = 0xa;
    end[2] = 0;
    c.esi = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(text));
    gp4::call_regs(0x005373bf, c);

    c = *r;
    c.st_in = 0;
    c.st_out = 0;
    value = GP4_GLOBAL(uint32_t, 0x00833c9c);
    c.eax = value;
    c.esi = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(GP4_ARRAY(const char, 0x00833cb7)));
    c.edi = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(text));
    gp4::call_regs(0x0054d7c0, c);
    c.eax = value;
    c.ebx &= 0xffff00ffu;
    gp4::call_regs(0x0054642c, c);
    end = reinterpret_cast<char*>(c.edi);
    end[0] = 0xd;
    end[1] = 0xa;
    end[2] = 0;
    c.esi = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(text));
    gp4::call_regs(0x005373bf, c);

    r->eax = value;
}
GP4_IMPL(0x0054c746, SpeedTest_MeasureMachineSpeedAtStartup, "regs(ebx:u32{0x30,0x20}, ecx:u32, edx:u32, esi:u32, edi:u32) -> (eax, ecx, edx); gfields={0x00838c4a:u8{=0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1}, 0x00833c98:u32{0,1,99,12345,0x7fffffff}, 0x00833c9c:u32{0,5,100,1000000,0xffffffff}}; maxinsn=200000000; wall=3600")
