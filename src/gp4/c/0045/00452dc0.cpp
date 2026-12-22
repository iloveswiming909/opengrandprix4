#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_00452dc0_Cell {
    uint16_t* Slots00;   // 16-bit triangle indices belonging to the cell
    uint16_t Count04;    // number of indices stored in Slots00
};
#pragma pack(pop)

typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t size);
typedef int(__cdecl* QsortCmp_t)(const void*, const void*);

// CRT rounding routine 0x005db95b takes a double argument and returns on the x87 stack;
// __ftol (0x005daabc) converts st0 to eax under the truncating control word.
static int32_t RoundToInt_00452dc0(double v) {
    const double f = gp4::cdecl_<0x005db95b, double>(v);
    gp4::Regs r = {};
    r.st_in = 1;
    gp4::x87::set_in_st(r, 0, gp4::x87::ext(f));
    gp4::call_regs(0x005daabc, r);
    return (int32_t)r.eax;
}

// The marking pass keeps its four counters in the caller-owned argument slots (MSVC6 arg-slot
// reuse): sRow=row, sCol=col, sSlot=current slot index (reused as the north-scan counter),
// sJ=slot loop counter. in1..in3 are the incoming argument bits: the compiled body may have
// reused the dead argument slots for its own temporaries, so they are restored first and the
// marking writes land exactly where the original writes them. Returns nothing; the row slot
// ends as the function's eax.
static __declspec(noinline) void MarkNeighbors_00452dc0(int32_t* sRow, int32_t* sCol,
                                                      int32_t* sSlot, int32_t* sJ,
                                                      int32_t in1, int32_t in2, int32_t in3) {
    Unknown_00452dc0_Cell* cells = GP4_GLOBAL(Unknown_00452dc0_Cell*, 0x009fb0a0);
    const uint32_t rows = (uint32_t)GP4_GLOBAL(int32_t, 0x009fb0b0);
    const uint32_t cols = (uint32_t)GP4_GLOBAL(int32_t, 0x009fb0ac);
    *sCol = in1;
    *sSlot = in2;
    *sJ = in3;
    *sRow = 1;
    if (rows <= 1) {
        return;
    }
    do {
        *sCol = 1;
        if (cols > 1) {
            do {
                const uint32_t idx = cols * (uint32_t)*sRow + (uint32_t)*sCol;
                const uint32_t count = cells[idx].Count04;
                if (count != 0) {
                    uint32_t slotIdx =
                        ((uint32_t)(uintptr_t)cells[idx].Slots00 -
                         (uint32_t)(uintptr_t)GP4_GLOBAL(uint16_t*, 0x009fb0a4)) >> 1;
                    *sJ = 0;
                    *sSlot = (int32_t)slotIdx;
                    do {
                        const uint32_t j = (uint32_t)*sJ;
                        const uint16_t tri = cells[idx].Slots00[j];
                        const Unknown_00452dc0_Cell* west = &cells[idx - 1];
                        const uint32_t wcount = west->Count04;
                        if (wcount != 0) {
                            const uint16_t* ws = west->Slots00;
                            for (uint32_t k = 0; k < wcount; ++k) {
                                if (ws[k] == tri) {
                                    GP4_GLOBAL(uint8_t*, 0x009fb0a8)[slotIdx >> 2] |=
                                        (uint8_t)(2u << ((slotIdx & 3) * 2));
                                    break;
                                }
                            }
                        }
                        const Unknown_00452dc0_Cell* north = &cells[idx - cols];
                        const uint32_t ncount = north->Count04;
                        *sSlot = 0;
                        if (ncount != 0) {
                            const uint16_t* ns = north->Slots00;
                            for (uint32_t k = 0;;) {
                                if (ns[k] == tri) {
                                    GP4_GLOBAL(uint8_t*, 0x009fb0a8)[slotIdx >> 2] |=
                                        (uint8_t)(1u << ((slotIdx & 3) * 2));
                                    break;
                                }
                                ++k;
                                *sSlot = (int32_t)k;
                                if (k >= ncount) {
                                    break;
                                }
                            }
                        }
                        ++slotIdx;
                        *sSlot = (int32_t)slotIdx;
                        cells[idx].Slots00[j] = tri;
                        *sJ = (int32_t)(j + 1);
                    } while ((uint32_t)*sJ < count);
                }
                ++*sCol;
            } while ((uint32_t)*sCol < cols);
        }
        ++*sRow;
    } while ((uint32_t)*sRow < rows);
}

// Builds the triangle lookup grid used by the collision queries: cell size (cellW x cellH)
// and world extents. When either extent is not above the [0x5f0420] threshold the existing
// bounds at 0x63ede4..0x63edf8 are kept and the counts come from them; otherwise the bounds
// become +/-extent*0.5 ([0x5f0424]) and the counts are extent/cellSize. Allocates the
// 6-byte-per-cell grid at [0x9fb0a0] ([0x9fb0ac] x [0x9fb0b0] cells), counts per cell via
// CollisionMesh_MapTrianglesToCells(0x452c30), carves the slot pool [0x9fb0a4] and the 2-bit-per-slot mask
// [0x9fb0a8], refills via CollisionMesh_MapTrianglesToCells(0x452c60), sorts every cell's slots with CRT qsort
// (comparator 0x452ca0) and sets mask bits 2/1 where a slot's triangle also sits in the
// west (idx-1) / north (idx-cols) cell.
// FUNCTION: GP4 0x00452dc0
int32_t __cdecl CollisionMesh_BuildGrid(float cellW, float cellH, float extentW, float extentH) {
    using namespace gp4::x87;
    // The original leaves argument slots it never overwrites holding the incoming floats;
    // keep their bit patterns so the marking helper can put them back.
    const int32_t in1 = *reinterpret_cast<const int32_t*>(&cellH);
    const int32_t in2 = *reinterpret_cast<const int32_t*>(&extentW);
    const int32_t in3 = *reinterpret_cast<const int32_t*>(&extentH);
    GP4_GLOBAL(float, 0x009fb0b4) = cellW;
    GP4_GLOBAL(float, 0x009fb064) = extentH;
    GP4_GLOBAL(float, 0x009fb0b8) = cellH;
    GP4_GLOBAL(float, 0x009fb03c) = extentW;
    const Ext c0 = ext_f32(GP4_GLOBAL(float, 0x005f0420));
    if ((fcom(ext_f32(extentW), c0) & 0x4100u) != 0 ||
        (fcom(ext_f32(extentH), c0) & 0x4100u) != 0) {
        GP4_GLOBAL(int32_t, 0x009fb0ac) = RoundToInt_00452dc0(narrow(
            (ext_f32(GP4_GLOBAL(float, 0x0063ede8)) - ext_f32(GP4_GLOBAL(float, 0x0063ede4))) /
            ext_f32(cellW)));
        GP4_GLOBAL(int32_t, 0x009fb0b0) = RoundToInt_00452dc0(narrow(
            (ext_f32(GP4_GLOBAL(float, 0x0063edf8)) - ext_f32(GP4_GLOBAL(float, 0x0063edf4))) /
            ext_f32(GP4_GLOBAL(float, 0x009fb0b8))));
    } else {
        GP4_GLOBAL(int32_t, 0x009fb0ac) =
            RoundToInt_00452dc0(narrow(ext_f32(extentW) / ext_f32(cellW)));
        GP4_GLOBAL(int32_t, 0x009fb0b0) = RoundToInt_00452dc0(
            narrow(ext_f32(extentH) / ext_f32(GP4_GLOBAL(float, 0x009fb0b8))));
        const Ext hx = ext_f32(extentW) * ext_f32(GP4_GLOBAL(float, 0x005f0424));
        GP4_GLOBAL(float, 0x0063ede4) = narrow_f32(fchs(hx));
        GP4_GLOBAL(float, 0x0063ede8) = narrow_f32(hx);
        const Ext hz = ext_f32(extentH) * ext_f32(GP4_GLOBAL(float, 0x005f0424));
        GP4_GLOBAL(float, 0x0063edf4) = narrow_f32(fchs(hz));
        GP4_GLOBAL(float, 0x0063edf8) = narrow_f32(hz);
    }

    const uint32_t nCells = (uint32_t)GP4_GLOBAL(int32_t, 0x009fb0b0) *
                            (uint32_t)GP4_GLOBAL(int32_t, 0x009fb0ac);
    GP4_GLOBAL(Unknown_00452dc0_Cell*, 0x009fb0a0) =
        static_cast<Unknown_00452dc0_Cell*>(GP4_IAT(HeapAlloc_t, 0x005f02a8)(
            GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0u, nCells * 6));
    if (nCells != 0) {
        for (uint32_t i = 0; i < nCells; ++i) {
            GP4_GLOBAL(Unknown_00452dc0_Cell*, 0x009fb0a0)[i].Count04 = 0;
        }
    }

    gp4::cdecl_<0x004527b0, int32_t>(0x00452c30);   // counting pass

    uint32_t total = 0;
    if (nCells != 0) {
        const Unknown_00452dc0_Cell* cells = GP4_GLOBAL(Unknown_00452dc0_Cell*, 0x009fb0a0);
        for (uint32_t i = 0; i < nCells; ++i) {
            total += cells[i].Count04;
        }
    }

    GP4_GLOBAL(uint16_t*, 0x009fb0a4) = static_cast<uint16_t*>(GP4_IAT(HeapAlloc_t, 0x005f02a8)(
        GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0u, total * 2));
    const uint32_t maskBytes = (total + 3) >> 2;
    uint8_t* mask = static_cast<uint8_t*>(GP4_IAT(HeapAlloc_t, 0x005f02a8)(
        GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0u, maskBytes));
    GP4_GLOBAL(uint8_t*, 0x009fb0a8) = mask;
    {
        uint32_t* m32 = reinterpret_cast<uint32_t*>(mask);
        for (uint32_t i = maskBytes >> 2; i != 0; --i) {
            *m32++ = 0;
        }
        uint8_t* m8 = reinterpret_cast<uint8_t*>(m32);
        for (uint32_t i = maskBytes & 3; i != 0; --i) {
            *m8++ = 0;
        }
    }

    if (nCells != 0) {
        Unknown_00452dc0_Cell* cells = GP4_GLOBAL(Unknown_00452dc0_Cell*, 0x009fb0a0);
        uint16_t* next = GP4_GLOBAL(uint16_t*, 0x009fb0a4);
        for (uint32_t i = 0; i < nCells; ++i) {
            if (cells[i].Count04 != 0) {
                cells[i].Slots00 = next;
                next += cells[i].Count04;
            } else {
                cells[i].Slots00 = nullptr;
            }
            cells[i].Count04 = 0;
        }
    }

    gp4::cdecl_<0x004527b0, int32_t>(0x00452c60);   // fill pass

    GP4_GLOBAL(uint32_t, 0x009fb048) = GP4_GLOBAL(uint32_t, 0x009fb0c4);
    GP4_GLOBAL(uint32_t, 0x009fb06c) = GP4_GLOBAL(uint32_t, 0x009fb0c0);
    GP4_GLOBAL(uint32_t, 0x009fb098) = GP4_GLOBAL(uint32_t, 0x009fb0bc);

    if (nCells != 0) {
        Unknown_00452dc0_Cell* cells = GP4_GLOBAL(Unknown_00452dc0_Cell*, 0x009fb0a0);
        for (uint32_t i = 0; i < nCells; ++i) {
            const uint16_t count = cells[i].Count04;
            if (count != 0) {
                gp4::cdecl_<0x005daeba, int32_t>(cells[i].Slots00, (int32_t)count, 2,
                                               (QsortCmp_t)0x00452ca0);
            }
        }
    }

    // Marking pass: counters live in the argument slots (arg0=row, arg1=col,
    // arg2=slot index/north-scan counter, arg3=slot loop counter); eax ends as the
    // final row value written to the arg0 slot.
    MarkNeighbors_00452dc0(reinterpret_cast<int32_t*>(&cellW),
                           reinterpret_cast<int32_t*>(&cellH),
                           reinterpret_cast<int32_t*>(&extentW),
                           reinterpret_cast<int32_t*>(&extentH), in1, in2, in3);
    return *reinterpret_cast<int32_t*>(&cellW);
}
GP4_IMPL(0x00452dc0, CollisionMesh_BuildGrid, "cdecl(f32[1..80], f32[1..80], f32[-40..80], f32[-40..80]) -> i32; gfields={0x009fb0bc:ptr[96]:{0*4/24:u16[0..2],2*4/24:u16[0..2],4*4/24:u16[0..2]},0x009fb0c0:ptr[36]:{0*3/12:f32[-30..30],4*3/12:f32[-1..1],8*3/12:f32[-30..30]},0x009fb0c4:u32[0..4],0x0063ede4:f32[-40..-20],0x0063ede8:f32[20..40],0x0063edf4:f32[-40..-20],0x0063edf8:f32[20..40]}")
