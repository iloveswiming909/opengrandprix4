#include <gp4/gp4.h>

// Builds a 64x64 byte table at 0x0062488c: for each row value (ecx, step 0x20 up to 0x800) and each
// column (ebx, step 0x100 up to 0x4000) it stores column<<16 in the car record, runs 0x00405552 with
// ecx scaled by 0x28be >> 14, clamps the result to 0x3fff and keeps result >> 6.
// FUNCTION: GP4 0x0040563c
void __cdecl CornerLookahead_BuildBrakeShareTable_64x64(void) {
    GP4_GLOBAL(uint32_t, 0x00602d84) = 0;
    GP4_GLOBAL(uint32_t, 0x00602d88) = 0;
    for (int32_t row = 0; row != 0x800; row += 0x20) {
        for (uint32_t col = 0; col != 0x4000; col += 0x100) {
            GP4_GLOBAL(uint32_t, 0x0066ff88) = col << 16;
            gp4::Regs c = {};
            c.esi = 0x0066fef0;
            c.edi = 0x008943a0;
            c.ecx = static_cast<uint32_t>((static_cast<int64_t>(row) * 0x28be) >> 14);
            gp4::call_regs(0x00405552, c);
            int32_t v = static_cast<int32_t>(c.eax);
            if (v > 0x3fff) {
                v = 0x3fff;
            }
            GP4_ARRAY(uint8_t, 0x0062488c)[(((static_cast<uint32_t>(row) >> 5) << 6) | (col >> 8)) & 0xfff] =
                static_cast<uint8_t>(static_cast<uint32_t>(v) >> 6);
        }
    }
}
GP4_IMPL(0x0040563c, CornerLookahead_BuildBrakeShareTable_64x64, "cdecl() -> void; globals=fuzz:i32+layout=cars_0066fef0+bank_004279ab+state_00405489+engine_00413606+drive_00405552+search_00405552+seg_00405552; maxinsn=400000000; wall=3600; cases=40; model=0x405552")
