#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00470e10 {
    uint8_t Unknown00[0xcbc];
    uint32_t MatrixCbc[16];
};
#pragma pack(pop)

// Copies the source matrix (the argument, or this+0xcbc when it is null) to a local,
// transforms the three constant vectors {0,0.25,1.5}, {0,0.25,-1} and {0,1,0} in place
// by it through 0x0055bdef (zeroing matrix elements 12..14 before the third transform),
// then calls 0x0055d435 with the first stack argument and those vectors.
// FUNCTION: GP4 0x00470e10
int32_t __fastcall FUN_00470e10(Unknown_00470e10* self, void* /*edx*/, float* outMatrix, const uint32_t* srcMatrix) {
    float vec24[3] = {0.0f, 0.25f, 1.5f};
    float vec18[3] = {0.0f, 0.25f, -1.0f};
    float vec0c[3] = {0.0f, 1.0f, 0.0f};
    uint32_t matrix[16];
    const uint32_t* src = srcMatrix != nullptr ? srcMatrix : self->MatrixCbc;
    for (int i = 0; i < 16; ++i) {
        matrix[i] = src[i];
    }
    gp4::stdcall_<0x0055bdef, int32_t>(vec24, vec24, matrix);
    gp4::stdcall_<0x0055bdef, int32_t>(vec18, vec18, matrix);
    matrix[12] = 0;
    matrix[13] = 0;
    matrix[14] = 0;
    gp4::stdcall_<0x0055bdef, int32_t>(vec0c, vec0c, matrix);
    return gp4::stdcall_<0x0055d435, int32_t>(outMatrix, vec24, vec18, vec0c);
}
GP4_IMPL(0x00470e10, FUN_00470e10, "thiscall(ptr[0xcfc]:bytes, ptr[0x40]:bytes, nptr[0x40]:bytes) -> i32")
