#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
// The input object: +0x1b0 feature count, +0x1b4 base of the 0x34-byte feature records.
struct FeatureSet_004b3180 {
    uint8_t   Unknown00[0x1b0];
    int32_t   Count;      // 0x1b0
    uint8_t*  Records;    // 0x1b4
};
// The built grid, HeapAlloc(0x2018): a 64x64 map of run starts into a packed index
// buffer plus the world->grid transform. Returned to the caller.
struct CoverageGrid_004b3180 {
    int32_t    Count;               // 0x0000 resolved feature count
    uint16_t*  CellEntries;         // 0x0004 packed runs: [count, index, index, ...] per cell
    uint16_t   CellStart[0x1000];   // 0x0008 per cell: offset of its run inside CellEntries
    float      OriginX;             // 0x2008
    float      StepX;               // 0x200c
    float      OriginZ;             // 0x2010
    float      StepZ;               // 0x2014
};
#pragma pack(pop)

typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);

// CRT __ftol: consumes the value on the x87 stack, returns eax.
static int32_t ftol_005daabc(const gp4::x87::Ext& v) {
    gp4::Regs r{};
    gp4::x87::set_in_st(r, 0, v);
    r.st_in = 1;
    gp4::call_regs(0x005daabc, r);
    return static_cast<int32_t>(r.eax);
}

// fnstsw ax; test ah,5; jnp after fcomp: odd parity of (C0|C2) takes the branch.
static inline bool ParityOdd_C0C2_004b3180(uint16_t sw) {
    const uint16_t m = static_cast<uint16_t>(sw & 0x0500u);
    return m == 0x0100u || m == 0x0400u;
}

// Feature_ResolveIndex plus the record->world-position query shared by the three
// passes. Returns the resolved index (or -1); fills pos/rad only when resolved.
static int32_t FeaturePos_004b3180(FeatureSet_004b3180* set, int32_t index, int32_t mode,
                                   float limit, const char* match, float* pos, float* rad) {
    uint8_t* const base = set->Count != 0 ? set->Records : nullptr;
    const int32_t r = gp4::cdecl_<0x004b2e60, int32_t>(base, index, mode, limit, match);
    if (r == -1) return -1;
    uint8_t* const rec = static_cast<uint32_t>(r) < static_cast<uint32_t>(set->Count)
                             ? set->Records + r * 0x34 : nullptr;
    gp4::thiscall_<0x0045b260, int32_t>(rec, pos, reinterpret_cast<uint32_t*>(rad));
    return r;
}

// One axis of the covered cell span: ftol(scale * max(d - rad, half)) to
// ftol(scale * max(d + rad, half)) + 1, with scale = DAT_005f0428 / step. The second
// product reuses the narrowed (fst dword) scale, like the original.
static void AxisSpan_004b3180(const gp4::x87::Ext& d, float rad, float step,
                              int32_t* lo, int32_t* hi) {
    using namespace gp4::x87;
    Ext a = d - ext_f32(rad);
    if (!(fcom(ext_f32(GP4_GLOBAL(float, 0x005f0420)), a) & 0x4100u))
        a = ext_f32(GP4_GLOBAL(float, 0x005f0420));
    const Ext scale = ext_f32(GP4_GLOBAL(float, 0x005f0428)) / ext_f32(step);
    const float scaleN = narrow_f32(scale);
    *lo = ftol_005daabc(scale * a);
    Ext b = d + ext_f32(rad);
    if (!(fcom(ext_f32(GP4_GLOBAL(float, 0x005f0420)), b) & 0x4100u))
        b = ext_f32(GP4_GLOBAL(float, 0x005f0420));
    *hi = ftol_005daabc(ext_f32(scaleN) * b) + 1;
}

// FUNCTION: GP4 0x004b3180
int32_t __cdecl FUN_004b3180(FeatureSet_004b3180* set, int32_t mode, float limit,
                             const char* match) {
    const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x005f02a8);
    const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x005f02a0);
    using namespace gp4::x87;

    CoverageGrid_004b3180* const buf =
        static_cast<CoverageGrid_004b3180*>(heapAlloc(getHeap(), 0, 0x2018));
    int32_t index = 0;
    buf->Count = 0;
    int32_t remaining = set->Count;
    float minX = 3.4028234663852886e+38F;    // 0x7f7fffff
    float maxX = -3.4028234663852886e+38F;   // 0xff7fffff
    float minZ = 3.4028234663852886e+38F;
    float maxZ = -3.4028234663852886e+38F;
    if (remaining != 0) {
        int32_t todo = remaining;
        do {
            float pos[4];
            float rad[2];
            if (FeaturePos_004b3180(set, index, mode, limit, match, pos, rad) != -1) {
                const Ext loX = ext_f32(pos[0]) - ext_f32(rad[0]);
                if (!ParityOdd_C0C2_004b3180(fcom(ext_f32(minX), loX))) minX = narrow_f32(loX);
                const Ext hiX = ext_f32(pos[0]) + ext_f32(rad[0]);
                if (fcom(ext_f32(maxX), hiX) & 0x4100u) maxX = narrow_f32(hiX);
                const Ext loZ = ext_f32(pos[2]) - ext_f32(rad[0]);
                if (!ParityOdd_C0C2_004b3180(fcom(ext_f32(minZ), loZ))) minZ = narrow_f32(loZ);
                const Ext hiZ = ext_f32(pos[2]) + ext_f32(rad[0]);
                if (fcom(ext_f32(maxZ), hiZ) & 0x4100u) maxZ = narrow_f32(hiZ);
                ++buf->Count;
            }
            ++index;
        } while (--todo != 0);
    }
    const Ext x0 = ext_f32(minX) - ext_f32(GP4_GLOBAL(float, 0x005f09cc));
    const Ext z0 = ext_f32(minZ) - ext_f32(GP4_GLOBAL(float, 0x005f09cc));
    buf->OriginX = narrow_f32(x0);
    buf->OriginZ = narrow_f32(z0);
    buf->StepX = narrow_f32((ext_f32(maxX) + ext_f32(GP4_GLOBAL(float, 0x005f09cc)) - x0) *
                          ext_f32(GP4_GLOBAL(float, 0x005f0848)));
    buf->StepZ = narrow_f32((ext_f32(maxZ) + ext_f32(GP4_GLOBAL(float, 0x005f09cc)) - z0) *
                          ext_f32(GP4_GLOBAL(float, 0x005f0848)));
    for (int32_t c = 0; c < 0x40; ++c)
        for (int32_t rI = 0; rI < 0x40; ++rI)
            buf->CellStart[c + rI * 0x40] = 0;
    uint16_t* const counts = static_cast<uint16_t*>(heapAlloc(getHeap(), 0, 0x2000));
    for (int32_t i = 0; i < 0x800; ++i) reinterpret_cast<uint32_t*>(counts)[i] = 0;
    uint32_t totalCells = 0;
    index = 0;
    if (set->Count != 0) {
        int32_t todo = set->Count;
        do {
            float pos[4];
            float rad[2];
            if (FeaturePos_004b3180(set, index, mode, limit, match, pos, rad) != -1) {
                int32_t cx0, cx1, cz0, cz1;
                AxisSpan_004b3180(ext_f32(pos[0]) - ext_f32(buf->OriginX), rad[0], buf->StepX,
                                  &cx0, &cx1);
                AxisSpan_004b3180(ext_f32(pos[2]) - ext_f32(buf->OriginZ), rad[0], buf->StepZ,
                                  &cz0, &cz1);
                if (static_cast<uint32_t>(cx0) >= 0x3f) cx0 = 0x3f;
                if (static_cast<uint32_t>(cx1) >= 0x40) cx1 = 0x40;
                else if (static_cast<uint32_t>(cx1) < 1) cx1 = 1;
                if (static_cast<uint32_t>(cz0) >= 0x3f) cz0 = 0x3f;
                if (static_cast<uint32_t>(cz1) >= 0x40) cz1 = 0x40;
                else if (static_cast<uint32_t>(cz1) < 1) cz1 = 1;
                if (cz0 < cz1) {
                    uint16_t* cell = counts + (cz0 << 6) + cx0;
                    for (int32_t rows = cz1 - cz0; rows != 0; --rows) {
                        if (cx0 < cx1) {
                            const int32_t n = cx1 - cx0;
                            totalCells += static_cast<uint32_t>(n);
                            uint16_t* p = cell;
                            for (int32_t k = n; k != 0; --k) ++*p++;
                        }
                        cell += 0x40;
                    }
                }
            }
            ++index;
        } while (--todo != 0);
    }
    buf->CellEntries =
        static_cast<uint16_t*>(heapAlloc(getHeap(), 0, totalCells * 2 + 0x2000));
    uint16_t** const buckets = static_cast<uint16_t**>(heapAlloc(getHeap(), 0, 0x4000));
    uint32_t maxCount = 0;
    uint32_t writeIdx = 0;
    for (uint32_t cell = 0; cell < 0x1000; ++cell) {
        const uint16_t cnt = counts[cell];
        buf->CellEntries[writeIdx] = cnt;
        buf->CellStart[cell] = static_cast<uint16_t>(writeIdx);
        buckets[cell] = &buf->CellEntries[writeIdx + 1];
        writeIdx += cnt;
        if (maxCount < cnt) maxCount = cnt;
        ++writeIdx;
    }
    index = 0;
    if (set->Count != 0) {
        int32_t todo = set->Count;
        do {
            float pos[4];
            float rad[2];
            const int32_t r = FeaturePos_004b3180(set, index, mode, limit, match, pos, rad);
            if (r != -1) {
                int32_t cx0, cx1, cz0, cz1;
                AxisSpan_004b3180(ext_f32(pos[0]) - ext_f32(buf->OriginX), rad[0], buf->StepX,
                                  &cx0, &cx1);
                AxisSpan_004b3180(ext_f32(pos[2]) - ext_f32(buf->OriginZ), rad[0], buf->StepZ,
                                  &cz0, &cz1);
                if (static_cast<uint32_t>(cx0) >= 0x3f) cx0 = 0x3f;
                if (static_cast<uint32_t>(cx1) >= 0x40) cx1 = 0x40;
                else if (static_cast<uint32_t>(cx1) < 1) cx1 = 1;
                if (static_cast<uint32_t>(cz0) >= 0x3f) cz0 = 0x3f;
                if (static_cast<uint32_t>(cz1) >= 0x40) cz1 = 0x40;
                else if (static_cast<uint32_t>(cz1) < 1) cz1 = 1;
                if (cz0 < cz1) {
                    uint16_t** rowp = buckets + (cz0 << 6) + cx0;
                    for (int32_t row = cz0; row < cz1; ++row, rowp += 0x40) {
                        uint16_t** cell = rowp;
                        for (int32_t col = cx0; col < cx1; ++col, ++cell) {
                            uint16_t* const dst = *cell;
                            *cell = dst + 1;
                            uint16_t v = static_cast<uint16_t>(r);
                            if (col > cx0) v |= 0x8000;
                            if (row > cz0) v |= 0x4000;
                            *dst = v;
                        }
                    }
                }
            }
            ++index;
        } while (--todo != 0);
    }
    heapFree(getHeap(), 0, buckets);
    heapFree(getHeap(), 0, counts);
    return static_cast<int32_t>(reinterpret_cast<uintptr_t>(buf));
}
GP4_IMPL(0x004b3180, FUN_004b3180, "cdecl(ptr[0x1bc]:{0x1b0:i32{=0,3},0x1b4:ptr[0xa8]:{0x04*3/0x34:nptr[0x208]:{0x1b4:ptr[0xd8]:{0x8*4/0x34:ptr[0x10]:{8:ptr[0x260]:f32},0xc*4/0x34:i32[0..3]},0x1f8:u8{=0,1},0x1fc:i32[0..3]},0x08*3/0x34:ptr[0x1c]:{0x00:ptr[0x104]:{0xb4:u32{=0x1000}},0x04:ptr[0x1e8]:{*bytes,0x00*8/0x3c:f32,0x4*8/0x3c:f32{=0.0,1e-20,1e-6,0.5,-3.0},0x8*8/0x3c:f32,0xc*8/0x3c:f32,0x10*8/0x3c:f32,0x2c*8/0x3c:f32,0x30*8/0x3c:f32,0x34*8/0x3c:f32,0x38*8/0x3c:u8{=0,1},0x00:f32{=1.0},0x2c:f32{=0.0},0x30:f32{=0.0},0x34:f32{=0.0},0x38:u8{=1},0x13c:f32{=1.0},0x154:u8{=1},0x158:f32{=0.0},0x15c:f32{=0.0},0x160:f32{=0.0},0x164:u8{=1},0x168:f32{=1.0},0x16c:f32{=0.0},0x170:f32{=0.0},0x174:u8{=1},0x178:f32{=100.0},0x17c:f32{=100.0},0x190:u8{=1},0x194:f32{=0.0},0x198:f32{=0.0},0x19c:f32{=0.0},0x1a0:u8{=1},0x1a4:f32{=-1e30},0x1a8:f32{=0.0},0x1ac:f32{=-1e30},0x1b0:u8{=1}},0x08:ptr[0x4a8]:{*bytes,0x8c*8/0x94:ptr[0x48]:f32,0x90*8/0x94:u8{=0,1}},0x10:ptr[0xd0]:{0x00*13/0x10:i32{=0xffffffff},0x04*13/0x10:i32{=0xffffffff},0x08*13/0x10:f32},0x18:ptr[0x6e8]:{0x000:u8{=0x68},0x001:u8{=0x6f},0x002:u8{=0x72},0x003:u8{=0x69},0x004:u8{=0x7a},0x005:u8{=0x6f},0x006:u8{=0x6e},0x088:u8{=0x62},0x089:u8{=0x65},0x08a:u8{=0x73},0x08b:u8{=0x74},0x08c:u8{=0x6c},0x08d:u8{=0x69},0x08e:u8{=0x6e},0x08f:u8{=0x65},0x110:u8{=0x68},0x111:u8{=0x61},0x112:u8{=0x7a},0x113:u8{=0x65},0x198:u8{=0x72},0x199:u8{=0x65},0x19a:u8{=0x66},0x19b:u8{=0x6c},0x19c:u8{=0x65},0x19d:u8{=0x63},0x19e:u8{=0x74},0x220:u8{=0x73},0x221:u8{=0x68},0x222:u8{=0x61},0x223:u8{=0x64},0x224:u8{=0x6f},0x225:u8{=0x77},0x2a8:u8{=0x66},0x2a9:u8{=0x73},0x2aa:u8{=0x74},0x2ab:u8{=0x61},0x2ac:u8{=0x6e},0x2ad:u8{=0x64},0x330:u8{=0x66},0x331:u8{=0x6c},0x332:u8{=0x61},0x333:u8{=0x6e},0x334:u8{=0x64},0x3b8:u8{=0x66},0x3b9:u8{=0x74},0x3ba:u8{=0x72},0x3bb:u8{=0x65},0x3bc:u8{=0x65},0x440:u8{=0x66},0x441:u8{=0x62},0x442:u8{=0x75},0x443:u8{=0x69},0x444:u8{=0x6c},0x445:u8{=0x64},0x4c8:u8{=0x71},0x4c9:u8{=0x77},0x4ca:u8{=0x65},0x4cb:u8{=0x72},0x4cc:u8{=0x74},0x4cd:u8{=0x79},0x550:u8{=0x74},0x551:u8{=0x72},0x552:u8{=0x61},0x553:u8{=0x63},0x554:u8{=0x6b},0x555:u8{=0x37},0x556:u8{=0x7a},0x557:u8{=0x7a},0x5d8:u8{=0x74},0x5d9:u8{=0x72},0x5da:u8{=0x61},0x5db:u8{=0x63},0x5dc:u8{=0x6b},0x5dd:u8{=0x2f},0x5de:u8{=0x7a},0x5df:u8{=0x7a},0x660:u8{=0x62},0x661:u8{=0x65},0x662:u8{=0x73},0x663:u8{=0x74},0x664:u8{=0x6c},0x665:u8{=0x69},0x666:u8{=0x30}}},0x0c:i32{=0},0x40:i32{=5},0x74:i32{=6}}}, i32{=0,1,2,3}, f32{=-1.0,0.0,0.5,1.5}, ptr[0x10]:{0:u8{=0x72,0x00},1:u8{=0x65},2:u8{=0x66}}) -> i32; maxinsn=8000000; wall=3600")
