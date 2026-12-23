#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Matrix4x4_004845c0 {
    float m[4][4];
};
#pragma pack(pop)

static inline void SetDiagonal(Matrix4x4_004845c0* out) {
    out->m[0][0] = 1.0f; out->m[0][1] = 0.0f; out->m[0][2] = 0.0f; out->m[0][3] = 0.0f;
    out->m[1][0] = 0.0f; out->m[1][1] = 1.0f; out->m[1][2] = 0.0f; out->m[1][3] = 0.0f;
    out->m[2][0] = 0.0f; out->m[2][1] = 0.0f; out->m[2][2] = 1.0f; out->m[2][3] = 0.0f;
    out->m[3][0] = 0.0f; out->m[3][1] = 0.0f; out->m[3][2] = 0.0f; out->m[3][3] = 1.0f;
}

// Constructs one matrix through the sixteen-element setter at 0x00485000, with a diagonal of
// (x, 1, z, 1).
static inline void ConstructDiagonal(Matrix4x4_004845c0* out, float x, float z) {
    gp4::thiscall_<0x00485000, void*>(out,
        x, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, z, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f);
}

// Initialises the 25 consecutive 4x4 matrices at 0x00a4cc48: the first twelve are set to identity
// in place, the other thirteen go through 0x00485000 (identity, except the seventh and eleventh of
// those, which negate the X and Z axes).
// FUNCTION: GP4 0x004845c0
void __cdecl FUN_004845c0() {
    Matrix4x4_004845c0* matrices = GP4_ARRAY(Matrix4x4_004845c0, 0x00a4cc48);

    SetDiagonal(&matrices[0]);
    SetDiagonal(&matrices[1]);
    SetDiagonal(&matrices[2]);
    SetDiagonal(&matrices[3]);
    SetDiagonal(&matrices[4]);
    SetDiagonal(&matrices[5]);
    SetDiagonal(&matrices[6]);
    SetDiagonal(&matrices[7]);
    SetDiagonal(&matrices[8]);
    SetDiagonal(&matrices[9]);
    SetDiagonal(&matrices[10]);
    SetDiagonal(&matrices[11]);

    ConstructDiagonal(&matrices[12], 1.0f, 1.0f);
    ConstructDiagonal(&matrices[13], 1.0f, 1.0f);
    ConstructDiagonal(&matrices[14], 1.0f, 1.0f);
    ConstructDiagonal(&matrices[15], 1.0f, 1.0f);
    ConstructDiagonal(&matrices[16], 1.0f, 1.0f);
    ConstructDiagonal(&matrices[17], 1.0f, 1.0f);
    ConstructDiagonal(&matrices[18], -1.0f, -1.0f);
    ConstructDiagonal(&matrices[19], 1.0f, 1.0f);
    ConstructDiagonal(&matrices[20], 1.0f, 1.0f);
    ConstructDiagonal(&matrices[21], 1.0f, 1.0f);
    ConstructDiagonal(&matrices[22], -1.0f, -1.0f);
    ConstructDiagonal(&matrices[23], 1.0f, 1.0f);
    ConstructDiagonal(&matrices[24], 1.0f, 1.0f);
}
GP4_IMPL(0x004845c0, FUN_004845c0, "cdecl() -> void")
