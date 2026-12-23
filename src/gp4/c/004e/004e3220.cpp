#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_004e3220_self {
    uint8_t pad00[4];
    uint32_t* P2_04;
    uint32_t* P1_08;
    int32_t Count_0c;
    uint8_t pad10[0xc];
    uint8_t* Records_1c;
    uint32_t* Q_20;
};
struct Unknown_78rec {
    uint8_t pad00[0x10];
    int32_t i10;
    uint8_t pad14[4];
    float f18;
    uint8_t pad1c[0x1c];
    int32_t i38;
    uint8_t pad3c[4];
    float f40;
    uint8_t pad44[0x1c];
    int32_t i60;
    uint8_t pad64[4];
    float f68;
    uint8_t pad6c[0xc];
};
struct Unknown_004e3220_out {
    uint8_t pad00[4];
    int32_t In04;
    int32_t Out08;
    int32_t In0c;
    int32_t Out10;
    float Out14;
    int32_t Out18;
    uint8_t* Ptr1c;
    uint8_t pad20[8];
    int32_t Out28;
    int32_t Out2c;
    int32_t Out30;
    int32_t Out34;
    int32_t Out38;
    int32_t Out3c;
    int32_t Count40;
    uint8_t* Buf2_44;
    uint8_t* Buf1_48;
    uint8_t* Buf3_4c;
};
struct Slot4 { uint32_t v[4]; };
#pragma pack(pop)

typedef void* (__stdcall *GetProcessHeap_t)(void);
typedef void* (__stdcall *HeapAlloc_t)(void*, uint32_t, uint32_t);
typedef int (__stdcall *HeapFree_t)(void*, uint32_t, void*);

// Rebuilds a per-record renderer state: calls the geometry helpers, copies the
// point pairs into a fresh buffer while folding each pair into a 4x4 matrix, accumulates
// the cumulative arc length, rounds a quotient into an index n, then either allocates a
// 4-byte slot or an (n+2)-entry index table.
// Spec pins param_4+0x1c to null, so the HeapFree/reuse branches (0x4e34e7, 0x4e34a9,
// 0x4e34e5) stay untested; the band globals 0x5f0420/0x5f0880/0x5f0f7c and 0x004e2100's
// thresholds are read-only image data and keep their image values.
// FUNCTION: GP4 0x004e3220
int __fastcall FUN_004e3220(Unknown_004e3220_self* self, void* /*edx*/, int32_t p2, int32_t p3,
                            Unknown_004e3220_out* p4, int32_t p5, uint32_t* p6, uint32_t* p7,
                            uint32_t p8, uint32_t p9, uint32_t* p10, int32_t p11) {
    float m[16] = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
                   0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f};

    gp4::thiscall_<0x004de0c0, int>(self->Q_20, p2, p3, p5, p6, p7[0], p7[1]);

    Slot4 slots = {p8, p9, (uint32_t)(uintptr_t)p10, (uint32_t)p11};
    gp4::stdcall_<0x004e3bf0, void>(&slots);
    p8 = slots.v[0];   // the callee snaps the argument slots v[0]/v[1] when out of band
    p9 = slots.v[1];
    gp4::stdcall_<0x004e3bf0, void>(p10);

    gp4::thiscall_<0x004e2100, int>(self, p8, p9, p10[0], p10[1]);

    uint32_t* P1 = self->P1_08;
    int32_t count = self->Count_0c;
    p4->Out30 = (int32_t)P1[0];
    p4->Out34 = (int32_t)P1[1];
    p4->Count40 = count;

    const GetProcessHeap_t getProcessHeap = GP4_IAT(GetProcessHeap_t, 0x5f02a4);
    const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x5f02a8);

    uint8_t* buf1 = (uint8_t*)heapAlloc(getProcessHeap(), 0, (uint32_t)count * 8);
    uint8_t* buf2 = (uint8_t*)heapAlloc(getProcessHeap(), 0, (uint32_t)count * 4 + 4);
    uint8_t* buf3 = (uint8_t*)heapAlloc(getProcessHeap(), 0, (uint32_t)count << 4);
    p4->Buf1_48 = buf1;
    p4->Buf2_44 = buf2;
    p4->Buf3_4c = buf3;

    if (count > 0) {
        for (int32_t i = 0; i < count; i++) {
            uint32_t* p2r = self->P2_04;
            uint32_t* p1r = self->P1_08;
            uint32_t* b1 = (uint32_t*)buf1;
            b1[2 * i] = p2r[2 * i];
            b1[2 * i + 1] = p2r[2 * i + 1];
            float* pf = (float*)((uint8_t*)p1r + i * 8);
            m[0] = -pf[1];
            m[10] = -pf[1];
            m[2] = pf[0];
            m[8] = -pf[0];
            gp4::stdcall_<0x0055d941, int>(buf3 + i * 0x10, m);
        }
    }

    gp4::x87::Ext acc = gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0420));
    *(int32_t*)buf2 = 0;
    if (count > 1) {
        float* q = (float*)buf1;
        for (int32_t i = 1; i < count; i++) {
            gp4::x87::Ext dx = gp4::x87::ext_f32(q[2 * i]) - gp4::x87::ext_f32(q[2 * i - 2]);
            gp4::x87::Ext dy = gp4::x87::ext_f32(q[2 * i + 1]) - gp4::x87::ext_f32(q[2 * i - 1]);
            acc = acc + gp4::x87::fsqrt(dx * dx + dy * dy);
            ((float*)buf2)[i] = gp4::x87::narrow_f32(acc);
        }
    }

    Unknown_78rec* rec = (Unknown_78rec*)(self->Records_1c + p11 * 0x78);
    gp4::x87::Ext quot = ((acc - gp4::x87::ext_f32(rec->f18)) - gp4::x87::ext_f32(rec->f68))
                       / gp4::x87::ext_f32(rec->f40);

    gp4::Regs c{};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, quot);
    gp4::call_regs(0x005daabc, c);
    int32_t n0 = (int32_t)c.eax;
    int32_t n = n0;
    gp4::x87::Ext frac = quot - gp4::x87::ext_i32(n0);
    if ((gp4::x87::fcom(frac, gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0424))) & 0x4100) == 0)
        n = n0 + 1;

    gp4::x87::Ext denom = (gp4::x87::ext_i32(n) * gp4::x87::ext_f32(rec->f40)
                           + gp4::x87::ext_f32(rec->f68)) + gp4::x87::ext_f32(rec->f18);
    p4->Out14 = gp4::x87::narrow_f32(acc / denom);

    gp4::x87::Ext tv = gp4::x87::ext_f32(rec->f68) + gp4::x87::ext_f32(rec->f18);
    gp4::x87::Ext v = acc - tv;
    uint32_t st = gp4::x87::fcom(v, gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0420)));
    bool allocPath = (((st >> 8) & 5) == 1 || ((st >> 8) & 5) == 4);

    if (allocPath) {
        if (p4->Ptr1c == 0)
            p4->Ptr1c = (uint8_t*)GP4_IAT(HeapAlloc_t, 0x5f02a8)(getProcessHeap(), 0, 4);
        *(int32_t*)p4->Ptr1c = p11 * 3 + 2;
        p4->Out18 = 1;
        p4->Out10 = p4->In0c + 1;
        p4->Out08 = rec->i60 + p4->In04;
    } else {
        if (p4->Ptr1c != 0) {
            GP4_IAT(HeapFree_t, 0x5f02a0)(getProcessHeap(), 0, p4->Ptr1c);
            p4->Ptr1c = 0;
        }
        int32_t* newbuf = (int32_t*)GP4_IAT(HeapAlloc_t, 0x5f02a8)(getProcessHeap(), 0,
                                                                  (uint32_t)(n + 2) * 4);
        p4->Ptr1c = (uint8_t*)newbuf;
        p4->Out18 = n + 2;
        newbuf[0] = p11 * 3;
        for (int32_t j = 1; j <= n; j++)
            newbuf[j] = p11 * 3 + 1;
        newbuf[n + 1] = p11 * 3 + 2;
        p4->Out10 = p4->In0c + (n + 2);
        p4->Out08 = rec->i38 * n + rec->i60 + rec->i10 + p4->In04;
    }

    p4->Out28 = (int32_t)p7[0];
    p4->Out2c = (int32_t)p7[1];
    p4->Out38 = (int32_t)p10[0];
    p4->Out3c = (int32_t)p10[1];
    return (int32_t)(uintptr_t)p10;
}
GP4_IMPL(0x004e3220, FUN_004e3220, "thiscall(ptr[0x200]:{0x04:ptr[0x100]:{0*21/8:f32{=0.0,1.0,-1.0,0.5,-0.5}, 4*21/8:f32{=0.0,1.0,-1.0,0.5,-0.5}}, 0x08:ptr[0x100]:{0*21/8:f32{=0.0,1.0,-1.0,0.5,-0.5}, 4*21/8:f32{=0.0,1.0,-1.0,0.5,-0.5}}, 0x0c:i32[0..21], 0x1c:ptr[0x400]:{0x10*4/0x78:i32[0..15], 0x18*4/0x78:f32{=0.5,1.0}, 0x38*4/0x78:i32[0..15], 0x40*4/0x78:f32{=1.0,2.0}, 0x60*4/0x78:i32[0..15], 0x68*4/0x78:f32{=0.5,1.0}}, 0x20:ptr[0x100]:{0x08:ptr[0x20]:bytes, 0x0c:ptr[0x20]:bytes, 0x80:u8{=0}, 0x81:u8{=0}}}, i32[0..3], i32[0..3], ptr[0x100]:{4:i32[0..15], 0xc:i32[0..15], 0x1c:u32{=0}}, i32[0..3], ptr[0x20]:bytes, ptr[0x20]:{0:f32{=1.0}, 4:f32{=0.5}}, ptr[0x20]:bytes, ptr[0x20]:bytes, ptr[0x20]:{0:f32{=0.5,1.0}, 4:f32{=0.5,1.0}}, i32[0..3]) -> i32; gfields={0x006627f0:f32{=1.0}, 0x006627f4:f32{=1.0}, 0x006627f8:f32{=1.0}, 0x00a96a8c:u32{=0}, 0x00a539bc:ptr[0x20]:{0:u8{=1}}, 0x00a539c0:u32{=0}}")
