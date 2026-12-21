#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct RecFlags_00458d50 {          // 0x14-byte records: table at this+0x1b8 and the E tables
    uint32_t Flags00;
    uint8_t Unknown04[0x0c];
    float F10;
};
struct LinkRec_00458d50 {           // 0x10-byte linked records at this+0x1c8
    int32_t Alt00;
    int32_t Next04;
    float F08;
    float Out0c;
};
struct WideRec_00458d50 {           // 0x3c-byte records at this+0x1bc
    uint8_t Unknown00[4];
    float F04;
    uint8_t Unknown08[0x34];
};
struct Entry_00458d50 {             // 0x34-byte records at this+0x1b4
    uint8_t Unknown00[8];
    RecFlags_00458d50** Table08;    // *Table08 is the E-record base
    int32_t Index0c;
    uint8_t Unknown10[0x24];
};
struct Unknown_00458d50 {
    uint8_t Unknown000[0x1b0];
    uint32_t Count1b0;
    Entry_00458d50* Entries1b4;
    RecFlags_00458d50* Table1b8;
    WideRec_00458d50* Table1bc;
    uint8_t Unknown1c0[8];
    LinkRec_00458d50* Links1c8;
    uint8_t Unknown1cc[0xb4];
    float F280;
    float F284;
    uint8_t Unknown288[4];
    float F28c;
    float F290;
};
struct Pos_00458d50 {
    uint8_t Unknown00[0x90];
    float Scale90;
    uint8_t Unknown94[0x18];
    float Xac;
    float Yb0;
    float Zb4;
};
#pragma pack(pop)

#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)
#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)
#define DAT_005f0518 GP4_GLOBAL(float, 0x005f0518)
#define DAT_005f0568 GP4_GLOBAL(double, 0x005f0568)
#define DAT_005f0570 GP4_GLOBAL(float, 0x005f0570)
#define DAT_005f0574 GP4_GLOBAL(float, 0x005f0574)
#define DAT_005f0578 GP4_GLOBAL(float, 0x005f0578)
#define DAT_0063ef80 GP4_GLOBAL(float, 0x0063ef80)
#define DAT_0063ef84 GP4_GLOBAL(float, 0x0063ef84)
#define DAT_0063ef88 GP4_GLOBAL(float, 0x0063ef88)

typedef gp4::x87::Ext Ext;

// "test ah,5"-style test: jumps on parity of (sw & mask) over the C0|C2 or C0|C3 bit pair.
static bool EvenPair(uint16_t sw, uint16_t mask) {
    uint16_t v = static_cast<uint16_t>(sw & mask);
    return v == 0 || v == mask;
}

static void FlagE_00458d50(RecFlags_00458d50* rec) {
    using namespace gp4::x87;
    uint16_t sw = fcom(ext_f32(rec->F10), ext_f32(DAT_005f0428));
    if (EvenPair(sw, 0x0500u)) rec->Flags00 &= ~0x40u;
    else rec->Flags00 |= 0x40u;
}

static void StoreF10_00458d50(Unknown_00458d50* self, int32_t best, float val) {
    if (best == -1) {
        for (uint32_t i = 0; i < self->Count1b0; ++i) {
            Entry_00458d50* e = &self->Entries1b4[i];
            RecFlags_00458d50* rec = (*e->Table08) + e->Index0c;
            rec->F10 = val;
            FlagE_00458d50(rec);
        }
    } else if (self->Entries1b4 && best >= 0 && best < static_cast<int32_t>(self->Count1b0)) {
        Entry_00458d50* e = &self->Entries1b4[best];
        RecFlags_00458d50* rec = (*e->Table08) + e->Index0c;
        rec->F10 = val;
        FlagE_00458d50(rec);
    }
}

// FUNCTION: GP4 0x00458d50
void __fastcall FUN_00458d50(Unknown_00458d50* self, void* /*edx*/, Pos_00458d50* pos,
                             int32_t index, float* pt, float scale) {
    using namespace gp4::x87;
    if (self->Table1b8[index].Flags00 & 0x10) return;

    Ext a = ext_f32(pos->Zb4) - ext_f32(pt[2]);
    Ext b = ext_f32(pos->Yb0) - ext_f32(pt[1]);
    Ext c = ext_f32(pos->Xac) - ext_f32(pt[0]);
    Ext d = fsqrt(a * a + (b * b + c * c)) - ext_f32(DAT_0063ef88) * ext_f32(scale);
    if (!(fcom(ext_f32(DAT_005f0420), d) & 0x4100u)) {
        d = ext_f32(DAT_005f0420);
    }
    Ext p = d * (ext_f32(pos->Scale90) * ext_f32(DAT_005f0578));
    const float v1c = narrow_f32(p);
    float v18 = narrow_f32(p * ext_f32(self->F280));
    uint16_t sw = fcom(ext_f32(self->F284), ext_f32(v18));
    if (EvenPair(sw, 0x0500u)) v18 = self->F284;

    int32_t best;
    Ext f1;
    if (self->Links1c8[index].Next04 == -1) {
        f1 = ext_f32(self->Links1c8[index].F08);
        best = index;
    } else if (index == -1) {
        f1 = ext_f32(DAT_005f0420);
        best = -1;
    } else {
        f1 = ext_f32(DAT_005f0420);
        best = -1;
        bool searching = true;
        int32_t cur = index;
        int32_t nxt;
        do {
            LinkRec_00458d50* rec = &self->Links1c8[cur];
            f1 = ext_f32(rec->F08);
            nxt = rec->Next04;
            if (searching) {
                if (nxt == -1) {
                    best = cur;
                } else {
                    Ext t;
                    if (fcom(ext_f32(self->F28c), ext_f32(DAT_005f0420)) & 0x4100u) {
                        t = ext_f32(rec->F08);
                    } else {
                        t = (fcom(ext_f32(rec->F08), ext_f32(self->F28c)) & 0x4100u)
                                ? ext_f32(rec->F08) : ext_f32(self->F28c);
                    }
                    sw = fcom(ext_f32(v18), t);
                    if (EvenPair(sw, 0x0500u)) {
                        self->Table1b8[cur].Flags00 |= 0x10;
                    } else {
                        searching = false;
                        best = cur;
                    }
                }
            } else {
                self->Table1b8[cur].Flags00 |= 0x10;
            }
            cur = nxt;
        } while (nxt != -1);
    }

    float v14;
    *reinterpret_cast<uint32_t*>(&v14) = 0x7f7fffff;
    *reinterpret_cast<uint32_t*>(&v18) = 0x7f7fffff;
    const float v20 = self->F290;
    bool cl = false;
    if (!(fcom(f1, ext_f32(DAT_005f0420)) & 0x4100u)) {
        v18 = narrow_f32(f1);
        if (!(fcom(ext_f32(self->F28c), ext_f32(DAT_005f0420)) & 0x4100u)) {
            sw = fcom(ext_f32(self->F28c), f1);
            if (!EvenPair(sw, 0x0500u)) v18 = self->F28c;
        }
        v14 = v1c;
        cl = true;
    } else if (!(fcom(ext_f32(self->F28c), ext_f32(DAT_005f0420)) & 0x4100u)) {
        v18 = self->F28c;
        v14 = v1c;
        int32_t ci = self->Links1c8[best].Alt00;
        if (ci == -1) ci = best;
        Ext g = ext_f32(self->Table1bc[ci].F04);
        v18 = narrow_f32(ext_f32(v18) + g);
        if (!(fcom(g, ext_f32(DAT_005f0420)) & 0x4100u)) {
            Ext h = g * ext_f32(DAT_005f0574);
            if (!(fcom(ext_f32(DAT_005f0518), h) & 0x4100u)) {
                h = ext_f32(DAT_005f0518);
            }
            Ext sq = fsqrt(h);
            v14 = narrow_f32(sq);
            Ext adj;
            if (!(fcom(sq, ext_f32(DAT_005f0570)) & 0x4100u)) {
                gp4::Regs rr = {};
                rr.st_in = 2;
                rr.st_out = 1;
                set_in_st(rr, 0, ext(DAT_005f0568));
                set_in_st(rr, 1, ext_f32(v14) - ext_f32(DAT_005f0570));
                gp4::call_regs(0x005dbcd0, rr);
                adj = out_st(rr, 0) + ext_f32(DAT_005f0570);
            } else {
                adj = sq;
            }
            v14 = narrow_f32(ext_f32(v1c) / adj);
            cl = true;
        }
    }
    self->Links1c8[best].Out0c = v14;
    if (!cl) return;
    if (!(fcom(ext_f32(v14), ext_f32(v18)) & 0x0100u)) {
        self->Table1b8[best].Flags00 |= 0x10;
        return;
    }

    Ext m = ext_f32(v20) * ext_f32(v18);
    sw = fcom(m, ext_f32(DAT_0063ef84));
    if (EvenPair(sw, 0x0500u)) {
        m = ext_f32(DAT_0063ef84);
    }
    Ext diff = ext_f32(v18) - m;
    if (!(fcom(ext_f32(DAT_0063ef80), diff) & 0x4100u)) {
        diff = ext_f32(DAT_0063ef80);
    }
    sw = fcom(ext_f32(v14), diff);
    if (!EvenPair(sw, 0x4100u)) {
        StoreF10_00458d50(self, best, 1.0f);
        return;
    }
    v18 = narrow_f32((ext_f32(v18) - ext_f32(v14)) / (ext_f32(v18) - diff));
    sw = fcom(ext_f32(DAT_005f0428), ext_f32(v18));
    if (!EvenPair(sw, 0x0500u)) {
        v18 = 1.0f;
    } else if (!(fcom(ext_f32(DAT_005f0420), ext_f32(v18)) & 0x4100u)) {
        v18 = 0.0f;
    } else {
        sw = fcom(ext_f32(DAT_005f0428), ext_f32(v18));
        if (!EvenPair(sw, 0x0500u)) v18 = 1.0f;
    }
    StoreF10_00458d50(self, best, v18);
}
GP4_IMPL(0x00458d50, FUN_00458d50,
         "thiscall(ptr[0x2a0]:{0x1b0:u32{=0,1,2},0x1b4:ptr[0x68]:{0x08*2/0x34:ptr[8]:{0:ptr[0x28]:{0*2/0x14:u32{=0,0x10,0x40},0x10*2/0x14:f32{=0.25,1.0,2.0}}},0x0c*2/0x34:i32{=0,1}},0x1b8:ptr[0x50]+0x14:{0*4/0x14:u32{=0,0x10}},0x1bc:ptr[0xf0]:{0x04*4/0x3c:u32{0x00000000,0x3f000000,0x3f800000,0x42c80000,0x49742400,0x7fc00000}},0x1c8:ptr[0x50]+0x10:{0x00:i32{=0,1,2},0x04:i32{=-1,0},0x10:i32{=-1,0,1,2},0x14:i32{=-1,1,2},0x20:i32{=-1,0,1,2},0x24:i32{=-1,2},0x30:i32{=-1,0,1,2},0x34:i32{=-1},0x08*4/0x10:u32{0xc2c80000,0x38d1b717,0x00000000,0x3f800000,0x42c80000,0x49742400,0x7fc00000},0x0c*4/0x10:f32},0x280:f32{=0.0,0.001,0.5,1.0,10.0,100.0},0x284:f32{=0.0,0.001,0.5,1.0,100.0},0x28c:u32{0xbf800000,0x00000000,0x38d1b717,0x3f000000,0x3f800000,0x42c80000,0x49742400,0x7fc00000},0x290:u32{0x00000000,0x3f800000,0x41200000,0x42c80000,0x49742400,0x7fc00000}}, ptr[0xc0]:{0x90:u32{0x00000000,0x38d1b717,0x3f000000,0x3f800000,0x41200000,0x42c80000,0x7fc00000},0xac*3/4:u32{0xbf800000,0xc2c80000,0x00000000,0x3f800000,0x42c80000,0x49742400,0x7fc00000}}, i32{=-1,0,1}, ptr[0x14]:{0*3/4:u32{0xbf800000,0xc2c80000,0x00000000,0x3f800000,0x42c80000}}, f32{=0.0,0.5,1.0,10.0,1000.0}) -> void")
