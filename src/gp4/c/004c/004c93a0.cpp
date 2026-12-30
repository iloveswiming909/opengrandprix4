#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Triple_4c93a0 { uint32_t A; uint32_t B; uint32_t C; };   // 12-byte element
#pragma pack(pop)

// Copies the 12-byte elements in [first, last) to consecutive slots from dst
// (a null slot is skipped while the pointer still advances). The destination is non-null here:
// a null one would become non-null after the first advancing step, and the original then writes through 0xc.
// STLVector12B_UninitCopyRange
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004c93a0
void __stdcall STLVector12B_UninitCopyRange(const Triple_4c93a0* first, const Triple_4c93a0* last, Triple_4c93a0* dst) {
    for (; first != last; ++first) {
        if (dst != nullptr) {
            dst->A = first->A;
            dst->B = first->B;
            dst->C = first->C;
        }
        ++dst;
    }
}
GP4_IMPL(0x004c93a0, STLVector12B_UninitCopyRange, "stdcall(ptr[0x100]:bytes, rel[arg0,0xc,0..8], ptr[0x100]:bytes) -> void; cases=8")
