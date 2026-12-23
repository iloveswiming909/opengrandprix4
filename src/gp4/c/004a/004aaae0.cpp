#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Vec3_004aaae0 { float X, Y, Z; };
struct Matrix_004aaae0 { float M[4][4]; };
#pragma pack(pop)

// Projects a bounding box to screen space. Builds the 8 corners of the
// bbMin/bbMax box in the static vector4 array at 0x00a64ea0 (on first use it
// registers the destructor stub 0x004aaeb0 with the CRT's atexit, 0x005daa79),
// transforms each {x,y,z,1} corner in place by the D3DX thunk 0x0055c265 with
// mObj (the record's +0x374 world matrix) then mView, and projects through
// mProj: perspective divide, viewport scale by the resolution at
// 0x00a532bc/0x00a532c0 times 0x005f0424, x/y re-centred around 0x005f0428.
// outMin/outMax accumulate the min/max of the projected x and y and of BOTH
// the view-space and the projected z. Note the original writes bbMin->X into
// corner 7's z (not bbMin->Z); the view-space z of corners 1 and 7 is kept and
// returned in st0 as (z7 + z1) * 0x005f0424 (a depth midpoint). eax keeps the
// residual status word of the last fcomp (& 0x4100), which the caller merges
// into its own status word with fnstsw ax.
// FUNCTION: GP4 0x004aaae0
static __declspec(noinline) void Body_004aaae0(gp4::Regs* r, const Vec3_004aaae0* bbMin, const Vec3_004aaae0* bbMax,
                                               Matrix_004aaae0 mObj, Matrix_004aaae0 mView, Matrix_004aaae0 mProj,
                                               Vec3_004aaae0* outMin, Vec3_004aaae0* outMax,
                                               float* z1Out, float* z7Out) {
    using namespace gp4::x87;
    outMin->X = outMin->Y = outMin->Z = 3.4028235e+38f;
    outMax->X = outMax->Y = outMax->Z = -3.4028235e+38f;
    const uint8_t init = GP4_GLOBAL(uint8_t, 0x00a64e98);
    if ((init & 1) == 0) {
        GP4_GLOBAL(uint8_t, 0x00a64e98) = static_cast<uint8_t>(init | 1);
        gp4::cdecl_<0x005daa79, int32_t>(0x004aaeb0);   // atexit(FUN_004aaeb0)
    }
    const Vec3_004aaae0* a = bbMin;
    const Vec3_004aaae0* b = bbMax;
    Vec3_004aaae0* mn = outMin;
    Vec3_004aaae0* mx = outMax;
    float* verts = GP4_ARRAY(float, 0x00a64ea0);
    verts[0] = a->X;  verts[1] = b->Y;  verts[2] = b->Z;  verts[3] = 1.0f;
    verts[4] = b->X;  verts[5] = b->Y;  verts[6] = b->Z;  verts[7] = 1.0f;
    verts[8] = b->X;  verts[9] = a->Y;  verts[10] = b->Z; verts[11] = 1.0f;
    verts[12] = a->X; verts[13] = a->Y; verts[14] = b->Z; verts[15] = 1.0f;
    verts[16] = a->X; verts[17] = b->Y; verts[18] = a->Z; verts[19] = 1.0f;
    verts[20] = b->X; verts[21] = b->Y; verts[22] = a->Z; verts[23] = 1.0f;
    verts[24] = b->X; verts[25] = a->Y; verts[26] = a->Z; verts[27] = 1.0f;
    verts[28] = a->X; verts[29] = a->Y; verts[30] = a->X; verts[31] = 1.0f;
    uint32_t eaxOut = 0;
    const uint32_t width = GP4_GLOBAL(uint32_t, 0x00a532bc);
    const uint32_t height = GP4_GLOBAL(uint32_t, 0x00a532c0);
    const float scale = GP4_GLOBAL(float, 0x005f0424);
    const float one = GP4_GLOBAL(float, 0x005f0428);
    float z1 = 0.0f, z7 = 0.0f;
    for (int i = 0; i < 8; ++i) {
        float* v = verts + i * 4;
        gp4::stdcall_<0x0055c265, int32_t>(v, v, &mObj);
        gp4::stdcall_<0x0055c265, int32_t>(v, v, &mView);
        if (i == 1) {
            z1 = v[2];
        } else if (i == 7) {
            z7 = v[2];
        }
        if (v[2] < mn->Z) mn->Z = v[2];
        if (mx->Z < v[2]) mx->Z = v[2];
        const Ext x = ext_f32(v[0]);
        const Ext y = ext_f32(v[1]);
        const Ext z = ext_f32(v[2]);
        const Ext invw = ext_f32(one) /
            (ext_f32(mProj.M[0][3]) * x + ext_f32(mProj.M[2][3]) * z +
             ext_f32(mProj.M[1][3]) * y + ext_f32(mProj.M[3][3]));
        const Ext nx = ext_f32(mProj.M[2][0]) * z + ext_f32(mProj.M[1][0]) * y +
                       ext_f32(mProj.M[0][0]) * x + ext_f32(mProj.M[3][0]);
        v[0] = narrow_f32((nx * invw + ext_f32(one)) *
                          (ext_i64(static_cast<int64_t>(width)) * ext_f32(scale)));
        const Ext ny = ext_f32(mProj.M[2][1]) * z + ext_f32(mProj.M[1][1]) * y +
                       ext_f32(mProj.M[0][1]) * x + ext_f32(mProj.M[3][1]);
        v[1] = narrow_f32((ext_f32(one) - ny * invw) *
                          (ext_i64(static_cast<int64_t>(height)) * ext_f32(scale)));
        const Ext nz = ext_f32(mProj.M[2][2]) * z + ext_f32(mProj.M[1][2]) * y +
                       ext_f32(mProj.M[0][2]) * x + ext_f32(mProj.M[3][2]);
        v[2] = narrow_f32(nz * invw);
        if (v[0] < mn->X) mn->X = v[0];
        if (mx->X < v[0]) mx->X = v[0];
        if (v[1] < mn->Y) mn->Y = v[1];
        if (mx->Y < v[1]) mx->Y = v[1];
        if (v[2] < mn->Z) mn->Z = v[2];
        const uint16_t sw = fcom(ext_f32(v[2]), ext_f32(mx->Z));
        if ((sw & 0x4100) == 0) mx->Z = v[2];
        eaxOut = sw & 0x4100;
    }
    *z1Out = z1;
    *z7Out = z7;
    r->eax = eaxOut;
    set_out_st(r, 0, (ext_f32(z7) + ext_f32(z1)) * ext_f32(scale));
}

// Wide regs entry (52 stack arguments): copy inputs out of the adapter slots and forward
// to a noinline body, then write the three caller-owned slots the original reuses. The
// GP4_REGS_ARG writes are in this entry frame, where the macro's frame-base arithmetic is valid.
void __cdecl R2_ProjectBoundingBox(gp4::Regs* r) {
    const Vec3_004aaae0* bbMin = GP4_REGS_ARG(0, const Vec3_004aaae0*);
    const Vec3_004aaae0* bbMax = GP4_REGS_ARG(1, const Vec3_004aaae0*);
    const Matrix_004aaae0& mObj = *reinterpret_cast<const Matrix_004aaae0*>(GP4_REGS_ARG_SLOT(2));
    const Matrix_004aaae0& mView = *reinterpret_cast<const Matrix_004aaae0*>(GP4_REGS_ARG_SLOT(18));
    const Matrix_004aaae0& mProj = *reinterpret_cast<const Matrix_004aaae0*>(GP4_REGS_ARG_SLOT(34));
    Vec3_004aaae0* outMin = GP4_REGS_ARG(50, Vec3_004aaae0*);
    Vec3_004aaae0* outMax = GP4_REGS_ARG(51, Vec3_004aaae0*);
    float z1 = 0.0f, z7 = 0.0f;
    Body_004aaae0(r, bbMin, bbMax, mObj, mView, mProj, outMin, outMax, &z1, &z7);
    GP4_WRITE_REGS_ARG(0, float, z1);       // corner 1's view-space z
    GP4_WRITE_REGS_ARG(50, uint32_t, 8);    // the loop counter after all eight corners
    GP4_WRITE_REGS_ARG(51, float, z7);      // corner 7's view-space z
}
GP4_IMPL(0x004aaae0, R2_ProjectBoundingBox,
         "regs(arg0:ptr[0xc]:f32, arg1:ptr[0xc]:f32, "
         "arg2:f32[-1000..1000], arg3:f32[-1000..1000], arg4:f32[-1000..1000], arg5:f32[-1000..1000], "
         "arg6:f32[-1000..1000], arg7:f32[-1000..1000], arg8:f32[-1000..1000], arg9:f32[-1000..1000], "
         "arg10:f32[-1000..1000], arg11:f32[-1000..1000], arg12:f32[-1000..1000], arg13:f32[-1000..1000], "
         "arg14:f32[-1000..1000], arg15:f32[-1000..1000], arg16:f32[-1000..1000], arg17:f32[-1000..1000], "
         "arg18:f32[-1000..1000], arg19:f32[-1000..1000], arg20:f32[-1000..1000], arg21:f32[-1000..1000], "
         "arg22:f32[-1000..1000], arg23:f32[-1000..1000], arg24:f32[-1000..1000], arg25:f32[-1000..1000], "
         "arg26:f32[-1000..1000], arg27:f32[-1000..1000], arg28:f32[-1000..1000], arg29:f32[-1000..1000], "
         "arg30:f32[-1000..1000], arg31:f32[-1000..1000], arg32:f32[-1000..1000], arg33:f32[-1000..1000], "
         "arg34:f32[-1000..1000], arg35:f32[-1000..1000], arg36:f32[-1000..1000], arg37:f32[-1000..1000], "
         "arg38:f32[-1000..1000], arg39:f32[-1000..1000], arg40:f32[-1000..1000], arg41:f32[-1000..1000], "
         "arg42:f32[-1000..1000], arg43:f32[-1000..1000], arg44:f32[-1000..1000], arg45:f32[-1000..1000], "
         "arg46:f32[-1000..1000], arg47:f32[-1000..1000], arg48:f32[-1000..1000], arg49:f32[-1000..1000], "
         "arg50:ptr[0xc]:f32, arg51:ptr[0xc]:f32) -> (st0, eax); "
         "gfields={0x00a64e98:u8{=0,1}, 0x00a532bc:u32{=640,800,1024,1600}, 0x00a532c0:u32{=480,600,768,1200}}")
