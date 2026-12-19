#include <gp4/gp4.h>
#include <gp4/x87.h>

struct GroupObj_00467b50;

struct GroupObjVtbl_00467b50 {
    uint8_t Pad00[0x14];
    // thiscall slot: ecx = self, edx = leftover register, 3 stack args (ret 0xc)
    void (__fastcall* Slot14)(GroupObj_00467b50* self, void* /*edx*/,
                              const void* recs, int32_t count, uint32_t arg3);
};

#pragma pack(push, 1)
struct GroupObj_00467b50 {
    GroupObjVtbl_00467b50* vtbl;     // +0x00
    uint8_t Pad04[0x58];
    uint32_t Field5c;                // +0x5c: al compared, full dword returned
};

struct TabRow_00467b50 {             // stride 0x14
    uint32_t Flags00;                // +0x00, bit 5 compared
    uint8_t Pad04[0xc];
    float Value10;                   // +0x10
};

struct TabItem_00467b50 {            // stride 0x24
    GroupObj_00467b50* Obj00;        // +0x00
    uint8_t Pad04[0x20];
};

struct TabSub_00467b50 {
    TabRow_00467b50* Rows00;         // +0x00: array, stride 0x14
    uint8_t Pad04[0x10];
    TabItem_00467b50* Items14;       // +0x14: array, stride 0x24
};

struct TabRec_00467b50 {             // stride 0x34
    uint8_t Pad00[8];
    TabSub_00467b50* Sub08;          // +0x08
    uint32_t Index0c;                // +0x0c: index into Sub08 arrays
    uint8_t Pad10[0x24];
};

struct Table_00467b50 {
    uint8_t Pad00[0x1b0];
    uint32_t Count1b0;               // +0x1b0
    TabRec_00467b50* Recs1b4;        // +0x1b4: array, stride 0x34
};

struct Self_00467b50 {
    uint8_t Pad00[4];
    Table_00467b50* Table04;         // +0x04
    uint8_t Pad08[0xc];
    uint32_t CopyCount14;            // +0x14: dwords copied/compared per record
    uint8_t Pad18[0x150];
    GroupObj_00467b50* Fallback168;  // +0x168
};

struct Rec40_00467b50 {              // stride 0x40
    uint32_t w[16];                  // w[8] = group key, w[9] = index into Table04->Recs1b4
};
#pragma pack(pop)

#define DAT_0063f324 GP4_GLOBAL(uint8_t, 0x0063f324)
#define DAT_009fb34c GP4_GLOBAL(uint8_t, 0x009fb34c)

static TabRec_00467b50* TabLookup_00467b50(Table_00467b50* t, uint32_t index) {
    return (index < t->Count1b0) ? t->Recs1b4 + index : (TabRec_00467b50*)0;
}

// Groups the 0x40-byte records at `recs` (n of them) by the key dword at +0x20 and by the
// table-record attributes (item object, row float, flag bit 5, leading field dwords) of the
// table entry indexed by +0x24; calls vtable slot +0x14 once per group with (first record,
// group size, a byte-combined argument) and raises the byte global 0x63f324 to the object byte
// at +0x5c when larger. n == 1 takes a single-record fast path. Returns 0 in the loop path,
// the object's dword +0x5c in the n == 1 path.
// FUNCTION: GP4 0x00467b50
int32_t __fastcall FUN_00467b50(Self_00467b50* self, void* /*edx*/, Rec40_00467b50* recs, int32_t n) {
    Table_00467b50* table = self->Table04;
    if (n == 1) {
        TabRec_00467b50* r = TabLookup_00467b50(table, recs->w[9]);
        uint32_t ri = r->Index0c;
        GroupObj_00467b50* obj = r->Sub08->Items14[ri].Obj00;
        if (obj == 0)
            obj = self->Fallback168;
        obj->vtbl->Slot14(obj, recs, recs, 1,
                          ((ri * 9u) & 0xffffff00u) | DAT_009fb34c);
        uint32_t v = obj->Field5c;
        if (DAT_0063f324 <= (uint8_t)v)
            DAT_0063f324 = (uint8_t)v;
        return (int32_t)v;
    }
    while (n != 0) {
        uint32_t copyCount = self->CopyCount14;
        uint32_t key = recs->w[8];
        uint32_t saved[8];
        if (copyCount != 0)
            for (uint32_t k = 0; k < copyCount; k++)
                saved[k] = recs->w[k];
        TabRec_00467b50* r = TabLookup_00467b50(table, recs->w[9]);
        uint32_t ri = r->Index0c;
        uint8_t flag0 = (uint8_t)((r->Sub08->Rows00[ri].Flags00 >> 5) & 1);
        float value0 = r->Sub08->Rows00[ri].Value10;
        GroupObj_00467b50* grpObj = r->Sub08->Items14[ri].Obj00;
        const uint32_t* p = recs->w + 9;
        uint32_t dw = 0;
        int32_t j = 0;
        bool differ = false;
        while (true) {
            j++;
            dw += 0x10;
            p += 0x10;
            if (j >= n) break;
            if (p[-1] != key) break;
            uint32_t idx = p[0];
            TabRec_00467b50* rj = TabLookup_00467b50(table, idx);
            uint32_t rji = rj->Index0c;
            if (rj->Sub08->Items14[rji].Obj00 != grpObj) break;
            if (rj->Sub08->Rows00[rji].Value10 != value0) break;
            differ = false;
            for (uint32_t k = 0; k < copyCount; k++) {
                if (recs->w[dw + k] != saved[k]) {
                    differ = true;
                    break;
                }
            }
            uint8_t fj = (uint8_t)((rj->Sub08->Rows00[rji].Flags00 >> 5) & 1);
            if (fj != flag0 || differ) break;
        }
        if (grpObj == 0)
            grpObj = self->Fallback168;
        grpObj->vtbl->Slot14(grpObj, grpObj->vtbl, recs, j,
                             ((uint32_t)(uintptr_t)grpObj & 0xffffff00u) | DAT_009fb34c);
        uint32_t v = grpObj->Field5c;
        if (DAT_0063f324 <= (uint8_t)v)
            DAT_0063f324 = (uint8_t)v;
        recs += j;
        n -= j;
    }
    return 0;
}
GP4_IMPL(0x00467b50, FUN_00467b50, "thiscall(ptr[0x170]:{4:ptr[0x1b8]:{0x1b0:u32{=4},0x1b4:ptr[0xd0]:{0x08:ptr[0x18]:{0:ptr[0x50]:{0*4/0x14:u32{=0,32},0x10*4/0x14:f32{=1.0,2.0}},0x14:ptr[0x90]:{0x00:u32{=0},0x24:u32{=0},0x48:u32{=0},0x6c:u32{=0}}},0x0c:u32{=0,1,2,3},0x3c:ptr[0x18]:{0:ptr[0x50]:{0*4/0x14:u32{=0,32},0x10*4/0x14:f32{=1.0,2.0}},0x14:ptr[0x90]:{0x00:u32{=0},0x24:u32{=0},0x48:u32{=0},0x6c:u32{=0}}},0x40:u32{=0,1,2,3},0x70:ptr[0x18]:{0:ptr[0x50]:{0*4/0x14:u32{=0,32},0x10*4/0x14:f32{=1.0,2.0}},0x14:ptr[0x90]:{0x00:u32{=0},0x24:u32{=0},0x48:u32{=0},0x6c:u32{=0}}},0x74:u32{=0,1,2,3},0xa4:ptr[0x18]:{0:ptr[0x50]:{0*4/0x14:u32{=0,32},0x10*4/0x14:f32{=1.0,2.0}},0x14:ptr[0x90]:{0x00:u32{=0},0x24:u32{=0},0x48:u32{=0},0x6c:u32{=0}}},0xa8:u32{=0,1,2,3}}},0x14:u32{=0,1,4,8},0x168:ptr[0x60]:{0:ptr[0x18]:{0x14:u32{=0x005a8350}},0x5c:u32[0..255]}}, ptr[0x100]:{0x00:u32{0,7},0x20:u32{0x1111,0x2222},0x24:u32{=0,1,2,3},0x40:u32{0,7},0x60:u32{0x1111,0x2222},0x64:u32{=0,1,2,3},0x80:u32{0,7},0xa0:u32{0x1111,0x2222},0xa4:u32{=0,1,2,3},0xc0:u32{0,7},0xe0:u32{0x1111,0x2222},0xe4:u32{=0,1,2,3}}, i32{=0,1,2,3,4}) -> i32; gfields={0x0063f324:u32{=0,64,255},0x009fb34c:u32{=0,64,255}}")
