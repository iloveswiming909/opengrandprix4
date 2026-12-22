#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_0048a5c0 {
    uint8_t Unknown00[0x30];
    float Value30[25];
    uint8_t Unknown94[0x50];
    uint8_t StepE4[25];
    uint8_t Unknownfd[3];
    float Blend100[25];
};
#pragma pack(pop)

// FUNCTION: GP4 0x0048a5c0
int32_t __fastcall FUN_0048a5c0(Unknown_0048a5c0* self, void* /*edx*/, float scale, int32_t noClamp) {
    int32_t result;  // eax: left as on entry when nothing is done, upper half zero after the loop
    if (scale < GP4_GLOBAL(float, 0x005f0428)) {
        const uint8_t flag = (uint8_t)noClamp;
        for (int i = 0; i < 25; ++i) {
            GP4_ARRAY(uint32_t, 0x00a4d460)[i] = *(uint32_t*)&self->Value30[i];
            GP4_ARRAY(uint8_t, 0x00a4d42c)[i] = self->StepE4[i];
            GP4_ARRAY(uint32_t, 0x00a4d3c8)[i] = *(uint32_t*)&self->Blend100[i];
            if (scale >= GP4_GLOBAL(float, 0x005f0420)) {
                gp4::x87::Ext value = gp4::x87::ext_f32(scale) * gp4::x87::ext_f32(self->Value30[i]);
                if (!flag) {
                    const uint32_t row = GP4_ARRAY(uint32_t, 0x006444d0)[i];
                    const uint32_t last = GP4_ARRAY(uint32_t, 0x00644294)[row] + row * 5;
                    const float limit = GP4_ARRAY(float, 0x00a4d5e8)[last];
                    if (gp4::x87::fcom(value, gp4::x87::ext_f32(limit)) & 0x4100)
                        value = gp4::x87::ext_f32(GP4_ARRAY(float, 0x00a4d5e8)[last]);
                }
                self->Value30[i] = gp4::x87::narrow_f32(value);
                const uint32_t row = *(uint8_t*)&GP4_ARRAY(uint32_t, 0x006444d0)[i];
                if (GP4_ARRAY(uint32_t, 0x00644294)[row] <= 1) {
                    self->StepE4[i] = 0;
                    self->Blend100[i] = gp4::x87::narrow_f32(value);
                    result = row;
                } else {
                    int n = GP4_ARRAY(uint32_t, 0x00644294)[row] - 1;
                    const float* key = &GP4_ARRAY(float, 0x00a4d5ec)[n + row * 5];
                    while (n != 0 && !(gp4::x87::fcom(value, gp4::x87::ext_f32(*key)) & 0x100)) {
                        --n;
                        --key;
                    }
                    self->StepE4[i] = (uint8_t)n;
                    self->Blend100[i] = 1.0f;
                    result = n != 0 ? 0x100 : 0;  // the last comparison's C0 bit
                }
            } else {
                const float value = -scale;
                self->Value30[i] = value;
                const uint32_t row = *(uint8_t*)&GP4_ARRAY(uint32_t, 0x006444d0)[i];
                if (GP4_ARRAY(uint32_t, 0x00644294)[row] <= 1) {
                    self->StepE4[i] = 0;
                    self->Blend100[i] = value;
                    result = row;
                } else {
                    int n = GP4_ARRAY(uint32_t, 0x00644294)[row] - 1;
                    const float* key = &GP4_ARRAY(float, 0x00a4d5ec)[n + row * 5];
                    while (n != 0 && !(gp4::x87::fcom(gp4::x87::ext_f32(value), gp4::x87::ext_f32(*key)) & 0x100)) {
                        --n;
                        --key;
                    }
                    self->StepE4[i] = (uint8_t)n;
                    self->Blend100[i] = 1.0f;
                    result = n != 0 ? 0x100 : 0;
                }
            }
        }
        GP4_GLOBAL(uint8_t, 0x00a4d694) = 1;
        return result;
    }
    // no value on this path: the original leaves eax as on entry apart from the compare's status word
}
GP4_IMPL(0x0048a5c0, FUN_0048a5c0, "thiscall(ptr[0x168]:{0x30*25/4:f32{=-2.0,-0.5,0.0,0.25,1.0,3.0},0xe4*25/1:u8,0x100*25/4:f32}, f32{=-2.0,-0.5,-0.0,0.0,0.2,0.5,1.0,2.0}, i32{=0,1,0x100}) -> void; gfields={0x006444d0*25/4:u32{=0,1,2,3,4}, 0x00644294*5/4:u32{=0,1,2,3,4,5}, 0x00a4d5ec*25/4:f32{=-2.0,-0.5,0.0,0.25,0.5,1.0,2.0,3.0}}")
