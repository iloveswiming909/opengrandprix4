#include <gp4/gp4.h>
#include <gp4/x87.h>

using namespace gp4::x87;

#pragma pack(push, 1)
struct Rec_004ab790 {
    int32_t  Id;        // +0x00: row of DAT_0064b358 and index into the object table
    int32_t  Slot;      // +0x04: column index, argument to the three callees
    float    Amount;    // +0x08: dividend scaled by this->Scale into Ratio
    float    Value;     // +0x0c: current value
    float    Ratio;     // +0x10: Amount / Scale (written each visit)
    int32_t  Quota;     // +0x14: rounded units for this record (written each visit)
    int32_t  Cap;       // +0x18: compared against the callees' returns
};
struct Sub_004ab790 {
    uint8_t  Unknown00[0xe8];
    int32_t  Count_e8;  // +0xe8: multiplied into the pow() result
};
struct Obj_004ab790 {
    uint8_t       Unknown00[0x8];
    Rec_004ab790  Recs[8];              // +0x08: Count records, stride 0x1c
    uint8_t       UnknownE8[0x3b48];
    int32_t       Count;                // +0x3c30: number of records visited
    uint8_t       Unknown3c34[0x8];
    uint32_t      Budget;               // +0x3c3c: total units to distribute
    float         Scale;                // +0x3c40: Amount divisor
    uint8_t       Unknown3c44[0xa58];
    Sub_004ab790* Sub;                  // +0x469c: block holding the +0xe8 multiplier
    uint8_t       Flag;                 // +0x46a0: when set, sentinel-Id records are skipped
    uint8_t       Unknown46a1[0x7];
    int32_t       Multiplier;           // +0x46a8: multiplied into the pow() result
};
#pragma pack(pop)

#define DAT_005f07c8 GP4_GLOBAL(double, 0x005f07c8)
#define DAT_0064b358 GP4_ARRAY(float, 0x0064b358)
#define DAT_00a64e68 GP4_GLOBAL(float, 0x00a64e68)
#define DAT_00a64f20 GP4_GLOBAL(uint32_t, 0x00a64f20)

// The CRT float-to-int routine (0x005daabc): fistp qword under a truncating control word.
static int32_t FToI(const Ext& v) {
    gp4::Regs c = {};
    c.st_in = 1;
    set_in_st(c, 0, v);
    gp4::call_regs(0x005daabc, c);
    return static_cast<int32_t>(c.eax);
}

// Distributes Budget units over the Count records: each visit computes a share
// (pow(base, exponent) * Sub->Count_e8 * Multiplier / 100 up front, then per record
// CRT-round(remaining * Amount / Scale) + carry), clamps it against what the callee
// reports below Cap, pushes the new scale through FUN_004874a0 and, when commit == 0,
// mirrors it into the DAT_0064b358 table.
// FUNCTION: GP4 0x004ab790
void __fastcall SceneParams_DistributeBudget(Obj_004ab790* self, void* /*edx*/, void** table, int32_t commit) {
    // CRT pow wrapper 0x005dbcd0: st0 = base, st1 = exponent -> st0 = base ^ exponent.
    gp4::Regs c = {};
    c.st_in = 2;
    c.st_out = 1;
    set_in_st(c, 0, ext(DAT_005f07c8));
    set_in_st(c, 1, ext_f32(DAT_00a64e68));
    gp4::call_regs(0x005dbcd0, c);
    Ext p = out_st(c, 0) * ext_i32(self->Sub->Count_e8) * ext_i32(self->Multiplier);
    int32_t leftover = 0;
    uint32_t share = static_cast<uint32_t>(FToI(p)) / 100;
    if (share > self->Budget) return;
    int32_t left = static_cast<int32_t>(self->Budget - share);
    if (left <= 0 || self->Count <= 0) return;
    Rec_004ab790* r = self->Recs;
    int32_t i = 0;
    while (left > 0) {
        if (static_cast<uint32_t>(r->Id) != DAT_00a64f20 || self->Flag == 0) {
            Ext q = ext_f32(r->Amount) / ext_f32(self->Scale);
            r->Ratio = narrow_f32(q);                       // fst dword keeps st0
            double a = narrow(ext_i32(left) * q);
            int32_t quota = FToI(ext(gp4::cdecl_<0x005db95b, double>(a))) + leftover;
            r->Quota = quota;
            if (quota > 0) {
                int32_t got = gp4::thiscall_<0x0048aba0, int32_t>(table[r->Id], r->Slot);
                int32_t diff = r->Cap - got;
                if (diff > 0) {
                    if (diff < quota) {
                        float m = static_cast<float>(gp4::stdcall_<0x0048ab70, double>(r->Slot));
                        if ((fcom(ext_f32(r->Value), ext_f32(m)) & 0x500) == 0x100)
                            m = r->Value;
                        gp4::thiscall_<0x004874a0, void>(table[r->Id], r->Slot, m);
                        if (commit == 0)
                            DAT_0064b358[r->Id * 25 + r->Slot] = m;
                        leftover = r->Quota - diff;
                        left -= diff;
                        r->Value = m;
                        r->Cap = got;
                    } else {
                        float out;
                        int32_t got2 = gp4::cdecl_<0x004ab6e0, int32_t>(
                            table[r->Id], static_cast<uint32_t>(r->Slot), r->Quota, r->Value, &out);
                        diff = r->Cap - got2;
                        if (diff < 1) {
                            leftover = r->Quota;
                        } else {
                            r->Cap = got2;
                            gp4::thiscall_<0x004874a0, void>(table[r->Id], r->Slot, out);
                            if (commit == 0)
                                DAT_0064b358[r->Id * 25 + r->Slot] = out;
                            leftover = r->Quota - diff;
                            left -= diff;
                        }
                    }
                }
            }
        }
        if (++i >= self->Count) return;
        ++r;
    }
}
GP4_IMPL(0x004ab790, SceneParams_DistributeBudget,
    "thiscall(ptr[0x46ac]:{0x08*8/0x1c:i32[0..24], 0x0c*8/0x1c:i32[0..3], 0x10*8/0x1c:f32{=0,0.25,1.0,8.0,64.0}, 0x14*8/0x1c:f32{=-64.0,-4.0,-0.5,0,0.5,2.0,64.0}, 0x20*8/0x1c:i32[-32..256], 0x3c30:i32[0..8], 0x3c3c:u32[0..64], 0x3c40:f32{=0.5,1.0,2.0,4.0}, 0x469c:ptr[0xec]:{0xe8:i32[0..256]}, 0x46a0:u8{=0,1}, 0x46a8:i32[0..256]}, ptr[0x68]:{0*25/4:ptr[0x4800]:{0x174*25/0x2a0:u8{=0,1}, 0x17c*25/0x2a0:u32{=0,0,1}, 0x194*0x400/4:u32[0..3], 0x1194*0x400/4:u32[0..3], 0x2194*0x400/4:u32[0..3], 0x3194*0x2d0/4:u32[0..3], 0x178:u32{=0x400000,0x500000,0x640000}, 0x418:u32{=0x400000,0x500000,0x640000}, 0x6b8:u32{=0x400000,0x500000,0x640000}, 0x958:u32{=0x400000,0x500000,0x640000}}}, i32{=0,1}) -> void; globals=fuzz:i32")
