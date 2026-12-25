#include <gp4/gp4.h>
#include <gp4/x87.h>

using gp4::x87::Ext;
using gp4::x87::ext_f32;
using gp4::x87::fcom;
using gp4::x87::narrow_f32;

#define DAT_009fb0bc GP4_GLOBAL(uint8_t*, 0x009fb0bc)
#define DAT_009fb0c0 GP4_GLOBAL(float*, 0x009fb0c0)
#define DAT_009fb0c4 GP4_GLOBAL(uint32_t, 0x009fb0c4)
#define DAT_009fb0c8 GP4_GLOBAL(uint32_t, 0x009fb0c8)
#define DAT_0063ede4 GP4_GLOBAL(float, 0x0063ede4)
#define DAT_0063ede8 GP4_GLOBAL(float, 0x0063ede8)
#define DAT_0063edec GP4_GLOBAL(float, 0x0063edec)
#define DAT_0063edf0 GP4_GLOBAL(float, 0x0063edf0)
#define DAT_0063edf4 GP4_GLOBAL(float, 0x0063edf4)
#define DAT_0063edf8 GP4_GLOBAL(float, 0x0063edf8)
#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)
#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)
#define DAT_005f051c GP4_GLOBAL(float, 0x005f051c)
#define DAT_005f0520 GP4_GLOBAL(float, 0x005f0520)

typedef void* (__stdcall *GetProcessHeap_t)(void);
typedef void* (__stdcall *HeapAlloc_t)(void*, uint32_t, uint32_t);
typedef int (__stdcall *HeapFree_t)(void*, uint32_t, void*);

struct Result_00451d40 {
    uint32_t Ok;
    uint32_t Wrote;
    uint32_t SlotBits;
};

static __forceinline void ReadFile_00451d40(void* buffer, uint32_t size, uint32_t count, int file) {
    gp4::stdcall_<0x0046b390, int>(buffer, size, count, file);
}

static __forceinline bool Greater_00451d40(float a, float b) {
    return (fcom(ext_f32(a), ext_f32(b)) & 0x4100) == 0;
}

static __forceinline bool Less_00451d40(float a, float b) {
    const uint32_t status = fcom(ext_f32(a), ext_f32(b)) & 0x500;
    return status == 0x100 || status == 0x400;
}

static __declspec(noinline) void Body_00451d40(const char* path, Result_00451d40* result) {
    result->Ok = 0;
    result->Wrote = 0;
    char* dst = GP4_ARRAY(char, 0x009fb0d0);
    char c;
    do {
        c = *path++;
        *dst++ = c;
    } while (c != '\0');

    const int file = gp4::stdcall_<0x0046b1a0, int>(GP4_ARRAY(char, 0x009fb0d0), GP4_ARRAY(char, 0x0063ea60));
    if (file == 0) return;

    DAT_009fb0c4 = 0;
    DAT_009fb0c8 = 0;
    GP4_GLOBAL(uint32_t, 0x0063ede4) = 0x7f7fffff;
    GP4_GLOBAL(uint32_t, 0x0063ede8) = 0xff7fffff;
    GP4_GLOBAL(uint32_t, 0x0063edec) = 0x7f7fffff;
    GP4_GLOBAL(uint32_t, 0x0063edf0) = 0xff7fffff;
    GP4_GLOBAL(uint32_t, 0x0063edf4) = 0x7f7fffff;
    GP4_GLOBAL(uint32_t, 0x0063edf8) = 0xff7fffff;
    ReadFile_00451d40(&DAT_009fb0c8, 4, 1, file);
    ReadFile_00451d40(&DAT_009fb0c4, 4, 1, file);

    const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x005f02a8);
    DAT_009fb0bc = static_cast<uint8_t*>(heapAlloc(getHeap(), 0, DAT_009fb0c4 * 0x18));
    float* const vertices = static_cast<float*>(heapAlloc(getHeap(), 0, DAT_009fb0c8 * 0xc));
    DAT_009fb0c0 = vertices;
    ReadFile_00451d40(vertices, 0xc, DAT_009fb0c8, file);
    uint8_t* const records = static_cast<uint8_t*>(heapAlloc(getHeap(), 0, DAT_009fb0c4 << 5));
    ReadFile_00451d40(records, 0x20, DAT_009fb0c4, file);

    uint32_t i = 0;
    if (DAT_009fb0c4 != 0) {
        const uint8_t* src = records;
        uint32_t off = 0;
        do {
            *reinterpret_cast<uint16_t*>(DAT_009fb0bc + off) = *reinterpret_cast<const uint16_t*>(src);
            *reinterpret_cast<uint16_t*>(DAT_009fb0bc + off + 2) = *reinterpret_cast<const uint16_t*>(src + 4);
            *reinterpret_cast<uint16_t*>(DAT_009fb0bc + off + 4) = *reinterpret_cast<const uint16_t*>(src + 8);
            *reinterpret_cast<uint16_t*>(DAT_009fb0bc + off + 6) = *reinterpret_cast<const uint16_t*>(src + 12);
            const uint16_t* const face = reinterpret_cast<const uint16_t*>(DAT_009fb0bc + off);
            const float* const base = DAT_009fb0c0;
            const float* const p0 = base + face[0] * 3;
            const float* const p1 = base + face[1] * 3;
            const float* const p2 = base + face[2] * 3;
            const float v0x = p0[0], v0y = p0[1], v0z = p0[2];
            const Ext x1 = ext_f32(p1[0]) - ext_f32(v0x);
            const Ext y1 = ext_f32(p1[1]) - ext_f32(v0y);
            const Ext z1 = ext_f32(p1[2]) - ext_f32(v0z);
            const float e2x = narrow_f32(ext_f32(p2[0]) - ext_f32(v0x));
            const float e2y = narrow_f32(ext_f32(p2[1]) - ext_f32(v0y));
            const Ext e2z = ext_f32(p2[2]) - ext_f32(v0z);
            float nx = narrow_f32(e2z * y1 - ext_f32(e2y) * z1);
            float ny = narrow_f32(ext_f32(e2x) * z1 - e2z * x1);
            float nz = narrow_f32(ext_f32(e2y) * x1 - ext_f32(e2x) * y1);
            float d = narrow_f32(gp4::x87::fchs(ext_f32(nz) * ext_f32(v0z) + ext_f32(ny) * ext_f32(v0y)
                + ext_f32(nx) * ext_f32(v0x)));
            const Ext len = gp4::x87::fsqrt(ext_f32(nz) * ext_f32(nz) + ext_f32(ny) * ext_f32(ny)
                + ext_f32(nx) * ext_f32(nx));
            float outX;
            if ((fcom(len, ext_f32(DAT_005f0520)) & 0x100) == 0) {
                float inv = narrow_f32(ext_f32(DAT_005f0428) / len);
                if (Less_00451d40(ny, DAT_005f0420)) inv = narrow_f32(gp4::x87::fchs(ext_f32(inv)));
                outX = narrow_f32(ext_f32(inv) * ext_f32(nx));
                ny = narrow_f32(ext_f32(inv) * ext_f32(ny));
                nz = narrow_f32(ext_f32(inv) * ext_f32(nz));
                d = narrow_f32(ext_f32(inv) * ext_f32(d));
            } else {
                outX = DAT_005f0420;
                d = 0.0f;
                nz = 0.0f;
                ny = 0.0f;
            }
            result->Wrote = 1;
            result->SlotBits = *reinterpret_cast<uint32_t*>(&ny);
            *reinterpret_cast<float*>(DAT_009fb0bc + off + 8) = outX;
            off += 0x18;
            src += 0x20;
            *reinterpret_cast<float*>(DAT_009fb0bc + off - 0xc) = ny;
            *reinterpret_cast<float*>(DAT_009fb0bc + off - 8) = nz;
            *reinterpret_cast<float*>(DAT_009fb0bc + off - 4) = d;
            ++i;
        } while (i < DAT_009fb0c4);
    }
    GP4_IAT(HeapFree_t, 0x005f02a0)(getHeap(), 0, records);

    uint32_t n = DAT_009fb0c8;
    const float* v = DAT_009fb0c0;
    if (n != 0) {
        do {
            if (Greater_00451d40(v[0], DAT_0063ede8)) DAT_0063ede8 = v[0];
            if (Greater_00451d40(v[1], DAT_0063edf0)) DAT_0063edf0 = v[1];
            if (Greater_00451d40(v[2], DAT_0063edf8)) DAT_0063edf8 = v[2];
            if (Less_00451d40(v[0], DAT_0063ede4)) DAT_0063ede4 = v[0];
            if (Less_00451d40(v[1], DAT_0063edec)) DAT_0063edec = v[1];
            if (Less_00451d40(v[2], DAT_0063edf4)) DAT_0063edf4 = v[2];
            v += 3;
        } while (--n != 0);
    }
    DAT_0063ede8 = narrow_f32(ext_f32(DAT_0063ede8) + ext_f32(DAT_005f051c));
    DAT_0063ede4 = narrow_f32(ext_f32(DAT_0063ede4) - ext_f32(DAT_005f051c));
    DAT_0063edf8 = narrow_f32(ext_f32(DAT_0063edf8) + ext_f32(DAT_005f051c));
    DAT_0063edf4 = narrow_f32(ext_f32(DAT_0063edf4) - ext_f32(DAT_005f051c));
    gp4::stdcall_<0x0046b280, int>(file);
    const uint32_t grid = gp4::cdecl_<0x00452dc0, uint32_t>(15.0f, 15.0f, 0.0f, 0.0f);
    result->Ok = (grid & 0xffffff00u) | 1;  // only al is set; the rest is the grid builder's
}

// Loads a collision mesh file (vertices and triangles), computes each triangle's plane, the
// bounding box, and builds the grid. The caller's argument slot keeps the last normal's y.
// FUNCTION: GP4 0x00451d40
void __cdecl FUN_00451d40(gp4::Regs* r) {
    Result_00451d40 result;
    Body_00451d40(GP4_REGS_ARG(0, const char*), &result);
    if (result.Wrote) GP4_WRITE_REGS_ARG(0, uint32_t, result.SlotBits);
    r->eax = result.Ok;
}
GP4_IMPL(0x00451d40, FUN_00451d40,
    "regs(arg0:ptr[0x20]:{0:u8{=0x61}}) -> (eax); gfields={0x00a05c28:u32{=1},0x00a05c30:u32{=0},0x00a05c38:u32{=0},"
    "0x00a05c2c:u32{=0},0x00a05c3c:u32{=0},0x00a03608:u32{=0x40},0x00a03a1c:u32{=1},0x00a03a18:u32{=0x9edc80},"
    "0x00a03a20:ptr[0x90]:{0:u8{=0x61},0x80:u32{=0xffffffff}},"
    "0x009edc80:ptr[0x200]:{0:u32{=4},4:u32{=0,1,2,3},8*12/4:f32{=-2.0,0.0,1.0,3.0,5.0},0x38*48/2:u16[0..3]},"
    "0x009edc84:u32{=0x200},0x009edc8c:u32{=9},0x009edc90:u32{=0x7f},0x009edc98:u32{=0x1000}}")
