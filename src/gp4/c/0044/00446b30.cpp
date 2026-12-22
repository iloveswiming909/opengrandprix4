#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Self_00446b30 {
    uint8_t  Pad00[0x5c];
    uint32_t Count5c;       // pass count; param_4 >= this -> early out
    uint8_t  Flag60;        // !=0 -> "alpha" state family (modes 1/2/3)
    uint8_t  Flag61;        // texture/alpha-enable flag
    uint8_t  Pad62[2];
    int32_t  TexIdx64;      // texture-table index (mode 4, 0x9f1854==0 arm)
    int32_t  TexIdx68;      // texture-table index (modes 2/5)
};
#pragma pack(pop)

#define DAT_005f0420 GP4_GLOBAL(float,    0x005f0420)
#define DAT_005f0428 GP4_GLOBAL(float,    0x005f0428)
#define DAT_005f0448 GP4_GLOBAL(float,    0x005f0448)
#define DAT_0063e18c GP4_GLOBAL(uint8_t,  0x0063e18c)
#define DAT_0063e190 GP4_GLOBAL(uint32_t, 0x0063e190)
#define DAT_0063e194 GP4_GLOBAL(uint32_t, 0x0063e194)
#define DAT_0063e198 GP4_GLOBAL(float,    0x0063e198)
#define DAT_009f180c GP4_GLOBAL(uint8_t,  0x009f180c)
#define MAT_009f1810 GP4_ARRAY(uint32_t,  0x009f1810)
#define DAT_009f1840 GP4_GLOBAL(uint32_t, 0x009f1840)
#define DAT_009f1844 GP4_GLOBAL(uint32_t, 0x009f1844)
#define DAT_009f1848 GP4_GLOBAL(uint32_t, 0x009f1848)
#define DAT_009f1850 GP4_GLOBAL(uint32_t, 0x009f1850)
#define DAT_009f1854 GP4_GLOBAL(uint8_t,  0x009f1854)
#define DAT_009f1856 GP4_GLOBAL(uint8_t,  0x009f1856)
#define DAT_009fb348 GP4_GLOBAL(uint32_t, 0x009fb348)
#define DAT_009fb3e4 GP4_GLOBAL(uint32_t, 0x009fb3e4)
#define DAT_009fb3ec GP4_GLOBAL(uint32_t, 0x009fb3ec)
#define DAT_009fb448 GP4_GLOBAL(uint32_t, 0x009fb448)

// ecx = render-state cache block (DAT_009fb3e4) for every queueing callee.
static void QRS_00446b30(gp4::Regs& c, uint32_t idx, uint32_t val) {
    uint32_t a[2] = { idx, val };
    c.ecx = DAT_009fb3e4;
    gp4_call_regs_stdcall(0x0044d290, &c, a, 2);
}
static void TSS_00446b30(gp4::Regs& c, uint32_t grp, uint32_t idx, uint32_t val) {
    uint32_t a[3] = { grp, idx, val };
    c.ecx = DAT_009fb3e4;
    gp4_call_regs_stdcall(0x0044d310, &c, a, 3);
}
// Device vtable call; args[] includes the device `this` as arg0.
static uint32_t VCALL_00446b30(gp4::Regs& c, uint32_t slot, const uint32_t* args, uint32_t n) {
    gp4_call_regs_stdcall(*(uint32_t*)(*(uint32_t*)args[0] + slot), &c, args, n);
    return c.eax;
}
static int32_t Ftol_00446b30(const gp4::x87::Ext& v) {
    gp4::Regs f = {};
    f.st_in = 1;
    gp4::x87::set_in_st(f, 0, v);
    gp4::call_regs(0x005daabc, f);
    return static_cast<int32_t>(f.eax);
}
// Material-slot cache at block+0x1fa8/0x1fac (does NOT touch +0x1fa4).
static void MatCache_00446b30(uint32_t mat) {
    uint32_t b = DAT_009fb3e4;
    if (*(int8_t*)(b + 0x1fac) < 0 || *(uint32_t*)(b + 0x1fa8) != mat) {
        *(uint32_t*)(b + 0x1fa8) = mat;
        *(uint8_t*)(b + 0x1fac) = 1;
    }
}
// Texture-slot cache at (block+voff, block+foff); also marks block+0x1fa4.
static void TexCache_00446b30(uint32_t foff, uint32_t voff, uint32_t v) {
    uint32_t b = DAT_009fb3e4;
    if (*(int8_t*)(b + foff) < 0 || *(uint32_t*)(b + voff) != v) {
        *(uint32_t*)(b + voff) = v;
        *(uint8_t*)(b + foff) = 1;
        *(uint8_t*)(b + 0x1fa4) = 1;
    }
}
// -1 index -> 0; else texture pointer field of record idx in the +0x24 table.
static uint32_t TexOf_00446b30(int32_t idx) {
    if (idx == -1) {
        return 0;
    }
    return *(uint32_t*)(*(uint32_t*)(DAT_009fb348 + 0x24) + (uint32_t)idx * 0x4c + 0x38);
}
// Copy the 0x40-byte transform block from the device block to the scratch
// buffer at 0x9f1810 and clear its three tail dwords.
static void CopyMat_00446b30() {
    uint32_t b = DAT_009fb3e4;
    for (int i = 0; i < 0x10; i++) {
        MAT_009f1810[i] = *(uint32_t*)(b + 0x2420 + i * 4);
    }
    DAT_009f1848 = 0;
    DAT_009f1844 = 0;
    DAT_009f1840 = 0;
}
// Device vtable slot 0x94 (SetTransform): (dev, 0x11, &0x9f1810).
static void SetXf_00446b30(gp4::Regs& c) {
    uint32_t a[3] = { *(uint32_t*)(DAT_009fb3e4 + 8), 0x11, 0x009f1810 };
    VCALL_00446b30(c, 0x94, a, 3);
}
// Device vtable slot 0xb8 (SetRenderState/clip): (dev, 0, flag); on a
// non-negative return the result is cached in block+0x534.
static void ClipCall_00446b30(gp4::Regs& c, uint32_t flag) {
    uint32_t a[3] = { *(uint32_t*)(DAT_009fb3e4 + 8), 0, flag };
    uint32_t r = VCALL_00446b30(c, 0xb8, a, 3);
    if (static_cast<int32_t>(r) >= 0) {
        *(uint32_t*)(DAT_009fb3e4 + 0x534) = flag;
    }
}

// FUNCTION: GP4 0x00446b30
int32_t __fastcall CGP4AdvancedCarShader_SetupPass(Self_00446b30* self, void* edx_, int32_t* param_2,
                               int32_t param_3, int32_t param_4) {
    (void)edx_;
    using namespace gp4::x87;
    gp4::Regs c = {};
    c.eflags = 0x202;
    const uint32_t p4 = static_cast<uint32_t>(param_4) & 0xff;
    if (self->Count5c <= p4) {
        return static_cast<int32_t>(p4);
    }
    int32_t* tab1 = *reinterpret_cast<int32_t**>(DAT_009fb448 + 0x20c);
    int32_t* tab2 = *reinterpret_cast<int32_t**>(DAT_009fb448 + 0x204);
    DAT_009fb3ec = reinterpret_cast<uint32_t>(param_2);
    if (*(uint32_t*)(DAT_009fb3e4 + 0x24a0) != reinterpret_cast<uint32_t>(self)) {
        *(uint32_t*)(DAT_009fb3e4 + 0x24a0) = reinterpret_cast<uint32_t>(self);
        DAT_009f1850 = 0;
        QRS_00446b30(c, 0x8d, 1);
        QRS_00446b30(c, 0x91, 1);
        QRS_00446b30(c, 0x93, 0);
        QRS_00446b30(c, 0x92, 0);
        QRS_00446b30(c, 0x94, 0);
        QRS_00446b30(c, 0x89, 0);
        QRS_00446b30(c, 0x1d, 0);
        c.ecx = DAT_009fb3e4;
        gp4::call_regs(0x0044cb50, c);
        TSS_00446b30(c, 0, 0x18, 0);
        TSS_00446b30(c, 1, 0x18, 0);
        QRS_00446b30(c, 0x8e, 0);
    }
    int32_t mi = tab2[param_2[8]];
    uint32_t mat = 0;
    if (mi != -1) {
        mat = *(uint32_t*)(DAT_009fb348 + 0x28) + 4 + static_cast<uint32_t>(mi) * 0x54;
    }
    DAT_0063e18c = 0;
    int32_t tex = 0;
    if ((fcom(ext_f32(*(float*)(mat + 0x30)), ext_f32(DAT_005f0420)) & 0x4100) != 0) {
        // material alpha <= threshold: the transparent-state family
        if ((DAT_009f180c & 1) == 0) {
            DAT_009f180c = DAT_009f180c | 1;
            uint32_t aa[1] = { 0x00448060u };
            gp4::call_regs_cdecl(0x005daa79, c, aa);
        }
        if (self->Flag60 == 0) {
            self->Count5c = (DAT_0063e194 != 0) + 2;
            if (p4 == 0) {
                // mode 4
                DAT_0063e18c = 1;
                CopyMat_00446b30();
                if (DAT_009f1850 != 4) {
                    DAT_009f1850 = 4;
                    uint32_t uVar11;
                    if (DAT_009f1854 == 0) {
                        QRS_00446b30(c, 0x89, 0);
                        QRS_00446b30(c, 0x1b, 0);
                        QRS_00446b30(c, 0xf, 0);
                        QRS_00446b30(c, 0x2f, 0);
                        QRS_00446b30(c, 0xe, 1);
                        QRS_00446b30(c, 7, 1);
                        QRS_00446b30(c, 0x1c, 0);
                        TSS_00446b30(c, 1, 0xd, 2);
                        TSS_00446b30(c, 1, 0xe, 2);
                        TSS_00446b30(c, 1, 0x19, 2);
                        TSS_00446b30(c, 0, 0xb, 0);
                        TSS_00446b30(c, 0, 0x18, 0);
                        TSS_00446b30(c, 0, 2, 2);
                        TSS_00446b30(c, 0, 1, 2);
                        TSS_00446b30(c, 0, 3, 0);
                        TSS_00446b30(c, 0, 5, 2);
                        TSS_00446b30(c, 0, 4, 2);
                        TSS_00446b30(c, 0, 6, 0);
                        TexCache_00446b30(0x1f9d, 0x1f80, TexOf_00446b30(self->TexIdx64));
                        QRS_00446b30(c, 0x8f, 0);
                        SetXf_00446b30(c);
                        TSS_00446b30(c, 1, 0xb, 0x10000);
                        TSS_00446b30(c, 1, 0x18, 3);
                        TSS_00446b30(c, 1, 2, 2);
                        TSS_00446b30(c, 1, 1, 4);
                        TSS_00446b30(c, 1, 3, 1);
                        TSS_00446b30(c, 1, 5, 2);
                        TSS_00446b30(c, 1, 4, 2);
                        TSS_00446b30(c, 1, 6, 1);
                        TexCache_00446b30(0x1f9e, 0x1f84, 0);
                        TSS_00446b30(c, 2, 1, 1);
                        uVar11 = 2;
                    }
                    else {
                        if (self->Flag61 == 0) {
                            QRS_00446b30(c, 0x89, 0);
                            ClipCall_00446b30(c, 0);
                        }
                        else {
                            QRS_00446b30(c, 0x89, 1);
                            ClipCall_00446b30(c, 1);
                        }
                        MatCache_00446b30(mat);
                        QRS_00446b30(c, 0x8d, 0);
                        QRS_00446b30(c, 0x1b, 0);
                        QRS_00446b30(c, 0x1d, 0);
                        QRS_00446b30(c, 0xf, 0);
                        QRS_00446b30(c, 0x1c, 0);
                        QRS_00446b30(c, 0x2f, 0);
                        QRS_00446b30(c, 0xe, 1);
                        QRS_00446b30(c, 7, 1);
                        QRS_00446b30(c, 0x8f, 0);
                        TSS_00446b30(c, 0, 0xb, 0);
                        TSS_00446b30(c, 0, 0x18, 0);
                        TexCache_00446b30(0x1f9c, 0x1f7c, TexOf_00446b30(tab1[param_2[0]]));
                        TSS_00446b30(c, 0, 3, 0);
                        TSS_00446b30(c, 0, 1, 3);
                        TSS_00446b30(c, 0, 2, 2);
                        TSS_00446b30(c, 0, 6, 0);
                        TSS_00446b30(c, 0, 4, 3);
                        TSS_00446b30(c, 0, 5, 2);
                        TexCache_00446b30(0x1f9d, 0x1f80, 0);
                        TSS_00446b30(c, 1, 1, 1);
                        uVar11 = 1;
                    }
                    TSS_00446b30(c, uVar11, 4, 1);
                }
                tex = tab1[*(int32_t*)DAT_009fb3ec];
                goto L_00447dc5;
            }
            if (p4 != 1) {
                if (p4 == 2) {
                    // mode 7
                    DAT_0063e18c = 1;
                    if (DAT_009f1850 == 7) {
                        goto L_00447fe0;
                    }
                    DAT_009f1850 = 7;
                    QRS_00446b30(c, 0x89, 0);
                    QRS_00446b30(c, 0xe, 0);
                    QRS_00446b30(c, 0x8f, 0);
                    QRS_00446b30(c, 0x1c, 0);
                    TexCache_00446b30(0x1f9c, 0x1f7c, TexOf_00446b30(tab1[param_2[2]]));
                    TSS_00446b30(c, 0, 0xb, 1);
                    TSS_00446b30(c, 0, 2, 2);
                    TSS_00446b30(c, 0, 1, 2);
                    TSS_00446b30(c, 0, 3, 3);
                    TSS_00446b30(c, 0, 5, 2);
                    TSS_00446b30(c, 0, 4, 2);
                    TSS_00446b30(c, 0, 6, 3);
                    TexCache_00446b30(0x1f9d, 0x1f80, 0);
                    TSS_00446b30(c, 1, 4, 1);
                    TSS_00446b30(c, 1, 1, 1);
                    TSS_00446b30(c, 0, 0xd, 3);
                    TSS_00446b30(c, 0, 0xe, 3);
                    TSS_00446b30(c, 0, 0x19, 3);
                    QRS_00446b30(c, 0x1b, 1);
                    QRS_00446b30(c, 0xf, 0);
                    QRS_00446b30(c, 0x2f, 0);
                    QRS_00446b30(c, 0x13, 1);
                    QRS_00446b30(c, 0x14, 3);
                }
                goto L_00447fd7;
            }
            // mode 5
            DAT_0063e18c = static_cast<uint8_t>(p4);
            if (DAT_009f1850 != 5) {
                DAT_009f1850 = 5;
                QRS_00446b30(c, 0x89, 0);
                QRS_00446b30(c, 0xe, 0);
                QRS_00446b30(c, 7, 1);
                QRS_00446b30(c, 0x1c, self->Flag61 != 0 ? 1u : 0u);
                TSS_00446b30(c, 0, 2, 2);
                TSS_00446b30(c, 0, 1, 3);
                TSS_00446b30(c, 0, 3, 3);
                TSS_00446b30(c, 0, 5, 2);
                TSS_00446b30(c, 0, 4, 4);
                TSS_00446b30(c, 0, 6, 3);
                TSS_00446b30(c, 0, 0xb, 0);
                TSS_00446b30(c, 0, 0x18, 0);
                TSS_00446b30(c, 1, 0xb, 0x30001);
                QRS_00446b30(c, 0x8f, 1);
                SetXf_00446b30(c);
                TSS_00446b30(c, 1, 0x18, 3);
                TSS_00446b30(c, 1, 0xd, 2);
                TSS_00446b30(c, 1, 0xe, 2);
                TSS_00446b30(c, 1, 0x19, 2);
                TSS_00446b30(c, 1, 2, 1);
                TSS_00446b30(c, 1, 3, 2);
                TSS_00446b30(c, 1, 5, 1);
                TSS_00446b30(c, 1, 6, 2);
                TexCache_00446b30(0x1f9e, 0x1f84, 0);
                TSS_00446b30(c, 2, 4, 1);
                TSS_00446b30(c, 2, 1, 1);
                QRS_00446b30(c, 0x1b, 1);
                QRS_00446b30(c, 0xf, 0);
                QRS_00446b30(c, 0x2f, 0);
                QRS_00446b30(c, 0x13, 2);
                QRS_00446b30(c, 0x14, DAT_009f1856 == 0 ? 2u : 1u);
                if (DAT_0063e190 == 0) {
                    TexCache_00446b30(0x1f9d, 0x1f80, 0);
                    TSS_00446b30(c, 1, 4, 1);
                    TSS_00446b30(c, 1, 1, 1);
                }
                else {
                    TexCache_00446b30(0x1f9d, 0x1f80, TexOf_00446b30(self->TexIdx68));
                    if (DAT_009f1856 == 0) {
                        TSS_00446b30(c, 1, 1, 0x12);
                    }
                    else {
                        TSS_00446b30(c, 1, 1, 3);
                    }
                    TSS_00446b30(c, 1, 4, 2);
                }
            }
            {
                uint32_t f = static_cast<uint32_t>(
                    Ftol_00446b30(ext_f32(DAT_0063e198) * ext_f32(DAT_005f0448)));
                QRS_00446b30(c, 0x3c, f << 0x18);
            }
            goto L_00447db7;
        }
        self->Count5c = (DAT_0063e194 != 0) + 1;
        if (p4 == 0) {
            // mode 2
            DAT_0063e18c = 1;
            if (DAT_009f1850 != 2) {
                DAT_009f1850 = 2;
                MatCache_00446b30(mat);
                QRS_00446b30(c, 0x1b, 0);
                QRS_00446b30(c, 0xf, 0);
                QRS_00446b30(c, 0x2f, 0);
                QRS_00446b30(c, 0xe, 1);
                if (self->Flag61 == 0) {
                    QRS_00446b30(c, 0x1c, 0);
                    QRS_00446b30(c, 0x89, 0);
                    ClipCall_00446b30(c, 0);
                }
                else {
                    QRS_00446b30(c, 0x1c, 1);
                    QRS_00446b30(c, 0x89, 1);
                    ClipCall_00446b30(c, 1);
                }
                MatCache_00446b30(mat);
                QRS_00446b30(c, 0x8d, 0);
                TSS_00446b30(c, 0, 2, 2);
                TSS_00446b30(c, 0, 1, 4);
                TSS_00446b30(c, 0, 3, 0);
                TSS_00446b30(c, 0, 5, 2);
                TSS_00446b30(c, 0, 4, 2);
                TSS_00446b30(c, 0, 6, 0);
                TSS_00446b30(c, 0, 0xb, 0);
                TSS_00446b30(c, 0, 0x18, 0);
                CopyMat_00446b30();
                TSS_00446b30(c, 1, 0xb, 0x30001);
                QRS_00446b30(c, 0x8f, 1);
                SetXf_00446b30(c);
                TSS_00446b30(c, 1, 0x18, 3);
                TSS_00446b30(c, 1, 0xd, 2);
                TSS_00446b30(c, 1, 0xe, 2);
                TSS_00446b30(c, 1, 0x19, 2);
                TSS_00446b30(c, 1, 2, 1);
                TSS_00446b30(c, 1, 3, 2);
                TSS_00446b30(c, 1, 5, 1);
                TSS_00446b30(c, 1, 6, 2);
                TexCache_00446b30(0x1f9e, 0x1f84, 0);
                TSS_00446b30(c, 2, 1, 1);
                TSS_00446b30(c, 2, 4, 1);
                if (DAT_0063e190 == 0) {
                    TexCache_00446b30(0x1f9d, 0x1f80, 0);
                    TSS_00446b30(c, 1, 1, 1);
                    TSS_00446b30(c, 1, 4, 1);
                }
                else {
                    TexCache_00446b30(0x1f9d, 0x1f80, TexOf_00446b30(self->TexIdx68));
                    TSS_00446b30(c, 1, 4, 2);
                    TSS_00446b30(c, 1, 1, 0x12);
                }
            }
            goto L_00447db7;
        }
        if (p4 == 1) {
            // mode 3
            DAT_0063e18c = static_cast<uint8_t>(p4);
            if (DAT_009f1850 == 3) {
                goto L_00447fe0;
            }
            DAT_009f1850 = 3;
            MatCache_00446b30(mat);
            QRS_00446b30(c, 0x89, 0);
            QRS_00446b30(c, 0xe, 0);
            QRS_00446b30(c, 0x8f, 0);
            QRS_00446b30(c, 0x1c, 0);
            QRS_00446b30(c, 0x89, 0);
            TSS_00446b30(c, 0, 0xb, 1);
            TSS_00446b30(c, 0, 2, 2);
            TSS_00446b30(c, 0, 1, 2);
            TSS_00446b30(c, 0, 3, 3);
            TSS_00446b30(c, 0, 5, 2);
            TSS_00446b30(c, 0, 4, 2);
            TSS_00446b30(c, 0, 6, 3);
            TSS_00446b30(c, 0, 0xd, 3);
            TSS_00446b30(c, 0, 0xe, 3);
            TSS_00446b30(c, 0, 0x19, 3);
            TexCache_00446b30(0x1f9d, 0x1f80, 0);
            TSS_00446b30(c, 1, 4, 1);
            TSS_00446b30(c, 1, 1, 1);
            QRS_00446b30(c, 0x1b, 1);
            QRS_00446b30(c, 0xf, 0);
            QRS_00446b30(c, 0x2f, 0);
            QRS_00446b30(c, 0x13, 1);
            QRS_00446b30(c, 0x14, 3);
            tex = tab1[param_2[2]];
            goto L_00447dc5;
        }
        goto L_00447fd7;
    }
    // material alpha > threshold: opaque state family
    if (p4 != 0) {
        DAT_0063e18c = 0;
        return 0;
    }
    // mode 1
    DAT_0063e18c = 1;
    if (DAT_009f1850 != 1) {
        DAT_009f1850 = 1;
        MatCache_00446b30(mat);
        QRS_00446b30(c, 0x89, 0);
        QRS_00446b30(c, 0x2f, 0);
        QRS_00446b30(c, 0xe, 1);
        QRS_00446b30(c, 0x8f, 0);
        TSS_00446b30(c, 0, 2, 2);
        TSS_00446b30(c, 0, 1, 4);
        TSS_00446b30(c, 0, 3, 3);
        TSS_00446b30(c, 0, 5, 2);
        TSS_00446b30(c, 0, 4, 2);
        TSS_00446b30(c, 0, 6, 0);
        TSS_00446b30(c, 0, 0xb, 0);
        TSS_00446b30(c, 0, 0x18, 0);
        TSS_00446b30(c, 1, 1, 1);
        TSS_00446b30(c, 1, 1, 1);
        QRS_00446b30(c, 0x1b, 1);
        QRS_00446b30(c, 0xf, 1);
        QRS_00446b30(c, 0x18, 0x80);
        QRS_00446b30(c, 0x19, 7);
        QRS_00446b30(c, 0x13, 2);
        QRS_00446b30(c, 0x14, 1);
    }
    {
        uint32_t rec = 0;
        if (static_cast<uint32_t>(param_2[9]) < *(uint32_t*)(DAT_009fb448 + 0x1b0)) {
            rec = *(uint32_t*)(DAT_009fb448 + 0x1b4) +
                  static_cast<uint32_t>(param_2[9]) * 0x34;
        }
        uint32_t arr = *(uint32_t*)(*(uint32_t*)(rec + 8) + 0x14);
        float x = *(float*)(arr + *(uint32_t*)(rec + 0xc) * 9 * 4 + 0x10);
        uint32_t v = static_cast<uint32_t>(Ftol_00446b30(
            (ext_f32(DAT_005f0428) - ext_f32(x)) * ext_f32(DAT_005f0448)));
        v = ((v | 0xffffff00u) << 8 | v) << 8 | v;
        QRS_00446b30(c, 0x3c, v);
    }
    tex = tab1[*(int32_t*)DAT_009fb3ec];
    goto L_00447dc5;

L_00447db7:
    tex = tab1[*(int32_t*)DAT_009fb3ec];
L_00447dc5:
    if (tex == -1) {
        tex = 0;
    }
    else {
        tex = static_cast<int32_t>(TexOf_00446b30(tex));
    }
    // LAB_004472d3:
    TexCache_00446b30(0x1f9c, 0x1f7c, static_cast<uint32_t>(tex));
L_00447fd7:
    if (DAT_0063e18c == 0) {
        return static_cast<int32_t>(c.eax);
    }
L_00447fe0:
    if (param_3 != 0) {
        int32_t first = param_2[0xb];
        uint32_t total = 0;
        uint32_t mn = 0xffffffff;
        uint32_t mx = 0;
        int32_t* p = param_2;
        int32_t n = param_3;
        uint32_t endv = 0;
        do {
            total += static_cast<uint32_t>(p[0xc]);
            uint32_t v = static_cast<uint32_t>(p[0xd]);
            if (v < mn) {
                mn = v;
            }
            endv = v + static_cast<uint32_t>(p[0xe]);
            if (endv > mx) {
                mx = endv;
            }
            p += 0x10;
            DAT_009fb3ec = reinterpret_cast<uint32_t>(p);
            n = n - 1;
        } while (n != 0);
        c.eax = endv;
        c.ecx = DAT_009fb3e4;
        gp4::call_regs(0x0044d440, c);
        uint32_t dev = *(uint32_t*)(DAT_009fb3e4 + 8);
        uint32_t a[6] = { dev, 4, mn, mx - mn, static_cast<uint32_t>(first) * 3, total };
        VCALL_00446b30(c, 0x11c, a, 6);
    }
    return static_cast<int32_t>(c.eax);
}
GP4_IMPL(0x00446b30, CGP4AdvancedCarShader_SetupPass,
         "thiscall(ptr[0x70]:{0x5c:u32{=0,1,2,3}, 0x60:u8{=0,1}, 0x61:u8{=0,1}, 0x64:i32{=-1,0,1}, 0x68:i32{=-1,0,1}}, ptr[0x100]:{0:i32{=0,1}, 8:i32{=0,1}, 0x20:u32[0..2], 0x24:u32[0..3], 0x2c:i32[0..4], 0x30*2/0x40:i32[0..300], 0x34*2/0x40:i32[0..300], 0x38*2/0x40:i32[0..300]}, i32{=0,1,2}, i32{=0,1,2,3}) -> i32; cases=2500; comfail=off; gfields={0x009fb3e4:ptr[0x24a4]:{8:ptr[0x10]:com=IDirect3DDevice8, 0x534:i32, 0x1f7c:nptr[0x50]:bytes, 0x1f80:nptr[0x50]:bytes, 0x1f84:nptr[0x50]:bytes, 0x1f9c:u8{=0,1,0x80}, 0x1f9d:u8{=0,1,0x80}, 0x1f9e:u8{=0,1,0x80}, 0x1fa4:u8{=0,1,0x80}, 0x1fa8:nptr[0x50]:bytes, 0x1fac:u8{=0,1,0x80}, 0x2420*16/4:u32, 0x24a0:u32}, 0x009fb448:ptr[0x210]:{0x1b0:u32{=4,6}, 0x1b4:ptr[0x120]:{8*4/0x34:ptr[0x18]:{0x14:ptr[0xa0]:{0x10*24/4:f32[0..2]}}, 0xc*4/0x34:i32[0..2]}, 0x204:ptr[0x10]:{0*4/4:i32{=0,1,2}}, 0x20c:ptr[0x10]:{0*4/4:i32{=-1,0,1,2}}}, 0x009fb348:ptr[0x2c]:{0x24:ptr[0x140]:{0x38*4/0x4c:nptr[0x50]:bytes}, 0x28:ptr[0xe0]:{0x34*3/0x54:f32[-100..100]}}, 0x009f1850:u32{=0,1,2,3,4,5,7}, 0x009f1854:u8{=0,1}, 0x009f1856:u8{=0,1}, 0x009f180c:u8{=0,1}, 0x0063e190:u32{=0,1}, 0x0063e194:u32{=0,1}, 0x0063e198:f32[0..1]}")
