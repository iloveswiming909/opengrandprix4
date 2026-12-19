#include <gp4/gp4.h>

#pragma pack(push, 1)
struct RunTable_004b3a10 {
    uint32_t Unknown00;
    const uint16_t* Words04;
    uint16_t Index08[1];
};
struct RunCursor_004b3a10 {
    uint8_t Unknown00[0x10];
    uint32_t Code10;
    uint32_t ColBegin14;
    uint32_t ColEnd18;
    uint32_t RowBegin1c;
    uint32_t RowEnd20;
    int32_t Col24;
    int32_t Row28;
    const uint16_t* Cursor2c;
    int32_t Remaining30;
};
#pragma pack(pop)

// Returns 0 when the rows run out (edx = column end), else 1 (edx = code).
static __declspec(noinline) uint32_t Advance(const RunTable_004b3a10* table, RunCursor_004b3a10* cur, uint32_t* edxp) {
    uint32_t edx = *edxp;
    uint32_t word;
    for (;;) {
        if (cur->Remaining30 == 0) {
            do {
                edx = cur->ColEnd18;
                cur->Col24++;
                if (cur->Col24 == static_cast<int32_t>(edx)) {
                    cur->Row28++;
                    if (cur->Row28 == static_cast<int32_t>(cur->RowEnd20)) {
                        *edxp = edx;
                        return 0;
                    }
                    cur->Col24 = static_cast<int32_t>(cur->ColBegin14);
                }
                const uint16_t* run = table->Words04 + table->Index08[cur->Row28 * 0x40 + cur->Col24];
                cur->Cursor2c = run;
                cur->Remaining30 = *run;
                cur->Cursor2c = run + 1;
            } while (cur->Remaining30 == 0);
        }
        const uint16_t* p = cur->Cursor2c;
        word = (edx & 0xffff0000u) | *p;
        cur->Cursor2c = p + 1;
        cur->Remaining30--;
        edx = word;
        if ((word & 0x8000) != 0 && cur->Col24 != static_cast<int32_t>(cur->ColBegin14)) continue;
        if ((word & 0x4000) != 0 && cur->Row28 != static_cast<int32_t>(cur->RowBegin1c)) continue;
        break;
    }
    cur->Code10 = word & 0x3fff;
    *edxp = word & 0x3fff;
    return 1;
}

// Advances a run-length cursor over a table of 64-wide rows of word offsets: refills the run when
// it is spent (stepping the column, then the row, and returning 0 when the rows run out), takes the
// next word of the run and, while it is flagged 0x8000 (not at the first column) or 0x4000 (not at
// the first row), skips on. Stores word & 0x3fff in +0x10 and returns 1. A regs routine: callers read
// edx (the column end after a failure, the stored code on success); eax keeps the cursor pointer in
// its upper bits.
// FUNCTION: GP4 0x004b3a10
void __cdecl FUN_004b3a10(gp4::Regs* r, RunTable_004b3a10* table, RunCursor_004b3a10* cur) {
    uint32_t edx = r->edx;
    const uint32_t ok = Advance(table, cur, &edx);
    r->edx = edx;
    r->eax = (reinterpret_cast<uint32_t>(cur) & 0xffffff00u) | ok;
}
GP4_IMPL(0x004b3a10, FUN_004b3a10, "regs(eax:u32, edx:u32, arg0:ptr[0x400]:{*bytes, 4:ptr[0x20010]:bytes}, arg1:ptr[0x40]:{0x14:u32{=0,1}, 0x18:u32{=4}, 0x1c:u32[0..3], 0x20:u32{=3}, 0x24:u32[0..3], 0x28:u32[0..2], 0x2c:ptr[0x40]:bytes, 0x30:u32[0..3]}) -> (eax, edx)")
