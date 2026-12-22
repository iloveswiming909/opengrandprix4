#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_0048ae60 {
    uint8_t Unknown000[0x344];
    float UpAxisX344;        // matrix element at +0x344 (row 1, first column)
    uint8_t Unknown348[0x34c - 0x348];
    float UpAxisZ34c;        // matrix element at +0x34c (row 1, third column)
    uint8_t Unknown350[0x4a14 - 0x350];
    float Field4a14;
    uint8_t Unknown4a18[0x4a1c - 0x4a18];
    float AngleOffset4a1c;
};
#pragma pack(pop)

typedef gp4::x87::Ext Ext;

// Builds rows of the output 4x4 matrix: the angle comes from fpatan of the
// record fields at self + index*0x2a0 + 0x358/0x35c (or the zero global when
// constantAngle is set), reduced by the field at +0x4a1c; the third row is
// then adjusted by index (18/22 negated scaled field and -angle+f4, 20/24
// angle-f4), scaled, and wrapped by the +0x5f0428 global when below zero.
// f4 is the zero global, or FUN_005da930(sqrt(upX^2 + upZ^2)) on the
// constantAngle==0 && skipCallee==0 path, where the angle is also reloaded
// from its f32 slot.
// FUNCTION: GP4 0x0048ae60
void __fastcall FUN_0048ae60(Unknown_0048ae60* self, void* /*edx*/, int32_t index, int32_t constantAngle, int32_t /*unused*/, float* outMatrix, int32_t skipCallee) {
    using namespace gp4::x87;
    Ext angle;
    if (constantAngle != 0) {
        angle = ext_f32(GP4_GLOBAL(float, 0x005f0420));
    } else {
        const uint8_t* rec = reinterpret_cast<const uint8_t*>(self) + index * 0x2a0;
        float y = *reinterpret_cast<const float*>(rec + 0x35c);
        float x = *reinterpret_cast<const float*>(rec + 0x358);
        angle = fpatan(ext_f32(y), ext_f32(x));
    }
    Ext reduced = angle - ext_f32(self->AngleOffset4a1c);
    float reducedF32 = narrow_f32(reduced);
    float scaledF32 = narrow_f32(ext_f32(self->Field4a14) * ext_f32(GP4_GLOBAL(float, 0x005f0970)));

    Ext other;
    Ext mainAngle = reduced;
    if (constantAngle == 0 && skipCallee == 0) {
        Ext upX = ext_f32(self->UpAxisX344);
        Ext upZ = ext_f32(self->UpAxisZ34c);
        float lenF32 = narrow_f32(fsqrt(upZ * upZ + upX * upX));
        gp4::Regs c{};
        c.st_in = 1;
        set_in_st(c, 0, ext_f32(lenF32));
        c.st_out = 1;
        gp4::call_regs(0x005da930, c);
        float otherF32 = narrow_f32(out_st(c, 0));
        mainAngle = ext_f32(reducedF32);
        other = ext_f32(otherF32);
    } else {
        other = ext_f32(GP4_GLOBAL(float, 0x005f0420));
    }

    Ext result;
    float scaledFinal = scaledF32;
    if (index == 0x12 || index == 0x16) {
        scaledFinal = narrow_f32(fchs(ext_f32(scaledF32)));
        result = other + fchs(mainAngle);
    } else if (index == 0x14 || index == 0x18) {
        result = mainAngle - other;
    } else {
        result = mainAngle;
    }
    result = result * ext_f32(GP4_GLOBAL(float, 0x005f094c));
    uint16_t sw = fcom(result, ext_f32(GP4_GLOBAL(float, 0x005f0420)));
    if ((sw & 0x500) == 0x100) {
        result = result + ext_f32(GP4_GLOBAL(float, 0x005f0428));
    }

    outMatrix[0] = 1.0f;
    outMatrix[1] = 0.0f;
    outMatrix[2] = 0.0f;
    outMatrix[3] = 0.0f;
    outMatrix[4] = 0.0f;
    outMatrix[5] = 1.0f;
    outMatrix[6] = 0.0f;
    outMatrix[7] = 0.0f;
    outMatrix[8] = narrow_f32(result);
    outMatrix[9] = scaledFinal;
    outMatrix[10] = 1.0f;
    outMatrix[11] = 0.0f;
    outMatrix[12] = 0.0f;
    outMatrix[13] = 0.0f;
    outMatrix[14] = 0.0f;
    outMatrix[15] = 1.0f;
}
GP4_IMPL(0x0048ae60, FUN_0048ae60, "thiscall(ptr[0x4a20]:f32[-1..1], i32{=0,18,19,20,21,22,23,24,25}, i32{=0,1}, i32, ptr[0x40]:bytes, i32{=0,1}) -> void")
