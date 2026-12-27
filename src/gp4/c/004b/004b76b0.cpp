#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

using gp4::x87::Ext;
using gp4::x87::ext_f32;
using gp4::x87::ext_i32;
using gp4::x87::narrow_f32;

#define DAT_00868582 GP4_GLOBAL(int8_t, 0x00868582)
#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)
#define DAT_005f0570 GP4_GLOBAL(float, 0x005f0570)
#define DAT_005f06b4 GP4_GLOBAL(float, 0x005f06b4)
#define DAT_005f06e0 GP4_GLOBAL(float, 0x005f06e0)
#define DAT_005f06e8 GP4_GLOBAL(float, 0x005f06e8)
#define DAT_005f0848 GP4_GLOBAL(float, 0x005f0848)
#define DAT_005f0a48 GP4_GLOBAL(float, 0x005f0a48)
#define DAT_005f0b6c GP4_GLOBAL(float, 0x005f0b6c)
#define DAT_005f0b78 GP4_GLOBAL(float, 0x005f0b78)
#define DAT_005f0424 GP4_GLOBAL(float, 0x005f0424)
#define currentView  GP4_GLOBAL(int32_t, 0x00645950)
#define DAT_0065e3d8 GP4_GLOBAL(float, 0x0065e3d8)
#define DAT_0065e428 GP4_GLOBAL(int32_t, 0x0065e428)
#define DAT_00a6e21c GP4_GLOBAL(uint8_t, 0x00a6e21c)
#define DAT_00a512b4 GP4_GLOBAL(void *, 0x00a512b4)
#define DAT_00a66d0c GP4_GLOBAL(int32_t, 0x00a66d0c)
#define DAT_00a6769c GP4_GLOBAL(int32_t *, 0x00a6769c)
#define DAT_00a67674 GP4_GLOBAL(uint8_t *, 0x00a67674)
#define DAT_00a67688 GP4_GLOBAL(int32_t *, 0x00a67688)
#define DAT_00a6768c GP4_GLOBAL(int32_t *, 0x00a6768c)
#define DAT_00a676b4 GP4_GLOBAL(uint8_t *, 0x00a676b4)
#define DAT_00a67664 GP4_GLOBAL(IDirect3DVertexBuffer8 *, 0x00a67664)

struct EmitCtx {
  float a, b, m7c, m_a8, m84, m_ac;
};

static void emit_rec(uint8_t *r, float X, float Y, float Z, float W,
                     const EmitCtx &c) {
  float *f = (float *)r;
  f[6] = c.b;   f[7] = X;  f[8] = c.m7c;   f[9] = Y;
  f[16] = c.a;  f[17] = X; f[18] = c.m_a8; f[19] = Y;
  f[26] = c.a;  f[27] = Z; f[28] = c.m84;  f[29] = W;
  f[36] = c.b;  f[37] = Z; f[38] = c.m_ac; f[39] = W;
  f[46] = c.b;  f[47] = X; f[48] = c.m7c;  f[49] = Y;
  f[56] = c.a;  f[57] = Z; f[58] = c.m84;  f[59] = W;
}

// The three arguments, copied so the body never uses the caller's argument
// slots as scratch.
struct GroupRange {
  uint32_t count;     // groups to rebuild
  int32_t first;      // first index into the visible-group id table
  uint32_t allCount;  // hidden groups are skipped only when count equals this
};

__declspec(noinline) static void FUN_004b76b0_body(const GroupRange &range) {
  const uint32_t param_1 = range.count;
  const int32_t param_2 = range.first;
  const uint32_t param_3 = range.allCount;
  float a, b;
  if (DAT_00868582 < 0) {
    a = DAT_005f0428 - DAT_0065e3d8;
    b = 1.0f;
  } else {
    a = 0.027f;
    b = DAT_0065e3d8 + DAT_005f0b78;
  }
  int seq = 4;
  int v = 0;
  int total6 = 0;
  int nEntries = 0;
  int selbuf[2] = {0, 0};
  int32_t *cur = GP4_ARRAY(int32_t, 0x00a66988);
  if (param_1 != 0) {
    int32_t *ids = &GP4_ARRAY(int32_t, 0x00a502e8)[param_2];
    for (uint32_t i = 0; i < param_1; i++) {
      if (param_1 == param_3 &&
          (gp4::thiscall_<0x00457790, uint32_t>(DAT_00a512b4, ids[i]) & 0xff) != 0) {
        GP4_ARRAY(int32_t, 0x0065e968)[i] = -1;
        v += DAT_00a6769c[i];
        seq += DAT_0065e428;
      } else {
        int vStart = v;
        int elem6 = 0;
        uint8_t *rec = DAT_00a67674 + (uint32_t)v * 0xf0;
        if (GP4_ARRAY(uint8_t, 0x00a6782c)[i] == 1) {
          int n = DAT_00a6769c[i];
          if (n > 0) {
            for (int k = 0; k < n; k++)
              DAT_00a67688[total6 / 6 + k] = DAT_00a6768c[v + k];
            v += n;
          }
          seq += DAT_0065e428;
          elem6 = n * 6;
          total6 += n * 6;
        } else if (DAT_00a6769c[i] > 0) {
          int j = 0;
          do {
            gp4::stdcall_<0x0050bbe1, int>(seq, selbuf);
            int sel = selbuf[0];
            if (sel == -1) {
              DAT_00a67688[total6 / 6] = 0xa;
              uint8_t kind = DAT_00a676b4[v];
              int extra = kind == 1 ? 1 : kind == 3 ? 3 : 0;
              for (int s = 0; s < extra; s++) {
                v++; j++; elem6 += 6; total6 += 6; rec += 0xf0;
                DAT_00a67688[total6 / 6] = 0xa;
              }
              v++; j++; elem6 += 6; total6 += 6; rec += 0xf0;
              seq++;
            } else {
              seq++;
              int hi = sel >> 16;
              Ext p0, p1, p2, p3;
              switch (sel & 0xf) {
                case 0: {
                  DAT_00a67688[total6 / 6] = 0;
                  p3 = ext_i32(7 - hi) * ext_f32(DAT_005f06e0);
                  p2 = ext_i32(8 - hi) * ext_f32(DAT_005f06e0);
                  float cc = DAT_00a6e21c != 0 ? DAT_005f0a48 : DAT_005f06e8;
                  p0 = ext_f32(cc); p1 = ext_f32(cc);
                  break;
                }
                case 1: {
                  DAT_00a67688[total6 / 6] = hi / 8 + currentView * 12 - 0xb;
                  int rem = (31 - hi) % 8;
                  p3 = ext_i32(rem) * ext_f32(DAT_005f06e0);
                  p2 = ext_i32(rem + 1) * ext_f32(DAT_005f06e0);
                  p0 = ext_f32(DAT_005f0570); p1 = ext_f32(DAT_005f0570);
                  break;
                }
                case 2: {
                  DAT_00a67688[total6 / 6] = hi / 64 + currentView * 12 - 7;
                  int rem = hi % 64;
                  p3 = ext_i32(63 - rem) * ext_f32(DAT_005f0848);
                  p2 = ext_i32(64 - rem) * ext_f32(DAT_005f0848);
                  if (DAT_00a6e21c != 0) {
                    p0 = ext_f32(3.0f); p1 = ext_f32(DAT_005f0b6c);
                  } else {
                    p0 = ext_f32(1.0f); p1 = ext_f32(DAT_005f0570);
                  }
                  break;
                }
                default:
                  p0 = ext_f32(DAT_005f0570); p1 = ext_f32(DAT_005f0570);
                  p2 = ext_f32(DAT_005f06e0); p3 = ext_f32(DAT_005f06e0);
                  break;
              }
              EmitCtx c;
              c.a = a; c.b = b;
              c.m84  = narrow_f32(ext_f32(a) * p0);
              c.m_ac = narrow_f32(ext_f32(b) * p0);
              c.m_a8 = narrow_f32(ext_f32(a) * p0);
              c.m7c  = narrow_f32(p0 * ext_f32(b));
              float m8c = narrow_f32(p1 * p3);
              float m60 = narrow_f32(p1 * p2);
              float p2f = narrow_f32(p2);
              float p3f = narrow_f32(p3);
              uint8_t kind = DAT_00a676b4[v];
              if (kind == 0) {
                emit_rec(rec, p2f, m60, p3f, m8c, c);
                v++; j++; elem6 += 6; total6 += 6; rec += 0xf0;
              } else if (kind == 1) {
                float m78 = narrow_f32((p2 + p3) * ext_f32(DAT_005f0424));
                float m80 = narrow_f32((ext_f32(m60) + ext_f32(m8c)) *
                                       ext_f32(DAT_005f0424));
                emit_rec(rec, p2f, m60, m78, m80, c);
                v++; j++; elem6 += 6; total6 += 6; rec += 0xf0;
                DAT_00a67688[total6 / 6] = DAT_00a67688[total6 / 6 - 1];
                emit_rec(rec, m78, m80, p3f, m8c, c);
                v++; j++; elem6 += 6; total6 += 6; rec += 0xf0;
              } else if (kind == 3) {
                Ext w = (p2 - p3) * ext_f32(DAT_005f06b4);
                Ext sa = w + p3;
                float m_a4 = narrow_f32(sa);
                float m78 = narrow_f32(sa + w);
                float m_b0 = narrow_f32(w + ext_f32(m78));
                Ext wb = (ext_f32(m60) - ext_f32(m8c)) * ext_f32(DAT_005f06b4);
                Ext sb = ext_f32(m8c) + wb;
                float m_a0 = narrow_f32(sb);
                float m80 = narrow_f32(sb + wb);
                float m6c = narrow_f32(wb + ext_f32(m80));
                emit_rec(rec, p2f, m60, m_b0, m6c, c);
                v++; j++; elem6 += 6; total6 += 6; rec += 0xf0;
                DAT_00a67688[total6 / 6] = DAT_00a67688[total6 / 6 - 1];
                emit_rec(rec, m_b0, m6c, m78, m80, c);
                v++; j++; elem6 += 6; total6 += 6; rec += 0xf0;
                DAT_00a67688[total6 / 6] = DAT_00a67688[total6 / 6 - 1];
                emit_rec(rec, m78, m80, m_a4, m_a0, c);
                v++; j++; elem6 += 6; total6 += 6; rec += 0xf0;
                DAT_00a67688[total6 / 6] = DAT_00a67688[total6 / 6 - 1];
                emit_rec(rec, m_a4, m_a0, p3f, m8c, c);
                v++; j++; elem6 += 6; total6 += 6; rec += 0xf0;
              } else {
                v++; j++; elem6 += 6; total6 += 6; rec += 0xf0;
              }
            }
          } while (j < DAT_00a6769c[i]);
          int startIdx = (total6 - elem6) / 6;
          int n = DAT_00a6769c[i];
          for (int k = 0; k < n; k++)
            DAT_00a6768c[vStart + k] = DAT_00a67688[startIdx + k];
        }
        int off = total6 - elem6;
        if (GP4_ARRAY(uint8_t, 0x00a6782c)[i] != 1 ||
            GP4_ARRAY(int32_t, 0x0065e968)[i] != off) {
          cur[-2] = off;
          cur[-1] = (v - DAT_00a6769c[i]) * 6;
          cur[0] = DAT_00a6769c[i] * 0xf0;
          nEntries++;
          cur += 3;
        }
        GP4_ARRAY(int32_t, 0x0065e968)[i] = off;
        GP4_ARRAY(uint8_t, 0x00a6782c)[i] = 1;
      }
    }
  }
  DAT_00a66d0c = total6;
  if (nEntries != 0) {
    int32_t *tbl = GP4_ARRAY(int32_t, 0x00a66974);
    int first0 = tbl[3];
    int last0 = tbl[nEntries * 3];
    int last8 = tbl[nEntries * 3 + 2];
    IDirect3DVertexBuffer8 *vb = DAT_00a67664;
    uint8_t *locked = 0;
    if (vb->Lock((uint32_t)first0 * 40, (uint32_t)(last0 - first0) * 40 + last8,
                 &locked, 0x800) >= 0) {
      int32_t *ep = GP4_ARRAY(int32_t, 0x00a66984);
      int cnt = nEntries;
      uint8_t *staging = DAT_00a67674;
      do {
        int f4 = ep[0];
        int f8 = ep[1];
        ep += 3;
        int f0 = ep[-4];
        uint8_t *dst = locked + (f0 - first0) * 40;
        uint8_t *src = staging + f4 * 40;
        uint32_t q = (uint32_t)f8 >> 2;
        for (; q != 0; q--) { *(uint32_t *)dst = *(uint32_t *)src; dst += 4; src += 4; }
        q = f8 & 3;
        for (; q != 0; q--) *dst++ = *src++;
      } while (--cnt != 0);
      vb->Unlock();
    }
  }
}

// FUNCTION: GP4 0x004b76b0
void __cdecl FUN_004b76b0(uint32_t param_1, int32_t param_2, uint32_t param_3) {
  const GroupRange range = {param_1, param_2, param_3};
  FUN_004b76b0_body(range);
}
GP4_IMPL(0x004b76b0, FUN_004b76b0, "cdecl(u32[0..3], i32[0..3], u32{=1,2,3}) -> void; globals=layout=ring_008943a0; gfields={0x00868582:u8{=0,1,0x80}, 0x00a6e21c:u8{=0,1}, 0x00645950:i32[-4..20], 0x0064594c:i32[0..8], 0x0073d198:i32, 0x00a53ad0:u32{=0,1}, 0x008943e8*33/0x160:u16, 0x00894400*33/0x160:u16, 0x00894402*33/0x160:u16, 0x00894428*33/0x160:u16{0xffff,0x7fff}, 0x0089442a*33/0x160:u16{0xffff,0x7fff,0xfffe,0x8000,0xff21}, 0x0089443c*33/0x160:u16{0xffff,0x7fff}, 0x008944d8*33/0x160:u16{0xffff,0x7fff}, 0x008944de*33/0x160:u16{0xffff,0x7fff,0xfffe,0x8000,0xff21}, 0x0065e3d8:f32, 0x0065e428:i32[0..256], 0x00a502e8*16/4:i32{=-1,-2,0,1,2,3,4,5}, 0x00a512b4:ptr[0x210]:{0x1b0:i32[0..4], 0x1b4:ptr[0xd8]:{8*4/0x34:ptr[0x20]:{0:ptr[0x100]:bytes}, 0xc*4/0x34:i32[0..5]}, 0x1fc:i32[0..3]}, 0x00a6769c:ptr[0x40]:{0*16/4:i32[0..4]}, 0x00a67674:ptr[0x4000]:bytes, 0x00a67688:ptr[0x400]:bytes, 0x00a6768c:ptr[0x400]:bytes, 0x00a676b4:ptr[0x100]:u8{=0,1,2,3}, 0x00a67664:ptr[16]:com=IDirect3DVertexBuffer8, 0x00a6782c*8/1:u8{=0,1}, 0x0065e968*8/4:i32[0..300]}")
