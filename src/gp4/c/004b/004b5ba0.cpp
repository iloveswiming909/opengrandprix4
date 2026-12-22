#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Rec34_004b5ba0 {
    uint8_t  u00[8];
    uint32_t sub;      // +8: struct whose +0x10 is the float table base
    int32_t  idx;      // +0xc: element index (*0x10)
    uint8_t  u10[0x24];
};
struct Blk_004b5ba0 {
    uint8_t  u00[0x1b0];
    uint32_t count;        // +0x1b0
    Rec34_004b5ba0* base;  // +0x1b4
};
#pragma pack(pop)

// test ah,5; jp  <=>  even parity of (C0|C2) in the status word (baseline retry)
static int JpEven_004b5ba0(unsigned sw) { unsigned m = sw & 0x500; return m == 0 || m == 0x500; }

// The body lives in a helper so MSVC's reuse of argument slots as scratch stays
// inside this frame (the original never writes its caller's argument slots).
struct Args_004b5ba0 { uint32_t rows; int32_t base; uint32_t arg3; };
static __declspec(noinline) void Body_004b5ba0(const Args_004b5ba0* a)
{
    uint32_t rows = a->rows;
    int32_t base = a->base;
    uint32_t arg3 = a->arg3;
    using gp4::x87::Ext;
    using gp4::x87::ext_f32;
    using gp4::x87::ext_i32;
    using gp4::x87::narrow_f32;
    using gp4::x87::fcom;

    int32_t esi = 0;              // [esi] vertex counter (6 per quad row)
    int32_t idxA = 0;             // [esp+0x6c] cursor: rows of DAT_00a6766c, mode bytes
    int32_t idxB = 0;             // [esp+0x80] cursor: rows of DAT_00a67670, callee index
    int32_t nRec = 0;             // [esp+0xd0]
    uint32_t* out = (uint32_t*)0x00a66dcc;
    int32_t* cntTab = (int32_t*)(uint32_t)GP4_GLOBAL(int32_t, 0x00a67698);
    uint8_t* done = &GP4_ARRAY(uint8_t, 0x00a676c0)[0];
    uint8_t* flgs = &GP4_ARRAY(uint8_t, 0x00a67778)[0];
    int32_t* strt = &GP4_ARRAY(int32_t, 0x0065e698)[0];
    uint32_t* order = &GP4_ARRAY(uint32_t, 0x00a502e8)[0];
    int32_t* dstq = (int32_t*)(uint32_t)GP4_GLOBAL(int32_t, 0x00a6767c);
    const float K  = GP4_GLOBAL(float, 0x005f0790);
    const float K2 = GP4_GLOBAL(float, 0x005f0424);
    const float K3 = GP4_GLOBAL(float, 0x005f06b4);

    for (uint32_t i = 0; i < rows; i++) {
        int32_t cnt = cntTab[i];
        if (esi + cnt * 6 > GP4_GLOBAL(int32_t, 0x00a6764c)) break;
        uint32_t u25 = order[base + i];
        Blk_004b5ba0* blk = (Blk_004b5ba0*)(uint32_t)GP4_GLOBAL(int32_t, 0x00a512b4);
        Rec34_004b5ba0* recp = u25 < blk->count ? blk->base + u25 : (Rec34_004b5ba0*)0;
        float f2 = *(float*)(*(uint32_t*)((uint8_t*)recp->sub + 0x10) + recp->idx * 16 + 0xc);
        int flag;
        if (cnt <= GP4_GLOBAL(int32_t, 0x0065e428)) flag = 1;
        else {
            unsigned sw = fcom(ext_f32(f2), ext_f32(GP4_GLOBAL(float, 0x005f0a50)));
            flag = JpEven_004b5ba0(sw);
        }
        if (rows == arg3) {
            if (gp4::thiscall_<0x00457790, uint32_t>((void*)blk, (int)u25) & 0xff) goto skipped;
        }
        {
            unsigned sw = fcom(ext_f32(f2), ext_f32(GP4_GLOBAL(float, 0x005f0b7c)));
            if (JpEven_004b5ba0(sw)) goto skipped;
        }
        {
            int added = 0;        // [esp+0x60] vertices added this row
            int merged = 0;       // row reused the indices emitted last frame
            int32_t nCnt = flag ? GP4_GLOBAL(int32_t, 0x0065e428) : cnt;
            int32_t savedBase = flag ? idxB : idxA;
            float* p = (float*)((flag ? GP4_GLOBAL(int32_t, 0x00a67670)
                                      : GP4_GLOBAL(int32_t, 0x00a6766c)) + 0xf0 * savedBase);
            if (done[i] == 1 && flgs[i] == (uint8_t)flag) {
                // merge with the row already emitted for this slot
                const int32_t* src = (int32_t*)(uint32_t)GP4_GLOBAL(int32_t,
                    flag ? 0x00a67684 : 0x00a67680);
                for (int k = 0; k < nCnt; k++) dstq[esi / 6 + k] = src[savedBase + k];
                idxA += nCnt;
                idxB += GP4_GLOBAL(int32_t, 0x0065e428);
                esi += nCnt * 6;
                added = nCnt * 6;
                merged = 1;
            } else if (nCnt > 0) {
                int cols = 0;
                do {
                    int32_t res = -1;
                    gp4::stdcall_<0x0050ba49, int32_t>(idxB, &res);
                    if (res == -1) {
                        dstq[esi / 6] = 0xa;
                        if (!flag) {
                            uint8_t m = ((uint8_t*)(uint32_t)GP4_GLOBAL(int32_t, 0x00a676b0))[idxA];
                            if (m == 1) {
                                idxA++; cols++; added += 6; p += 60; esi += 6;
                                dstq[esi / 6] = 0xa;
                            } else if (m == 3) {
                                idxA += 3; cols += 3;
                                esi += 6; dstq[esi / 6] = 0xa;
                                esi += 6; dstq[esi / 6] = 0xa;
                                esi += 6; dstq[esi / 6] = 0xa;
                                added += 0x12; p += 180;
                            }
                        }
                        added += 6; p += 60; esi += 6; idxB++;
                        cols++; idxA++;
                        continue;
                    }
                    idxB++;
                    int pos = res >> 16;
                    Ext C1, C2, T0, T1;
                    switch (res & 0xf) {
                      case 0: {
                        float c = GP4_GLOBAL(uint8_t, 0x00a6e21c) ? GP4_GLOBAL(float, 0x005f0a48)
                                                                : GP4_GLOBAL(float, 0x005f06e8);
                        dstq[esi / 6] = 0;
                        C1 = ext_f32(c);
                        C2 = ext_f32(c);
                        T0 = ext_i32(8 - pos) * ext_f32(GP4_GLOBAL(float, 0x005f06e0));
                        T1 = ext_i32(7 - pos) * ext_f32(GP4_GLOBAL(float, 0x005f06e0));
                        break;
                      }
                      case 1: {
                        int m = (0x1f - pos) % 8;
                        dstq[esi / 6] = pos / 8 + 12 * GP4_GLOBAL(int32_t, 0x00645950) - 0xb;
                        C1 = ext_f32(GP4_GLOBAL(float, 0x005f0570));
                        C2 = ext_f32(GP4_GLOBAL(float, 0x005f0570));
                        T0 = ext_i32(m + 1) * ext_f32(GP4_GLOBAL(float, 0x005f06e0));
                        T1 = ext_i32(m) * ext_f32(GP4_GLOBAL(float, 0x005f06e0));
                        break;
                      }
                      case 2: {
                        int m = pos % 64;
                        float c1v = GP4_GLOBAL(uint8_t, 0x00a6e21c) ? GP4_GLOBAL(float, 0x005f0b6c)
                                                                   : GP4_GLOBAL(float, 0x005f0570);
                        float c2v = GP4_GLOBAL(uint8_t, 0x00a6e21c) ? 3.0f : 1.0f;
                        dstq[esi / 6] = pos / 64 + 12 * GP4_GLOBAL(int32_t, 0x00645950) - 7;
                        C1 = ext_f32(c1v);
                        C2 = ext_f32(c2v);
                        T0 = ext_i32(0x40 - m) * ext_f32(GP4_GLOBAL(float, 0x005f0848));
                        T1 = ext_i32(0x3f - m) * ext_f32(GP4_GLOBAL(float, 0x005f0848));
                        break;
                      }
                      default:
                        C1 = ext_f32(GP4_GLOBAL(float, 0x005f0570));
                        C2 = ext_f32(GP4_GLOBAL(float, 0x005f0570));
                        T0 = ext_f32(GP4_GLOBAL(float, 0x005f06e0));
                        T1 = ext_f32(GP4_GLOBAL(float, 0x005f06e0));
                        break;
                    }
                    float x0s = narrow_f32(ext_i32(GP4_GLOBAL(int32_t, 0x00a69878)) * ext_f32(K));
                    float y0s = narrow_f32(ext_i32(GP4_GLOBAL(int32_t, 0x00a6987c)) * ext_f32(K));
                    float x1s = narrow_f32(ext_i32(GP4_GLOBAL(int32_t, 0x00a69880)) * ext_f32(K));
                    float y1s = narrow_f32(ext_i32(GP4_GLOBAL(int32_t, 0x00a69884)) * ext_f32(K));
                    if (GP4_GLOBAL(int32_t, 0x007ad894) != 9) {
                        unsigned sw = fcom(ext_f32(x0s), ext_f32(GP4_GLOBAL(float, 0x005f0420)));
                        if ((sw & 0x500) == 0x100) { x0s = 0.0f; y0s = 1.0f; x1s = 0.0f; y1s = 1.0f; }
                    }
                    float u0  = narrow_f32(ext_f32(x0s) * C2);
                    float v0t = narrow_f32(ext_f32(y0s) * C2);
                    float u1  = narrow_f32(ext_f32(x1s) * C2);
                    float v1t = narrow_f32(ext_f32(y1s) * C2);
                    float W = narrow_f32(C1 * T0);
                    float H = narrow_f32(C1 * T1);
                    uint8_t mode = ((uint8_t*)(uint32_t)GP4_GLOBAL(int32_t, 0x00a676b0))[idxA];
                    if (mode == 0 || flag) {
                        p[6] = y1s; p[16] = x1s; p[26] = x0s; p[36] = y0s; p[46] = y1s; p[56] = x0s;
                        p[7] = p[17] = p[47] = narrow_f32(T0);
                        p[27] = p[37] = p[57] = narrow_f32(T1);
                        p[8] = v1t; p[18] = u1; p[28] = u0; p[38] = v0t; p[48] = v1t; p[58] = u0;
                        p[9] = p[19] = p[49] = W;
                        p[29] = p[39] = p[59] = H;
                    } else if (mode == 1) {
                        Ext X0 = T0 + T1;
                        float q70 = narrow_f32(X0 * ext_f32(K2));
                        float q7c = narrow_f32((ext_f32(W) + ext_f32(H)) * ext_f32(K2));
                        float qc4 = narrow_f32((ext_f32(x1s) + ext_f32(x0s)) * ext_f32(K2));
                        float qa8 = narrow_f32((ext_f32(y1s) + ext_f32(y0s)) * ext_f32(K2));
                        p[6] = y1s; p[16] = x1s; p[26] = qc4; p[36] = qa8; p[46] = y1s; p[56] = qc4;
                        p[7] = p[17] = p[47] = narrow_f32(T0);
                        p[27] = p[37] = p[57] = q70;
                        p[8] = v1t; p[18] = u1; p[28] = u0; p[38] = v0t; p[48] = v1t; p[58] = u0;
                        p[9] = p[19] = p[49] = W;
                        p[29] = p[39] = p[59] = q7c;
                        esi += 6; added += 6; p += 60; cols++; idxA++;
                        dstq[esi / 6] = dstq[esi / 6 - 1];
                        p[6] = qa8; p[16] = qc4; p[26] = x0s; p[36] = y0s; p[46] = qa8; p[56] = x0s;
                        p[7] = p[17] = p[47] = q70;
                        p[27] = p[37] = p[57] = narrow_f32(T1);
                        p[8] = v1t; p[18] = u1; p[28] = u0; p[38] = v0t; p[48] = v1t; p[58] = u0;
                        p[9] = p[19] = p[49] = q7c;
                        p[29] = p[39] = p[59] = H;
                    } else if (mode == 3) {
                        Ext d = (T0 - T1) * ext_f32(K3);
                        float qb4 = narrow_f32(T1 + d);
                        float q70 = narrow_f32(T1 + d + d);
                        float qc8 = narrow_f32(d + ext_f32(q70));
                        Ext e = (ext_f32(W) - ext_f32(H)) * ext_f32(K3);
                        float qbc = narrow_f32(ext_f32(H) + e);
                        float q7c = narrow_f32(ext_f32(H) + e + e);
                        float qc0 = narrow_f32(e + ext_f32(q7c));
                        Ext ex = (ext_f32(x0s) - ext_f32(x1s)) * ext_f32(K3);
                        float qd4 = narrow_f32(ext_f32(x1s) + ex);
                        float qc4 = narrow_f32(ext_f32(x1s) + ex + ex);
                        float qe8 = narrow_f32(ex + ext_f32(qc4));
                        Ext ey = (ext_f32(y0s) - ext_f32(y1s)) * ext_f32(K3);
                        float qa4 = narrow_f32(ext_f32(y1s) + ey);
                        float qa8 = narrow_f32(ext_f32(y1s) + ey + ey);
                        float qdc = narrow_f32(ey + ext_f32(qa8));
                        // quad A
                        p[6] = y1s; p[16] = x1s; p[26] = qd4; p[36] = qa4; p[46] = y1s; p[56] = qd4;
                        p[7] = p[17] = p[47] = narrow_f32(T0);
                        p[27] = p[37] = p[57] = qc8;
                        p[8] = v1t; p[18] = u1; p[28] = u0; p[38] = v0t; p[48] = v1t; p[58] = u0;
                        p[9] = p[19] = p[49] = W;
                        p[29] = p[39] = p[59] = qc0;
                        esi += 6; added += 6; p += 60;
                        dstq[esi / 6] = dstq[esi / 6 - 1];
                        // quad B
                        p[6] = qa4; p[16] = qd4; p[26] = qc4; p[36] = qa8; p[46] = qa4; p[56] = qc4;
                        p[7] = p[17] = p[47] = qc8;
                        p[27] = p[37] = p[57] = q70;
                        p[8] = v1t; p[18] = u1; p[28] = u0; p[38] = v0t; p[48] = v1t; p[58] = u0;
                        p[9] = p[19] = p[49] = qc0;
                        p[29] = p[39] = p[59] = q7c;
                        esi += 6; added += 6; p += 60;
                        dstq[esi / 6] = dstq[esi / 6 - 1];
                        // quad C
                        p[6] = qa8; p[16] = qc4; p[26] = qe8; p[36] = qdc; p[46] = qa8; p[56] = qe8;
                        p[7] = p[17] = p[47] = q70;
                        p[27] = p[37] = p[57] = qb4;
                        p[8] = v1t; p[18] = u1; p[28] = u0; p[38] = v0t; p[48] = v1t; p[58] = u0;
                        p[9] = p[19] = p[49] = q7c;
                        p[29] = p[39] = p[59] = qbc;
                        esi += 6; added += 6; p += 60;
                        cols += 3; idxA += 3;
                        dstq[esi / 6] = dstq[esi / 6 - 1];
                        // quad D
                        p[6] = qdc; p[16] = qe8; p[26] = x0s; p[36] = y0s; p[46] = qdc; p[56] = x0s;
                        p[7] = p[17] = p[47] = qb4;
                        p[27] = p[37] = p[57] = narrow_f32(T1);
                        p[8] = v1t; p[18] = u1; p[28] = u0; p[38] = v0t; p[48] = v1t; p[58] = u0;
                        p[9] = p[19] = p[49] = qbc;
                        p[29] = p[39] = p[59] = H;
                    } else {
                        // fstp st0; fstp st0 : T0, T1 discarded, T2 residue
                    }
                    esi += 6; added += 6; p += 60; cols++; idxA++;
                } while (cols < nCnt);
            }
            {
                int32_t nq = (esi - added) / 6;
                if (merged) {
                    if (flag) idxA += cnt - GP4_GLOBAL(int32_t, 0x0065e428);
                } else if (flag) {
                    if (nCnt > 0) {
                        int32_t* o = (int32_t*)(uint32_t)GP4_GLOBAL(int32_t, 0x00a67684);
                        for (int k = 0; k < nCnt; k++) o[savedBase + k] = dstq[nq + k];
                    }
                    idxA += cnt - GP4_GLOBAL(int32_t, 0x0065e428);
                } else if (cnt > 0) {
                    int32_t* o = (int32_t*)(uint32_t)GP4_GLOBAL(int32_t, 0x00a67680);
                    for (int k = 0; k < cnt; k++) o[savedBase + k] = dstq[nq + k];
                }
            }
            {
                int groupStart = esi - added;
                if (!(done[i] == 1 && flgs[i] == (uint8_t)flag && strt[i] == groupStart)) {
                    out[-1] = (uint32_t)groupStart;
                    if (flag) {
                        out[0] = (uint32_t)(GP4_GLOBAL(int32_t, 0x00a67670)
                                            + 0xf0 * (idxB - GP4_GLOBAL(int32_t, 0x0065e428)));
                        out[1] = 0xf0 * (uint32_t)GP4_GLOBAL(int32_t, 0x0065e428);
                    } else {
                        out[0] = (uint32_t)(GP4_GLOBAL(int32_t, 0x00a6766c)
                                            + 0xf0 * (idxA - cntTab[i]));
                        out[1] = 0xf0 * (uint32_t)cntTab[i];
                    }
                    nRec++;
                    out += 3;
                }
                if (GP4_GLOBAL(uint8_t, 0x007c2e6c) == 0) {
                    done[i] = 1;
                    flgs[i] = (uint8_t)flag;
                    strt[i] = groupStart;
                }
            }
            goto bottom;
        }
      skipped:
        strt[i] = -1;
        idxA += cntTab[i];
        idxB += GP4_GLOBAL(int32_t, 0x0065e428);
      bottom:;
    }
    GP4_GLOBAL(int32_t, 0x00a67638) = esi;
    if (nRec != 0) {
        uint32_t* recs = &GP4_ARRAY(uint32_t, 0x00a66dc8)[0];
        int32_t start0 = GP4_GLOBAL(int32_t, 0x00a66dc8);
        int32_t lastStart = (int32_t)recs[3 * (nRec - 1)];
        int32_t lastOff = (int32_t)recs[3 * (nRec - 1) + 2];
        uint32_t offset = (uint32_t)(start0 * 40);
        uint32_t size = (uint32_t)(lastStart * 40 - start0 * 40 + lastOff);
        IDirect3DVertexBuffer8* vb =
            (IDirect3DVertexBuffer8*)(uint32_t)GP4_GLOBAL(int32_t, 0x00a67660);
        uint8_t* locked = 0;
        if (vb->Lock(offset, size, &locked, 0x800) >= 0) {
            for (int k = 0; k < nRec; k++) {
                const uint8_t* src = (const uint8_t*)recs[3 * k + 1];
                uint32_t nb = recs[3 * k + 2];
                uint8_t* dst = locked + ((int32_t)recs[3 * k] - start0) * 40;
                for (uint32_t j = 0; j < nb; j++) dst[j] = src[j];
            }
            vb->Unlock();
        }
    }
}

// FUNCTION: GP4 0x004b5ba0
void __cdecl FUN_004b5ba0(uint32_t rows, int32_t base, uint32_t arg3)
{
    Args_004b5ba0 a = { rows, base, arg3 };
    Body_004b5ba0(&a);
}
GP4_IMPL(0x004b5ba0, FUN_004b5ba0, "cdecl(u32{=0,1,2,3}, i32[0..3], u32{=0,1,2,3}) -> void; globals=layout=records_008943a0; gfields={0x00a512b4:ptr[0x220]:{0x1b0:u32{=3,4}, 0x1b4:ptr[0x120]:{8*4/0x34:ptr[0x20]:{0:ptr[0x100]:bytes, 0x10:ptr[0x80]:{0xc*6/0x10:f32{=-1e30,-1.0,0.5,1e30}}}, 0xc*4/0x34:i32[0..5]}}, 0x00a67698:ptr[0x40]:i32[0..3], 0x00a502e8*8/4:u32[0..2], 0x00a6764c:i32{=24,1024}, 0x0065e428:i32{=0,1,2}, 0x00a676c0*8/1:u8{=0,1}, 0x00a67778*8/1:u8{=0,1}, 0x00a676b0:ptr[0x40]:u8{=0,1,3}, 0x0065e698*8/4:i32{=-1,0,6,12,18,24}, 0x00a67670:ptr[0x800]:bytes, 0x00a6766c:ptr[0x800]:bytes, 0x00a6767c:ptr[0x400]:i32[0..20], 0x00a67680:ptr[0x400]:i32[0..20], 0x00a67684:ptr[0x400]:i32[0..20], 0x00a67660:ptr[0x10]:com=IDirect3DVertexBuffer8, 0x00a69878:i32{=-50,0,300,700}, 0x00a6987c:i32{=-50,0,300,700}, 0x00a69880:i32{=-50,0,300,700}, 0x00a69884:i32{=-50,0,300,700}, 0x007ad894:u32{=0,9}, 0x007c2e6c:u8{=0,1}, 0x00a6e21c:u8{=0,1}, 0x0073d198:i32, 0x00a53ad0:u32{=0,1}, 0x0064594c:i32{=-1,0,1,2}, 0x00645950:u32{=0,1,2}, 0x00866ecc:u32{=0x896fa0,0x8943a0}, 0x008943e8*32/0x160:u16, 0x00894400*32/0x160:u16, 0x00894402*32/0x160:u16, 0x00894428*32/0x160:u16{0xffff,0x8001,0x0040}, 0x0089442a*32/0x160:u16{0xffff,0x8001,0x0040}, 0x0089443c*32/0x160:u16{0xffff,0x8001,0x0040}, 0x008944d8*32/0x160:u16{0xffff,0x8001,0x0040}, 0x008944de*32/0x160:u16{0xffff,0x8001,0x0040}}")
