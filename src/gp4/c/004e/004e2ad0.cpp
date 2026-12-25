#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_004e2ad0_self {
    uint8_t pad00[4];
    uint32_t* P2_04;
    float* P1_08;
    int32_t Count_0c;
    uint8_t pad10[0xc];
    uint8_t* Records_1c;
    void* Q_20;
    uint8_t pad24[0x24];
    uint8_t* Cursors_48;
    uint8_t* Tables_4c;
};
struct Unknown_28rec {
    uint8_t pad00[0x10];
    int32_t Length_10;
    float* Speeds_14;
    float Scale_18;
    int32_t* Bounds_1c;
    uint8_t pad20[8];
};
struct Unknown_50rec {
    uint8_t pad00[0x14];
    float Step_14;
    int32_t Count_18;
    int32_t* List_1c;
    uint8_t pad20[0x24];
    float* Dists_44;
    float* Points_48;
    float* Quats_4c;
};
struct Unknown_004e2ad0_out {
    uint8_t pad00[4];
    int32_t In04;
    int32_t Out08;
    int32_t In0c;
    int32_t Out10;
    float Out14;
    int32_t Out18;
    int32_t* Ptr1c;
    uint8_t pad20[8];
    uint32_t Out28;
    uint32_t Out2c;
    float Out30;
    float Out34;
    uint32_t Out38;
    uint32_t Out3c;
    int32_t Count40;
    float* Buf2_44;
    float* Buf1_48;
    uint8_t* Buf3_4c;
};
#pragma pack(pop)

typedef void* (__stdcall *GetProcessHeap_t)(void);
typedef void* (__stdcall *HeapAlloc_t)(void*, uint32_t, uint32_t);
typedef int (__stdcall *HeapFree_t)(void*, uint32_t, void*);
typedef void (__stdcall *OutputDebugStringA_t)(const char*);

// FUNCTION: GP4 0x004e2ad0
void __fastcall FUN_004e2ad0(Unknown_004e2ad0_self* self, void* /*edx*/, int32_t p2, int32_t p3,
                             Unknown_004e2ad0_out* out, int32_t p5, int32_t p6, float* p7,
                             int32_t p8, int32_t p9, float* p10, int32_t p11) {
    char text[80];
    float quat[4];
    float m[16];
    Unknown_50rec seg;

    gp4::cdecl_<0x005db088, int>(text, GP4_ARRAY(const char, 0x00662c78), (double)p7[0],
                                 (double)p7[1], (double)p10[0], (double)p10[1]);
    GP4_IAT(OutputDebugStringA_t, 0x5f0290)(text);

    uint8_t* cursor = self->Cursors_48 + p3 * 0xa0;
    seg = (*(Unknown_50rec**)(*(uint8_t**)(self->Tables_4c + p3 * 0x20 + 0x1c) + 4))
        [*(int32_t*)(cursor + 0x28)];
    gp4::x87::Ext acc = gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0420));

    int32_t base3 = p11 * 3;
    int32_t n = seg.Count_18;
    int32_t i = 0;
    int32_t cum = 0;
    if (n > 0) {
        do {
            if (cum > *(int32_t*)(cursor + 0x38))
                break;
            cum += ((Unknown_28rec*)self->Records_1c)[seg.List_1c[i]].Length_10;
            i++;
        } while (i < n);
    }
    if (i == n)
        i--;
    int32_t last = i - 1;
    int32_t idx = seg.List_1c[last];
    Unknown_28rec* rec = &((Unknown_28rec*)self->Records_1c)[idx];
    cum -= rec->Length_10;
    int32_t section = idx % 3;
    if (idx / 3 != p11) {
        GP4_IAT(OutputDebugStringA_t, 0x5f0290)(GP4_ARRAY(const char, 0x00662c40));
        return;
    }

    for (int32_t j = 0; j < last; j++)
        acc = acc + gp4::x87::ext_f32(seg.Step_14) *
                        gp4::x87::ext_f32(((Unknown_28rec*)self->Records_1c)[seg.List_1c[j]].Scale_18);

    float accF = gp4::x87::narrow_f32(acc);
    int32_t d = *(int32_t*)(cursor + 0x38) - cum;
    int32_t* bounds = rec->Bounds_1c;
    int32_t k = 0;
    if (bounds[0] < d) {
        do {
            k++;
        } while (bounds[k] < d);
    }
    if (k == 0)
        k = 1;
    float t = gp4::x87::narrow_f32(gp4::x87::ext_i32(d - bounds[k - 1]) /
                                   gp4::x87::ext_i32(bounds[k] - bounds[k - 1]));
    float* sp = rec->Speeds_14;
    float s = gp4::x87::narrow_f32(
        (gp4::x87::ext_f32(seg.Step_14) * gp4::x87::ext_f32(sp[k - 1]) + acc) +
        ((gp4::x87::ext_f32(sp[k]) - gp4::x87::ext_f32(sp[k - 1])) * gp4::x87::ext_f32(seg.Step_14)) *
            gp4::x87::ext_f32(t));

    gp4::stdcall_<0x0055df83, int>(quat, seg.Quats_4c + (k - 1) * 4, seg.Quats_4c + k * 4, t);
    gp4::stdcall_<0x0055d0b3, int>(m, quat);

    float vx = -m[8];
    float vz = -m[10];
    float* xs = seg.Dists_44;
    int32_t h = 0;
    if (xs[0] < s) {
        do {
            h++;
        } while (xs[h] < s);
    }
    if (h == 0)
        h = 1;
    float px, py;
    {
        gp4::x87::Ext u = (gp4::x87::ext_f32(s) - gp4::x87::ext_f32(xs[h - 1])) /
                          (gp4::x87::ext_f32(xs[h]) - gp4::x87::ext_f32(xs[h - 1]));
        float* pts = seg.Points_48;
        px = gp4::x87::narrow_f32((gp4::x87::ext_f32(pts[2 * h]) - gp4::x87::ext_f32(pts[2 * h - 2])) * u +
                                  gp4::x87::ext_f32(pts[2 * h - 2]));
        py = gp4::x87::narrow_f32((gp4::x87::ext_f32(pts[2 * h + 1]) - gp4::x87::ext_f32(pts[2 * h - 1])) * u +
                                  gp4::x87::ext_f32(pts[2 * h - 1]));
    }
    gp4::thiscall_<0x004de0c0, int>(self->Q_20, p2, p3, px, py, ((uint32_t*)p7)[0], ((uint32_t*)p7)[1]);
    gp4::thiscall_<0x004e2100, int>(self, vx, vz, ((uint32_t*)p10)[0], ((uint32_t*)p10)[1]);

    out->Out30 = self->P1_08[0];
    out->Out34 = self->P1_08[1];
    out->Count40 = self->Count_0c + 1;

    const GetProcessHeap_t getProcessHeap = GP4_IAT(GetProcessHeap_t, 0x5f02a4);
    const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x5f02a8);
    out->Buf1_48 = (float*)heapAlloc(getProcessHeap(), 0, (uint32_t)out->Count40 * 8);
    out->Buf3_4c = (uint8_t*)heapAlloc(getProcessHeap(), 0, (uint32_t)out->Count40 << 4);
    ((uint32_t*)out->Buf1_48)[0] = 0;
    ((uint32_t*)out->Buf1_48)[1] = 0;
    ((uint32_t*)out->Buf3_4c)[0] = 0;
    ((uint32_t*)out->Buf3_4c)[1] = 0;
    ((uint32_t*)out->Buf3_4c)[2] = 0;
    ((uint32_t*)out->Buf3_4c)[3] = 0x3f800000;

    for (int32_t a = 1; a < out->Count40; a++) {
        ((uint32_t*)out->Buf1_48)[2 * a] = self->P2_04[2 * a - 2];
        ((uint32_t*)out->Buf1_48)[2 * a + 1] = self->P2_04[2 * a - 1];
        float* p1 = self->P1_08;
        m[0] = -p1[2 * a - 1];
        m[10] = -p1[2 * a - 1];
        ((uint32_t*)m)[2] = ((uint32_t*)p1)[2 * a - 2];
        m[8] = -p1[2 * a - 2];
        gp4::stdcall_<0x0055d941, int>(out->Buf3_4c + a * 0x10, m);
    }

    float total = 0.0f;
    out->Buf2_44 = (float*)GP4_IAT(HeapAlloc_t, 0x5f02a8)(getProcessHeap(), 0,
                                                          (uint32_t)out->Count40 << 2);
    *(uint32_t*)out->Buf2_44 = 0;
    out->Buf2_44[1] = gp4::x87::narrow_f32(gp4::x87::ext_f32(s) - gp4::x87::ext_f32(accF));
    if (out->Count40 > 2) {
        gp4::x87::Ext len = gp4::x87::ext_f32(total);
        int32_t c = 2;
        do {
            float* b = out->Buf1_48;
            gp4::x87::Ext dx = gp4::x87::ext_f32(b[2 * c]) - gp4::x87::ext_f32(b[2 * c - 2]);
            gp4::x87::Ext dy = gp4::x87::ext_f32(b[2 * c + 1]) - gp4::x87::ext_f32(b[2 * c - 1]);
            len = len + gp4::x87::fsqrt(dx * dx + dy * dy);
            out->Buf2_44[c] = gp4::x87::narrow_f32(len + gp4::x87::ext_f32(out->Buf2_44[1]));
            c++;
        } while (c < out->Count40);
        total = gp4::x87::narrow_f32(len);
    }

    int32_t off = base3 * 0x28;
    Unknown_28rec* group = (Unknown_28rec*)(self->Records_1c + off);
    float scaleA = group[0].Scale_18;
    float scaleB = group[1].Scale_18;
    float scaleC = group[2].Scale_18;

    if (section == 0) {
        GP4_IAT(OutputDebugStringA_t, 0x5f0290)(GP4_ARRAY(const char, 0x00662be4));
        gp4::x87::Ext tc = gp4::x87::ext_f32(total) - gp4::x87::ext_f32(scaleC);
        gp4::x87::Ext q = (tc - gp4::x87::ext_f32(scaleA)) / gp4::x87::ext_f32(scaleB);
        gp4::Regs r{};
        r.st_in = 1;
        gp4::x87::set_in_st(r, 0, q);
        gp4::call_regs(0x005daabc, r);
        int32_t count = (int32_t)r.eax;
        if ((gp4::x87::fcom(q - gp4::x87::ext_i32(count),
                            gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0424))) & 0x4100) == 0)
            count++;
        out->Out14 = gp4::x87::narrow_f32(
            gp4::x87::ext_f32(total) /
            ((gp4::x87::ext_i32(count) * gp4::x87::ext_f32(scaleB) + gp4::x87::ext_f32(scaleC)) +
             gp4::x87::ext_f32(scaleA)));
        uint32_t st = (gp4::x87::fcom(tc, gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0420))) >> 8) & 5;
        if (st == 1 || st == 4) {
            if (out->Ptr1c == 0)
                out->Ptr1c = (int32_t*)GP4_IAT(HeapAlloc_t, 0x5f02a8)(getProcessHeap(), 0, 4);
            out->Out18 = 1;
            out->Ptr1c[0] = base3 + 2;
        } else {
            out->Out18 = count + 2;
            if (out->Ptr1c != 0) {
                GP4_IAT(HeapFree_t, 0x5f02a0)(getProcessHeap(), 0, out->Ptr1c);
                out->Ptr1c = 0;
            }
            out->Ptr1c = (int32_t*)GP4_IAT(HeapAlloc_t, 0x5f02a8)(getProcessHeap(), 0,
                                                                  (uint32_t)out->Out18 << 2);
            out->Ptr1c[0] = base3;
            int32_t w = 1;
            if (out->Out18 - 1 > 0) {
                int32_t c = 0;
                do {
                    out->Ptr1c[w] = base3 + 1;
                    w++;
                    c++;
                } while (c < out->Out18 - 1);
            }
            out->Ptr1c[w] = base3 + 2;
        }
        out->Out28 = ((uint32_t*)p7)[0];
        out->Out2c = ((uint32_t*)p7)[1];
        out->Out38 = ((uint32_t*)p10)[0];
        out->Out3c = ((uint32_t*)p10)[1];
        out->In04 = 0;
        Unknown_28rec* g = (Unknown_28rec*)(self->Records_1c + off);
        out->Out10 = out->In0c + count + 2;
        out->Out08 = g[1].Length_10 * count + g[2].Length_10 + g[0].Length_10;
    } else if (section == 1) {
        GP4_IAT(OutputDebugStringA_t, 0x5f0290)(GP4_ARRAY(const char, 0x00662c08));
        gp4::x87::Ext tc = gp4::x87::ext_f32(total) - gp4::x87::ext_f32(scaleC);
        gp4::x87::Ext q = tc / gp4::x87::ext_f32(scaleB);
        gp4::Regs r{};
        r.st_in = 1;
        gp4::x87::set_in_st(r, 0, q);
        gp4::call_regs(0x005daabc, r);
        int32_t count = (int32_t)r.eax;
        if ((gp4::x87::fcom(q - gp4::x87::ext_i32(count),
                            gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0424))) & 0x4100) == 0)
            count++;
        out->Out14 = gp4::x87::narrow_f32(
            gp4::x87::ext_f32(total) /
            (gp4::x87::ext_i32(count) * gp4::x87::ext_f32(scaleB) + gp4::x87::ext_f32(scaleC)));
        uint32_t st = (gp4::x87::fcom(tc, gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0420))) >> 8) & 5;
        if (st == 1 || st == 4) {
            if (out->Ptr1c == 0)
                out->Ptr1c = (int32_t*)GP4_IAT(HeapAlloc_t, 0x5f02a8)(getProcessHeap(), 0, 4);
            out->Out18 = 1;
            out->Ptr1c[0] = base3 + 2;
        } else {
            if (out->Ptr1c != 0) {
                GP4_IAT(HeapFree_t, 0x5f02a0)(getProcessHeap(), 0, out->Ptr1c);
                out->Ptr1c = 0;
            }
            out->Out18 = count + 1;
            out->Ptr1c = (int32_t*)GP4_IAT(HeapAlloc_t, 0x5f02a8)(getProcessHeap(), 0,
                                                                  (uint32_t)(count + 1) << 2);
            int32_t w = 0;
            if (out->Out18 - 1 > 0) {
                do {
                    out->Ptr1c[w] = base3 + 1;
                    w++;
                } while (w < out->Out18 - 1);
            }
            out->Ptr1c[w] = base3 + 2;
        }
        out->Out28 = ((uint32_t*)p7)[0];
        out->Out2c = ((uint32_t*)p7)[1];
        out->Out38 = ((uint32_t*)p10)[0];
        out->Out3c = ((uint32_t*)p10)[1];
        out->In04 = 0;
        Unknown_28rec* g = (Unknown_28rec*)(self->Records_1c + off);
        out->Out10 = out->In0c + count + 1;
        out->Out08 = g[1].Length_10 * count + g[2].Length_10;
    } else if (section == 2) {
        GP4_IAT(OutputDebugStringA_t, 0x5f0290)(GP4_ARRAY(const char, 0x00662c2c));
    }

    *(int32_t*)(self->Cursors_48 + p3 * 0xa0 + 0x38) = d;
}
GP4_IMPL(0x004e2ad0, FUN_004e2ad0, "thiscall(ptr[0x80]:{0x04:ptr[0x100]:{0*21/8:f32{=0.0,1.0,-1.0,0.5,-0.5}, 4*21/8:f32{=0.0,1.0,-1.0,0.5,-0.5}}, 0x08:ptr[0x100]:{0*21/8:f32{=0.0,1.0,-1.0,0.5,-0.5}, 4*21/8:f32{=0.0,1.0,-1.0,0.5,-0.5}}, 0x0c:i32[0..8], 0x1c:ptr[0x200]:{0x10*9/0x28:i32[1..8], 0x14*9/0x28:ptr[0x40]:{0:f32{=1.0},4:f32{=2.0},8:f32{=4.0},0xc:f32{=5.0}}, 0x18*9/0x28:f32{=0.25,0.5,1.0,2.0}, 0x1c*9/0x28:ptr[0x40]:{0:i32{=0},4:i32{=3},8:i32{=7},0xc:i32{=12},0x10:i32{=10000}}}, 0x20:ptr[0x100]:{0x08:ptr[0x20]:bytes, 0x0c:ptr[0x20]:bytes, 0x80:u8{=0}, 0x81:u8{=0}}, 0x48:ptr[0x280]:{0x28*4/0xa0:i32[0..1], 0x38*4/0xa0:i32[0..20]}, 0x4c:ptr[0x80]:{0x1c*4/0x20:ptr[0x10]:{4:ptr[0xa8]:{0x14*2/0x50:f32{=0.5,1.0,2.0}, 0x18*2/0x50:i32[2..4], 0x1c*2/0x50:ptr[0x20]:i32[0..5], 0x44*2/0x50:ptr[0x40]:{0:f32{=0.0},4:f32{=2.0},8:f32{=4.0},0xc:f32{=8.0},0x10:f32{=10000.0}}, 0x48*2/0x50:ptr[0x40]:{0*16/4:f32{=0.0,1.0,-1.0,0.5,3.0}}, 0x4c*2/0x50:ptr[0x80]:{0*24/4:f32{=0.0,1.0,-1.0,0.5}}}}}}, i32[0..3], i32[0..3], ptr[0x100]:{4:i32[0..15], 0xc:i32[0..15], 0x1c:u32{=0}}, i32, i32, ptr[0x20]:{0:f32{=0.5,1.0}, 4:f32{=0.5,1.0}}, i32, i32, ptr[0x20]:{0:f32{=0.5,1.0}, 4:f32{=0.5,1.0}}, i32{=0,1}) -> void; gfields={0x006627f0:f32{=1.0}, 0x006627f4:f32{=1.0}, 0x006627f8:f32{=1.0}, 0x00a96a8c:u32{=0}, 0x00a539bc:ptr[0x20]:{0:u8{=1}}, 0x00a539c0:u32{=0}}")
