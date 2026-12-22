#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

using gp4::x87::Ext;
using gp4::x87::ext_f32;
using gp4::x87::ext_i32;
using gp4::x87::narrow_f32;

#define DAT_005f0424 GP4_GLOBAL(float, 0x005f0424)
#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)
#define DAT_005f0570 GP4_GLOBAL(float, 0x005f0570)
#define DAT_005f06b4 GP4_GLOBAL(float, 0x005f06b4)
#define DAT_005f06e0 GP4_GLOBAL(float, 0x005f06e0)
#define DAT_005f06e8 GP4_GLOBAL(float, 0x005f06e8)
#define DAT_005f0848 GP4_GLOBAL(float, 0x005f0848)
#define DAT_005f0a48 GP4_GLOBAL(float, 0x005f0a48)
#define DAT_005f0b6c GP4_GLOBAL(float, 0x005f0b6c)
#define DAT_005f0b78 GP4_GLOBAL(float, 0x005f0b78)
#define DAT_0065e3d8 GP4_GLOBAL(float, 0x0065e3d8)
#define g_nTrackRender_SegsPerGroup GP4_GLOBAL(int32_t, 0x0065e428)
#define DAT_0065e9e0 GP4_ARRAY(int32_t, 0x0065e9e0)
#define currentView  GP4_GLOBAL(int32_t, 0x00645950)
#define g_bTrack_PitSideSignFlag GP4_GLOBAL(int8_t, 0x00868582)
#define DAT_00a502e8 GP4_ARRAY(int32_t, 0x00a502e8)
#define g_pTrackModel GP4_GLOBAL(void*, 0x00a512b4)
#define DAT_00a66978 GP4_GLOBAL(uint32_t, 0x00a66978)
#define DAT_00a67668 GP4_GLOBAL(IDirect3DVertexBuffer8*, 0x00a67668)
#define DAT_00a67678 GP4_GLOBAL(uint8_t*, 0x00a67678)
#define DAT_00a67690 GP4_GLOBAL(int32_t*, 0x00a67690)
#define DAT_00a67694 GP4_GLOBAL(int32_t*, 0x00a67694)
#define DAT_00a676a0 GP4_GLOBAL(int32_t*, 0x00a676a0)
#define DAT_00a676b8 GP4_GLOBAL(uint8_t*, 0x00a676b8)
#define g_abTyreMarks_RenderGroupValid_PitB GP4_ARRAY(uint8_t, 0x00a6784c)
#define g_bView_ModeForRenderer GP4_GLOBAL(uint8_t, 0x00a6e21c)

// Writes one 0xf0-byte record: six 4-dword groups at +0x18/+0x40/+0x68/
// +0x90/+0xb8/+0xe0.  Each group is {base, col, base*S0, row}; the first
// group set {0,1,4} uses colL/rowL, the second {2,3,5} uses colR/rowR.
static void emit_rec(uint8_t* r, float X, float Y,
                     float colL, float colR, float rowL, float rowR,
                     float XS0, float YS0) {
    float* g;
    g = reinterpret_cast<float*>(r + 0x18); g[0] = Y; g[1] = colL; g[2] = YS0; g[3] = rowL;
    g = reinterpret_cast<float*>(r + 0x40); g[0] = X; g[1] = colL; g[2] = XS0; g[3] = rowL;
    g = reinterpret_cast<float*>(r + 0x68); g[0] = X; g[1] = colR; g[2] = XS0; g[3] = rowR;
    g = reinterpret_cast<float*>(r + 0x90); g[0] = Y; g[1] = colR; g[2] = YS0; g[3] = rowR;
    g = reinterpret_cast<float*>(r + 0xb8); g[0] = Y; g[1] = colL; g[2] = YS0; g[3] = rowL;
    g = reinterpret_cast<float*>(r + 0xe0); g[0] = X; g[1] = colR; g[2] = XS0; g[3] = rowR;
}

// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_abTyreMarks_RenderGroupValid_PitB, g_bTrack_PitSideSignFlag, g_bView_ModeForRenderer, g_nTrackRender_SegsPerGroup, g_pTrackModel.
// FUNCTION: GP4 0x004b8e90
void __cdecl FUN_004b8e90(uint32_t param_1, int32_t param_2, uint32_t param_3) {
    uint32_t elem = 0;           // esi/[esp+0x68]: running element index
    uint32_t pos6 = 0;           // ebp: 6 * display-record slots used
    int32_t pos = 0;             // [esp+0x9c]: position counter fed to TyreMarksBridge_GetRowAndEdgeU_PitZoneSeg_Stdcall
    float X, Y;
    if (g_bTrack_PitSideSignFlag < 0) {
        X = 0.0f;
        Y = narrow_f32(ext_f32(DAT_005f0428) - ext_f32(DAT_0065e3d8));
    } else {
        X = narrow_f32(ext_f32(DAT_0065e3d8) + ext_f32(DAT_005f0b78));
        Y = 0.973f;              // 0x3f791687
    }
    int lock_flag = 1;           // [esp+0x77]
    uint8_t* lock_ptr = nullptr; // [esp+0xc4]
    uint32_t out_pair[2];        // [esp+0xcc] callee code + [esp+0xd0] saved elem
    out_pair[0] = 0;
    out_pair[1] = 0;

    if (param_1 != 0) {
        int32_t* table = &DAT_00a502e8[param_2];
        for (uint32_t k = 0; k < param_1; k++, table++) {
            int32_t count = DAT_00a676a0[k];
            if (param_1 == param_3) {
                uint32_t r = gp4::thiscall_<0x00457790, uint32_t>(g_pTrackModel, *table);
                if ((r & 0xff) != 0) {
                    DAT_0065e9e0[k] = 0xffffffff;
                    int32_t n = count;
                    if (n > 0) {
                        do {
                            uint8_t c = DAT_00a676b8[elem];
                            if (c == 1 || c == 3 || c == 0) pos++;
                            elem++;
                            n--;
                        } while (n != 0);
                    }
                    continue;
                }
            }
            // fill path
            uint8_t* recbase = DAT_00a67678 + elem * 0xf0;
            out_pair[1] = elem;             // [esp+0xd0]
            int32_t local_74 = 0;           // [esp+0x60]
            int32_t pos6_start;
            if (g_abTyreMarks_RenderGroupValid_PitB[k] == 1) {
                // compact section: copy per-element ints, no records emitted
                if (count > 0) {
                    int32_t p_start = static_cast<int32_t>(pos6 / 6);
                    int32_t i = 0;
                    do {
                        DAT_00a67694[p_start + i] = DAT_00a67690[elem + i];
                        i++;
                    } while (i < count);
                    elem += count;
                }
                pos += g_nTrackRender_SegsPerGroup;
                local_74 = count * 6;
                pos6 += local_74;
                pos6_start = pos6 - local_74;
                if (DAT_0065e9e0[k] == pos6_start) continue;
            } else {
                uint8_t* rec = recbase;
                int32_t consumed = 0;       // [esp+0x94]
                if (count > 0) {
                    do {
                        uint8_t al = DAT_00a676b8[elem];
                        gp4::stdcall_<0x0050bd93, int>(pos, out_pair);
                        int32_t code = static_cast<int32_t>(out_pair[0]);
                        if (code == -1) {
                            DAT_00a67694[pos6 / 6] = 0xa;
                            pos++;
                            int step = (al == 1) ? 2 : (al == 3) ? 4 : 1;
                            for (int i = 1; i < step; i++) {
                                pos6 += 6; local_74 += 6; consumed++; elem++; rec += 0xf0;
                                DAT_00a67694[pos6 / 6] = 0xa;
                            }
                            // shared -1 tail: final slot for the element
                            pos6 += 6; local_74 += 6; consumed++; elem++; rec += 0xf0;
                        } else {
                            pos++;
                            int32_t v16 = code >> 16;
                            // Join-stack order: S3=1st pushed, S2=2nd, S1=3rd, S0=top.
                            Ext S0, S1, S2, S3;
                            switch (code & 0xf) {
                            case 0: {
                                DAT_00a67694[pos6 / 6] = 0;
                                Ext a = ext_f32(DAT_005f06e0);
                                S3 = ext_i32(7 - v16) * a;
                                S2 = ext_i32(8 - v16) * a;
                                S1 = S0 = ext_f32(g_bView_ModeForRenderer != 0 ? DAT_005f0a48
                                                                    : DAT_005f06e8);
                                break;
                            }
                            case 1: {
                                DAT_00a67694[pos6 / 6] =
                                    v16 / 8 + 12 * currentView - 0xb;
                                Ext a = ext_f32(DAT_005f06e0);
                                int32_t m8 = (31 - v16) % 8;
                                S3 = ext_i32(m8) * a;
                                S2 = ext_i32(m8 + 1) * a;
                                S1 = S0 = ext_f32(DAT_005f0570);
                                break;
                            }
                            case 2: {
                                DAT_00a67694[pos6 / 6] =
                                    v16 / 64 + 12 * currentView - 7;
                                Ext s = ext_f32(DAT_005f0848);
                                int32_t m64 = v16 % 64;
                                S3 = ext_i32(63 - m64) * s;
                                S2 = ext_i32(64 - m64) * s;
                                if (g_bView_ModeForRenderer != 0) {
                                    S1 = ext_f32(DAT_005f0b6c);
                                    S0 = ext_f32(3.0f);
                                } else {
                                    S1 = ext_f32(DAT_005f0570);
                                    S0 = ext_f32(1.0f);
                                }
                                break;
                            }
                            default:
                                S1 = S0 = ext_f32(DAT_005f0570);
                                S3 = S2 = ext_f32(DAT_005f06e0);
                                break;
                            }
                            float v7c = narrow_f32(ext_f32(X) * S0);   // also memac
                            float vb0 = narrow_f32(ext_f32(Y) * S0);   // memb0 & mem78
                            float v8c = narrow_f32(S1 * S3);
                            float v5c = narrow_f32(S1 * S2);
                            float S2f = narrow_f32(S2);
                            float S3f = narrow_f32(S3);
                            if (al == 0) {
                                emit_rec(rec, X, Y, S2f, S3f, v5c, v8c, v7c, vb0);
                            } else if (al == 1) {
                                Ext k1 = ext_f32(DAT_005f0424);
                                float m84 = narrow_f32((S2 + S3) * k1);
                                float m80 = narrow_f32((ext_f32(v5c) + ext_f32(v8c)) * k1);
                                emit_rec(rec, X, Y, S2f, m84, v5c, m80, v7c, vb0);
                                pos6 += 6; local_74 += 6; consumed++; elem++; rec += 0xf0;
                                DAT_00a67694[pos6 / 6] = DAT_00a67694[pos6 / 6 - 1];
                                emit_rec(rec, X, Y, m84, S3f, m80, v8c, v7c, vb0);
                            } else if (al == 3) {
                                Ext k2 = ext_f32(DAT_005f06b4);
                                Ext D = (S2 - S3) * k2;
                                Ext cA = D + S3;
                                Ext cB = cA + D;
                                float cb = narrow_f32(cB);
                                Ext cC = D + ext_f32(cb);       // fadd [esp+0x84]: f32 reload
                                float cc = narrow_f32(cC);
                                Ext E = (ext_f32(v5c) - ext_f32(v8c)) * k2;
                                Ext rA = E + ext_f32(v8c);
                                Ext rB = rA + E;
                                float rb_ = narrow_f32(rB);
                                Ext rC = E + ext_f32(rb_);      // fadd [esp+0x80]: f32 reload
                                float rc = narrow_f32(rC);
                                float ca = narrow_f32(cA);
                                float ra = narrow_f32(rA);
                                emit_rec(rec, X, Y, S2f, cc, v5c, rc, v7c, vb0);
                                pos6 += 6; local_74 += 6; rec += 0xf0;
                                DAT_00a67694[pos6 / 6] = DAT_00a67694[pos6 / 6 - 1];
                                emit_rec(rec, X, Y, cc, cb, rc, rb_, v7c, vb0);
                                pos6 += 6; local_74 += 6; rec += 0xf0;
                                DAT_00a67694[pos6 / 6] = DAT_00a67694[pos6 / 6 - 1];
                                emit_rec(rec, X, Y, cb, ca, rb_, ra, v7c, vb0);
                                pos6 += 6; local_74 += 6; consumed += 3; elem += 3;
                                rec += 0xf0;
                                DAT_00a67694[pos6 / 6] = DAT_00a67694[pos6 / 6 - 1];
                                emit_rec(rec, X, Y, ca, S3f, ra, v8c, v7c, vb0);
                            }
                            pos6 += 6; local_74 += 6; consumed++; elem++; rec += 0xf0;
                        }
                    } while (consumed < count);
                }
                // copy the positions this section produced back into the source array
                pos6_start = pos6 - local_74;
                if (count > 0) {
                    int32_t p_start = pos6_start / 6;
                    int32_t i = 0;
                    do {
                        DAT_00a67690[out_pair[1] + i] = DAT_00a67694[p_start + i];
                        i++;
                    } while (i < count);
                }
            }
            // stream this section's records into the locked vertex buffer
            if (lock_flag) {
                HRESULT_ hr = DAT_00a67668->Lock(0, 0, &lock_ptr, 0x800);
                if (hr < 0) return;
                lock_flag = 0;
            }
            if (lock_ptr != nullptr) {
                uint8_t* dst = lock_ptr + pos6_start * 40;
                const uint8_t* src = DAT_00a67678 + (elem - count) * 0xf0u;
                uint32_t* d = reinterpret_cast<uint32_t*>(dst);
                const uint32_t* s = reinterpret_cast<const uint32_t*>(src);
                for (uint32_t i = 0; i < static_cast<uint32_t>(count * 60); i++) d[i] = s[i];
            }
        }
    }
    DAT_00a66978 = pos6;
    if (lock_flag == 0) {
        DAT_00a67668->Unlock();
    }
}

GP4_IMPL(0x004b8e90, FUN_004b8e90,
    "cdecl(u32{=0,1,2,3,4}, i32[0..4], u32{=1,2,3,4}) -> void"
    "; globals=fuzz:i32"
    "; gfields={"
    "0x00868582:u8{=0,1,0x80},"
    "0x00a6e21c:u8{=0,1},"
    "0x0064594c:i32{=0,1,2},"
    "0x00645950:i32{=0,1,2,3},"
    "0x0065e3d8:f32,"
    "0x0065e428:i32[0..8],"
    "0x00a53ad0:u32{=0,1},"
    "0x00866ed0:ptr[0xc000]:{"
    "0x88*80/0x160:i16{=-1,0,1,2,3,64,256},"
    "0x8a*80/0x160:i16{=-1,-1,-2,-3,0,1,2,3,-32768},"
    "0x9c*80/0x160:i16{=-1,-1,0,1,2,3,64,256,-32768},"
    "0x138*80/0x160:i16{=-1,-1,0,1,2,3,64,256,-32768},"
    "0x13e*80/0x160:i16{=-1,-1,-2,-3,0,1,2,3,-32768}"
    "},"
    "0x00866ef8:u32{=0,0x7fffffff},"
    "0x00a502e8*64/4:i32{=-1,-2,0,1,2,3,4,5},"
    "0x00a512b4:ptr[0x210]:{0x1b0:i32[0..4], 0x1b4:ptr[0xd8]:{8*4/0x34:ptr[0x20]:{0:ptr[0x100]:bytes}, 0xc*4/0x34:i32[0..5]}, 0x1fc:i32[0..3]},"
    "0x00a676a0:ptr[0x40]:{0*16/4:i32[0..8]},"
    "0x00a6784c*16/1:u8{=0,1,2,3},"
    "0x0065e9e0*16/4:i32{=0,6,12,18,24,30,36,42,48,54,60,-1},"
    "0x00a676b8:ptr[0x200]:u8{=0,1,2,3,4},"
    "0x00a67678:ptr[0x10000]:bytes,"
    "0x00a67690:ptr[0x800]:i32,"
    "0x00a67694:ptr[0x800]:i32,"
    "0x00a67668:ptr[0x10]:com=IDirect3DVertexBuffer8"
    "}")
