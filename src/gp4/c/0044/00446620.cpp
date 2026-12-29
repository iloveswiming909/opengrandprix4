#include <gp4/gp4.h>

#pragma pack(push, 1)
struct ClipPlaneSet_00446620 {
    float Plane[6][4];         // a, b, c, d per plane; this test reads the first five
    int32_t CornerPair[5][2];  // per plane: the box corner tested second, the box corner tested first
};
#pragma pack(pop)

#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)
#define DAT_009f1800 GP4_ARRAY(uint8_t, 0x009f1800)

// 0 = outside, 1 = straddles a plane, otherwise fully inside (2 for the sphere, 5 for the box).
// *cursor follows the pointer the original leaves in ecx, which callers pass on.
static __declspec(noinline) int TestSphereOrBox(const ClipPlaneSet_00446620* planes, const float* radius, const float* center,
                                                const float* boxMin, const float* boxMax, uint32_t* cursor) {
    int result = 2;
    if (boxMax == 0) {
        if (planes == 0) {
            return result;
        }
        *cursor = (uint32_t)boxMin;
        if (boxMin != 0) {
            return 1;
        }
        for (uint32_t i = 0; i < 5; i++) {
            const float* p = planes->Plane[i];
            *cursor = (uint32_t)&p[1];
            float d = p[0] * center[0] + p[2] * center[2] + p[1] * center[1] + p[3];
            if (d > *radius) {
                return 0;
            }
            if (d > -*radius) {
                result = 1;
                DAT_009f1800[i] = 1;
            } else {
                DAT_009f1800[i] = 0;
            }
        }
        *cursor = (uint32_t)&planes->Plane[5][1];
        return result;
    }

    float corners[8][3];
    corners[0][0] = boxMin[0]; corners[0][1] = boxMin[1]; corners[0][2] = boxMin[2];
    corners[1][0] = boxMin[0]; corners[1][1] = boxMin[1]; corners[1][2] = boxMax[2];
    corners[2][0] = boxMin[0]; corners[2][1] = boxMax[1]; corners[2][2] = boxMin[2];
    corners[3][0] = boxMin[0]; corners[3][1] = boxMax[1]; corners[3][2] = boxMax[2];
    corners[4][0] = boxMax[0]; corners[4][1] = boxMin[1]; corners[4][2] = boxMin[2];
    corners[5][0] = boxMax[0]; corners[5][1] = boxMin[1]; corners[5][2] = boxMax[2];
    corners[6][0] = boxMax[0]; corners[6][1] = boxMax[1]; corners[6][2] = boxMin[2];
    corners[7][0] = boxMax[0]; corners[7][1] = boxMax[1]; corners[7][2] = boxMax[2];

    int state = 0;
    for (uint32_t i = 0; i < 5; i++) {
        const float* p = planes->Plane[i];
        *cursor = (uint32_t)&p[2];
        const float* a = corners[planes->CornerPair[i][0]];
        const float* b = corners[planes->CornerPair[i][1]];
        if (b[2] * p[2] + b[1] * p[1] + b[0] * p[0] + p[3] > DAT_005f0420) {
            state = 3;
        } else if (a[2] * p[2] + a[1] * p[1] + a[0] * p[0] + p[3] > DAT_005f0420) {
            state = 4;
        } else {
            state = 5;
        }
        if (state == 3) {
            return 0;
        }
        if (state == 4) {
            state = 1;
        }
    }
    *cursor = (uint32_t)&planes->Plane[5][2];
    return state;
}

// Tests a sphere (boxMax null) or an axis-aligned box against five clip planes of a view frustum.
// Arguments: planes, radius, centre, boxMin, boxMax.
// Spec: a box without boxMin or without planes faults in the original, and no caller passes one. The null pointers
// are drawn independently and rarely, and the seed fixes a draw without that pair.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00446620
void __cdecl ViewFrustum_TestSphereOrBox(gp4::Regs* r) {
    uint32_t cursor = r->ecx;
    r->eax = (uint32_t)TestSphereOrBox(GP4_REGS_ARG(0, const ClipPlaneSet_00446620*), GP4_REGS_ARG(1, const float*),
                                       GP4_REGS_ARG(2, const float*), GP4_REGS_ARG(3, const float*),
                                       GP4_REGS_ARG(4, const float*), &cursor);
    r->ecx = cursor;
}
GP4_IMPL(0x00446620, ViewFrustum_TestSphereOrBox, "regs(ecx:u32, arg0:u32{=0,0xa10000,0xa10000,0xa10000,0xa10000,0xa10000,0xa10000,0xa10000,0xa10000,0xa10000,0xa10000,0xa10000,0xa10000,0xa10000,0xa10000,0xa10000,0xa10000,0xa10000,0xa10000,0xa10000}, arg1:ptr[8]:f32{1.0,1000.0,1e8}, arg2:ptr[16]:f32, arg3:u32{=0,0xa10100,0xa10100,0xa10100,0xa10100,0xa10100,0xa10100,0xa10100,0xa10100,0xa10100,0xa10100,0xa10100,0xa10100,0xa10100,0xa10100,0xa10100,0xa10100,0xa10100,0xa10100,0xa10100}, arg4:u32{=0xa10200,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}) -> (eax, ecx); pop=0; cases=200; seed=2; gfields={0x00a10000*20/4:f32, 0x00a10060*10/4:i32[0..7], 0x00a10100*3/4:f32, 0x00a10200*3/4:f32}")
