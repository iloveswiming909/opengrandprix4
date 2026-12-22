#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

using gp4::x87::Ext;
using gp4::x87::ext;
using gp4::x87::ext_f32;
using gp4::x87::ext_i32;
using gp4::x87::ext_i64;
using gp4::x87::ext_one;
using gp4::x87::narrow_f32;

#pragma pack(push, 1)
struct FanFill_004afbd0 {
    uint8_t  Pad00[8];
    uint8_t  Flag08;                     // +0x08 selects a colour path; both sides agree
    uint8_t  Pad09[0x3b];
    uint32_t Count44;                    // +0x44 fan width, FILD qword (unsigned)
    uint32_t Ext48;                      // +0x48 fan height, FILD qword (unsigned)
    uint8_t  Pad4c[8];
    uint8_t  Mode54;                     // +0x54 ==1 fixed quad; >=2 fan of segments
    uint8_t  Pad55[3];
    IDirect3DVertexBuffer8* Buffer58;    // +0x58 locked, filled, unlocked
};
#pragma pack(pop)

// Locks Buffer58 and writes 28-byte {x, y, 1.0, 1.0, color, u, v} vertices. Mode54 == 1
// writes a fixed 6-vertex quad; otherwise Mode54 is the segment count: each of
// nseg = ftol(sqrt(n)) rings emits quot = n/nseg six-vertex strips. The texU value is
// consumed by the fcos path (fxch st(1) + fstp), so the u/v fadds read the B and A
// accumulator slots, not texU. The fan loop grows the x87 stack by two entries per
// inner iteration, overflowing the 8-deep stack for quot >= 3, so only 1 and 2 are
// valid inputs.
// FUNCTION: GP4 0x004afbd0
int __fastcall VertexBuffer_WriteQuads(FanFill_004afbd0* self) {
    IDirect3DVertexBuffer8* vb = self->Buffer58;
    uint8_t* pb = 0;
    const HRESULT_ hr = vb->Lock(0, 0, &pb, 0);
    if (hr < 0)
        return hr;

    const float d420 = GP4_GLOBAL(float, 0x005f0420);
    const float d424 = GP4_GLOBAL(float, 0x005f0424);
    const float d428 = GP4_GLOBAL(float, 0x005f0428);
    const float d4c  = GP4_GLOBAL(float, 0x005f0b4c);

    float* v = reinterpret_cast<float*>(pb);
    uint32_t* vi = reinterpret_cast<uint32_t*>(pb);

    if (self->Mode54 == 1) {
        const Ext countD = ext_i64(static_cast<int64_t>(self->Count44));
        const Ext valD   = ext_i64(static_cast<int64_t>(self->Ext48));
        const Ext fVar1  = ext_f32(d424) / countD;
        const float fA   = narrow_f32(fVar1);
        const Ext fVar5  = countD - ext_f32(d424);
        const float fB   = narrow_f32(ext_f32(d428) - (ext_f32(fA) + ext_f32(fA)));
        const Ext fVar5b = valD - ext_f32(d424);
        v[0] = -0.5f; v[1] = -0.5f; v[2] = 1.0f; v[3] = 1.0f; vi[4] = 0xffffffffu;
        v[5] = fA;    v[6] = fA;
        v[7] = narrow_f32(fVar5); v[8] = -0.5f; v[9] = 1.0f; v[10] = 1.0f; vi[11] = 0xffffffffu;
        v[12] = fB;   v[13] = fA;
        v[14] = narrow_f32(fVar5); v[15] = narrow_f32(fVar5b); v[16] = 1.0f; v[17] = 1.0f;
        vi[18] = 0xffffffffu; v[19] = fB; v[20] = fB;
        for (int k = 0; k < 7; ++k) vi[21 + k] = vi[k];
        for (int k = 0; k < 7; ++k) vi[28 + k] = vi[14 + k];
        v[35] = -0.5f; v[36] = narrow_f32(fVar5b); v[37] = 1.0f; v[38] = 1.0f;
        vi[39] = 0xffffffffu; v[40] = fA; v[41] = fB;
        return vb->Unlock();
    }

    const uint32_t nb = self->Mode54;
    const uint32_t step2 = (nb >> 1) * 2;
    uint32_t col = step2 < 2 ? 0xffu : 0x100u / step2;
    col |= ((((col | 0xffffff00u) << 8) | col) << 8);

    gp4::Regs call = {};
    gp4::x87::set_in_st(call, 0, gp4::x87::fsqrt(ext_i32(static_cast<int32_t>(nb))));
    call.st_in = 1;
    gp4::call_regs(0x005daabc, call);    // __ftol: eax = (int)sqrt(nb)
    const uint32_t nseg = call.eax;
    const uint32_t quot = nb / nseg;

    const float d794 = GP4_GLOBAL(float, 0x005f0794);
    const float d7d0 = GP4_GLOBAL(float, 0x005f07d0);
    const float d8f0 = GP4_GLOBAL(float, 0x005f08f0);
    const Ext n794   = ext_i64(static_cast<int64_t>(nseg)) * ext_f32(d794);
    const float fQ   = narrow_f32(ext_i64(static_cast<int64_t>(quot)) * ext_f32(d794));
    const Ext countD = ext_i64(static_cast<int64_t>(self->Count44));
    const Ext valD   = ext_i64(static_cast<int64_t>(self->Ext48));
    const Ext fInv   = ext_f32(d428) / countD;
    const float fAng = narrow_f32(gp4::x87::fpatan(fInv, ext_one()));
    const float fStep = narrow_f32(fInv * ext_f32(d8f0));
    const float fW   = narrow_f32(valD);
    const Ext d5b50e = ext(GP4_GLOBAL(double, 0x005f0b50));
    const Ext d428e  = ext_f32(d428);
    const Ext d424e  = ext_f32(d424);
    const Ext d4ce   = ext_f32(d4c);
    const Ext fQe    = ext_f32(fQ);
    const Ext fStepE = ext_f32(fStep);

    if (nseg != 0) {
        Ext carry = n794;
        uint32_t edi = nseg;
        do {
            --edi;
            // 0x4afe64 fld fStep; fmul st(2): A = fStep*carry once per outer iter; the
            // inner jb re-enters at 0x4afe82, so only B_i = (fQ+i*d428)*fStep advances.
            const Ext A = fStepE * carry;
            Ext acc = fQe;
            for (uint32_t i = 0; i < quot; ++i) {
                const float fRad = narrow_f32((d428e / gp4::x87::fsin(d5b50e)) * d424e);
                const Ext B = acc * fStepE;
                const Ext texU = ext_f32(((i ^ edi) & 1) ? fAng : d420) + ext_f32(d7d0);
                const float fSin = narrow_f32(gp4::x87::fsin(texU) * ext_f32(fRad));
                const float fCos = narrow_f32(gp4::x87::fcos(texU) * ext_f32(fRad));
                v[0] = 0.0f; v[1] = 0.0f; v[2] = 1.0f; v[3] = 1.0f; vi[4] = col;
                v[5] = narrow_f32((d4ce - ext_f32(fCos)) + B);
                v[6] = narrow_f32((d424e - ext_f32(fSin)) + A);
                v[7] = narrow_f32(countD); v[8] = 0.0f; v[9] = 1.0f; v[10] = 1.0f; vi[11] = col;
                v[12] = narrow_f32((ext_f32(fSin) + B) + d4ce);
                v[13] = narrow_f32((d424e - ext_f32(fCos)) + A);
                v[14] = narrow_f32(countD); v[15] = fW; v[16] = 1.0f; v[17] = 1.0f; vi[18] = col;
                v[19] = narrow_f32((ext_f32(fCos) + B) + d4ce);
                v[20] = narrow_f32((ext_f32(fSin) + A) + d424e);
                for (int k = 0; k < 7; ++k) vi[21 + k] = vi[k];
                for (int k = 0; k < 7; ++k) vi[28 + k] = vi[14 + k];
                v[35] = 0.0f; v[36] = fW; v[37] = 1.0f; v[38] = 1.0f; vi[39] = col;
                v[40] = narrow_f32((d4ce - ext_f32(fSin)) + B);
                v[41] = narrow_f32((ext_f32(fCos) + A) + d424e);
                v += 42; vi += 42;
                // iter tail: fxch st(1); fadd [d428]; fxch st(1) bumps the acc slot
                acc = acc + d428e;
            }
            // outer tail: fstp st(0) x2 pops A and acc; fadd d428 bumps the carry slot
            carry = carry + d428e;
        } while (edi != 0);
    }
    return vb->Unlock();
}
GP4_IMPL(0x004afbd0, VertexBuffer_WriteQuads,
    "thiscall(ptr[0x100]:{8:u32{=0,1}, 0x44:u32[1..64], 0x48:u32[0..1024], 0x54:u32{=1,2}, 0x58:ptr[0xb0]:com=IDirect3DVertexBuffer8}) -> i32")
