#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_004cb6c0_Record {
    uint32_t Words[0x2a];
};
#pragma pack(pop)

#define DAT_005f0a38 GP4_GLOBAL(float, 0x005f0a38)
#define DAT_005f0d74 GP4_GLOBAL(float, 0x005f0d74)

// Copies record `index` (0xa8 bytes) of the table returned by 0x0051ade3 to `out`, then replaces the
// integer fields +0x10..+0x24 and +0x08 (unsigned) with their value scaled by the two float constants
// 0x005f0a38 and 0x005f0d74.
// FUNCTION: GP4 0x004cb6c0
void __stdcall Standings_CopyRecord(int32_t index, Unknown_004cb6c0_Record* out) {
    uint8_t* base = reinterpret_cast<uint8_t*>(gp4::cdecl_<0x0051ade3, int32_t>());
    const Unknown_004cb6c0_Record* src = reinterpret_cast<const Unknown_004cb6c0_Record*>(base + index * 0xa8);
    for (int i = 0; i < 0x2a; i++) {
        out->Words[i] = src->Words[i];
    }
    using namespace gp4::x87;
    float* o = reinterpret_cast<float*>(out->Words);
    o[4] = narrow_f32(ext_i32(static_cast<int32_t>(src->Words[4])) * ext_f32(DAT_005f0a38) * ext_f32(DAT_005f0d74));
    o[5] = narrow_f32(ext_i32(static_cast<int32_t>(src->Words[5])) * ext_f32(DAT_005f0a38) * ext_f32(DAT_005f0d74));
    o[6] = narrow_f32(ext_i32(static_cast<int32_t>(src->Words[6])) * ext_f32(DAT_005f0a38) * ext_f32(DAT_005f0d74));
    o[7] = narrow_f32(ext_i32(static_cast<int32_t>(src->Words[7])) * ext_f32(DAT_005f0a38) * ext_f32(DAT_005f0d74));
    o[8] = narrow_f32(ext_i32(static_cast<int32_t>(src->Words[8])) * ext_f32(DAT_005f0a38) * ext_f32(DAT_005f0d74));
    o[9] = narrow_f32(ext_i32(static_cast<int32_t>(src->Words[9])) * ext_f32(DAT_005f0a38) * ext_f32(DAT_005f0d74));
    o[2] = narrow_f32(ext_i64(static_cast<int64_t>(src->Words[2])) * ext_f32(DAT_005f0a38) * ext_f32(DAT_005f0d74));
}
GP4_IMPL(0x004cb6c0, Standings_CopyRecord, "stdcall(i32{=0}, ptr[0x100]:bytes) -> void")
