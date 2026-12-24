#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct CarModelBounds_00458110 {
    uint8_t Unknown00[0x1b0];
    uint32_t Count1b0;
    uint8_t* Records1b4;       // array of 0x34-byte records
};
#pragma pack(pop)

static inline float F32_00458110(uint32_t bits) {
    return *reinterpret_cast<float*>(&bits);
}

// Computes the min/max bounds over the six floats at +0x14..+0x28 of the indexed 0x3c-byte
// vertex records referenced by each active 0x34-byte model record.
// FUNCTION: GP4 0x00458110
void __fastcall FUN_00458110(CarModelBounds_00458110* self, void* /*edx*/, float* outMin3, float* outMax3) {
    uint32_t count = self->Count1b0;
    float min1 = 3.4028235e+38f;
    float min2 = 3.4028235e+38f;
    float min3 = 3.4028235e+38f;
    float max1 = -3.4028235e+38f;
    float max2 = -3.4028235e+38f;
    float max3 = GP4_GLOBAL(float, 0x005f0564);

    if (count != 0) {
        const uint8_t* rec = self->Records1b4;
        do {
            if (*reinterpret_cast<const uint32_t*>(rec + 0x14) != 0) {
                const uint32_t index = *reinterpret_cast<const uint32_t*>(rec + 0xc);
                const uint8_t* holder = *reinterpret_cast<uint8_t* const*>(rec + 8);
                const uint8_t* values = *reinterpret_cast<uint8_t* const*>(holder + 4) + index * 0x3c;
                const float v14 = *reinterpret_cast<const float*>(values + 0x14);
                const float v18 = *reinterpret_cast<const float*>(values + 0x18);
                const float v1c = *reinterpret_cast<const float*>(values + 0x1c);
                const float v20 = *reinterpret_cast<const float*>(values + 0x20);
                const float v24 = *reinterpret_cast<const float*>(values + 0x24);
                const float v28 = *reinterpret_cast<const float*>(values + 0x28);

                uint32_t sw = gp4::x87::fcom(gp4::x87::ext_f32(min1), gp4::x87::ext_f32(v14)) & 0x500u;
                if (sw == 0 || sw == 0x500u) min1 = v14;
                sw = gp4::x87::fcom(gp4::x87::ext_f32(min2), gp4::x87::ext_f32(v18)) & 0x500u;
                if (sw == 0 || sw == 0x500u) min2 = v18;
                sw = gp4::x87::fcom(gp4::x87::ext_f32(min3), gp4::x87::ext_f32(v1c)) & 0x500u;
                if (sw == 0 || sw == 0x500u) min3 = v1c;
                if ((gp4::x87::fcom(gp4::x87::ext_f32(max1), gp4::x87::ext_f32(v20)) & 0x4100u) != 0) max1 = v20;
                if ((gp4::x87::fcom(gp4::x87::ext_f32(max2), gp4::x87::ext_f32(v24)) & 0x4100u) != 0) max2 = v24;
                if ((gp4::x87::fcom(gp4::x87::ext_f32(max3), gp4::x87::ext_f32(v28)) & 0x4100u) != 0) max3 = v28;
            }
            rec += 0x34;
            count--;
        } while (count != 0);
    }

    outMin3[0] = min1;
    outMin3[1] = min2;
    outMin3[2] = min3;
    outMax3[0] = max1;
    outMax3[1] = max2;
    outMax3[2] = max3;
}
GP4_IMPL(0x00458110, FUN_00458110, "thiscall(ptr[0x1b8]:{0x1b0:u32{=0,0,1,2,3}, 0x1b4:ptr[0x9c]:{0x8*3/0x34:ptr[8]:{4:ptr[0x100]:{0x14*4/0x3c:f32, 0x18*4/0x3c:f32, 0x1c*4/0x3c:f32, 0x20*4/0x3c:f32, 0x24*4/0x3c:f32, 0x28*4/0x3c:f32}}, 0xc*3/0x34:u32[0..3], 0x14*3/0x34:u32{=0,1,1,1}}}, ptr[0xc]:f32, ptr[0xc]:f32) -> void")

// Lane A2 item-49 retry: nested car-model record layout and exact x87 compare polarity.
