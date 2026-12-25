#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Source_0046c8e0 {
    float Position00[3];
    float Offset0c[3];
    float Offset18[3];
    float Offset24[3];
    uint8_t Unknown30[4];
    uint8_t Scatter34;
};
struct Slot_0046c8e0 {
    float Position00[3];
    int32_t State0c;   // -1 = idle
    uint32_t Timer10;
    float Unknown14;
};
struct Unknown_0046c8e0 {
    uint8_t Unknown00[0x30];
    Slot_0046c8e0 Slots30[50];
};
#pragma pack(pop)

// Starts the first idle timed slot at the source position, either shifted by Offset24 or randomly scattered.
// FUNCTION: GP4 0x0046c8e0
void __fastcall FUN_0046c8e0(Unknown_0046c8e0* self, void* /*edx*/, const Source_0046c8e0* src) {
    using namespace gp4::x87;
    float x = src->Position00[0];
    float y = src->Position00[1];
    float z = src->Position00[2];
    if (src->Scatter34 == 1) {
        Ext side = ext_i32(gp4::cdecl_<0x005db0e7, int>()) * ext_f32(GP4_GLOBAL(float, 0x005f04e0));
        if ((fcom(side, ext_f32(GP4_GLOBAL(float, 0x005f0784))) & 0x500) == 0x100) {
            x = narrow_f32(ext_f32(x) - (ext_f32(src->Offset18[0]) + ext_f32(src->Offset0c[0])));
            y = narrow_f32(ext_f32(y) - (ext_f32(src->Offset18[1]) + ext_f32(src->Offset0c[1])));
        }
        if ((fcom(side, ext_f32(GP4_GLOBAL(float, 0x005f0780))) & 0x4100) == 0) {
            x = narrow_f32(ext_f32(src->Offset18[0]) + ext_f32(src->Offset0c[0]) + ext_f32(x));
            y = narrow_f32(ext_f32(src->Offset18[1]) + ext_f32(src->Offset0c[1]) + ext_f32(y));
        }
        Ext scale = ext_i32(gp4::cdecl_<0x005db0e7, int>()) * ext_f32(GP4_GLOBAL(float, 0x005f04e0));
        float jitter = narrow_f32((fabs(ext_f32(src->Offset18[2])) + fabs(ext_f32(src->Offset0c[2]))) * scale *
                                  ext_f32(GP4_GLOBAL(float, 0x005f0424)));
        if (gp4::cdecl_<0x005db0e7, int>() < 0x3fff)
            z = narrow_f32(ext_f32(z) + ext_f32(jitter));
        else
            z = narrow_f32(ext_f32(z) - ext_f32(jitter));
    } else {
        x = narrow_f32(ext_f32(src->Offset24[0]) + ext_f32(x));
        y = narrow_f32(ext_f32(src->Offset24[1]) + ext_f32(y));
        z = narrow_f32(ext_f32(src->Offset24[2]) + ext_f32(z));
    }
    for (int i = 0; i < 50; i++) {
        Slot_0046c8e0* s = &self->Slots30[i];
        if (s->State0c == -1) {
            s->Position00[0] = x;
            s->State0c = 0;
            s->Unknown14 = 1.0f;
            s->Position00[1] = y;
            s->Timer10 = 0;
            s->Position00[2] = z;
            return;
        }
    }
}
GP4_IMPL(0x0046c8e0, FUN_0046c8e0, "thiscall(ptr[0x4e0]:{0*0x4e0/1:u8, 0x3c*50/0x18:u32{=0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0xffffffff}}, ptr[0x38]:{0*12/4:f32{=0.0,1.0,-1.0,3.5,-7.25,0.001,12345.678,1073741824.0,9.3e-10}, 0x34:u8{=0,1}}) -> void")
