#include <gp4/gp4.h>

#define DAT_009630a8 GP4_GLOBAL(int32_t, 0x009630a8)
#define DAT_009630ac GP4_GLOBAL(int32_t, 0x009630ac)
#define DAT_009630b0 GP4_GLOBAL(int32_t, 0x009630b0)
#define DAT_009630e4 GP4_GLOBAL(int32_t, 0x009630e4)
#define DAT_009630e8 GP4_GLOBAL(int32_t, 0x009630e8)
#define DAT_009630ec GP4_GLOBAL(int32_t, 0x009630ec)
#define DAT_009630f0 GP4_GLOBAL(int32_t, 0x009630f0)
#define DAT_009630f4 GP4_GLOBAL(int32_t, 0x009630f4)
#define DAT_009630f8 GP4_GLOBAL(int32_t, 0x009630f8)
#define DAT_00963104 GP4_GLOBAL(int32_t, 0x00963104)

// Hand-written routine (pushal/popal wrapper). Stores the cross product (Q14) of the vectors
// (0x009630e4, e8, ec) and (0x009630f0, f4, f8) into 0x009630a8/ac/b0, then runs 0x0050ac27 on that
// vector with ebp = the dword at 0x00963104, and writes eax/ebx/ecx/ebp back to 0x009630a8/ac/b0 and
// 0x00963104. All registers are restored by popal.
// FUNCTION: GP4 0x0050a7e0
void __cdecl FUN_0050a7e0(gp4::Regs* r) {
    const uint32_t ax = static_cast<uint32_t>(DAT_009630e4);
    const uint32_t ay = static_cast<uint32_t>(DAT_009630e8);
    const uint32_t az = static_cast<uint32_t>(DAT_009630ec);
    const uint32_t bx = static_cast<uint32_t>(DAT_009630f0);
    const uint32_t by = static_cast<uint32_t>(DAT_009630f4);
    const uint32_t bz = static_cast<uint32_t>(DAT_009630f8);

    DAT_009630a8 = static_cast<int32_t>(bz * ay - by * az) >> 14;
    DAT_009630ac = static_cast<int32_t>(bx * az - bz * ax) >> 14;
    DAT_009630b0 = static_cast<int32_t>(by * ax - bx * ay) >> 14;

    gp4::Regs c = *r;
    c.eax = static_cast<uint32_t>(DAT_009630a8);
    c.ebx = static_cast<uint32_t>(DAT_009630ac);
    c.ecx = static_cast<uint32_t>(DAT_009630b0);
    c.ebp = static_cast<uint32_t>(DAT_00963104);
    gp4::call_regs(0x0050ac27, c);
    DAT_009630a8 = static_cast<int32_t>(c.eax);
    DAT_009630ac = static_cast<int32_t>(c.ebx);
    DAT_009630b0 = static_cast<int32_t>(c.ecx);
    DAT_00963104 = static_cast<int32_t>(c.ebp);
}
GP4_IMPL(0x0050a7e0, FUN_0050a7e0, "regs() -> (); globals=fuzz:i32")
