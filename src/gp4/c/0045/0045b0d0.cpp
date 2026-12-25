#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_0045b0d0_Tables {
    uint8_t* Records00;  // 0x14-byte records
    uint8_t* Records04;  // 0x3c-byte records
    uint8_t* Records08;  // 0x94-byte records
};
struct Unknown_0045b0d0 {
    uint8_t Unknown00[8];
    Unknown_0045b0d0_Tables* Tables08;
    int32_t Index0c;
};
#pragma pack(pop)

// Stores three floats at the head of record Index, clears the +0x91 and +0x38 bytes, and sets bit 1 of
// the Index's flag record unless all three are 1.0.
// FUNCTION: GP4 0x0045b0d0
void __fastcall FUN_0045b0d0(Unknown_0045b0d0* self, void* /*edx*/, float x, float y, float z) {
    *reinterpret_cast<float*>(self->Tables08->Records08 + self->Index0c * 0x94) = gp4::x87::to_f32(x);
    *reinterpret_cast<float*>(self->Tables08->Records08 + self->Index0c * 0x94 + 4) = gp4::x87::to_f32(y);
    *reinterpret_cast<float*>(self->Tables08->Records08 + self->Index0c * 0x94 + 8) = gp4::x87::to_f32(z);
    self->Tables08->Records08[self->Index0c * 0x94 + 0x91] = 0;
    self->Tables08->Records04[self->Index0c * 0x3c + 0x38] = 0;
    int index = self->Index0c;
    Unknown_0045b0d0_Tables* tables = self->Tables08;
    const uint32_t* v = reinterpret_cast<const uint32_t*>(tables->Records08 + index * 0x94);
    if (v[0] == 0x3f800000 && v[1] == 0x3f800000 && v[2] == 0x3f800000) {
        *reinterpret_cast<uint32_t*>(tables->Records00 + index * 0x14) &= ~2u;
    } else {
        *reinterpret_cast<uint32_t*>(tables->Records00 + index * 0x14) |= 2u;
    }
}
GP4_IMPL(0x0045b0d0, FUN_0045b0d0, "thiscall(ptr[0x40]:{8:ptr[0x10]:{0:ptr[0x100]:bytes, 4:ptr[0x100]:bytes, 8:ptr[0x300]:bytes}, 0xc:i32[0..3]}, f32{=1.0,0.5}, f32{=1.0,2.0}, f32{=1.0,-1.0}) -> void")
