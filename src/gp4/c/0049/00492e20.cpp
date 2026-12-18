#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
// Block reached through self->Blk14 + arg0*0x78 (records of stride 0x78; fields
// live at large positive offsets past the array base).
struct Blk_00492e20 {
    uint8_t Unknown00[0x3c4c];
    int32_t Link3c4c;              // index into self->Ptrs15f8
    uint8_t Unknown3c50[4];
    float F3c54;                   // third comparison value
    uint8_t Unknown3c58[0xc];
    uint32_t Args3c64[16];         // 16 dwords rep-movsd'd to FUN_00492dc0's args
    int32_t Out3ca4;               // result slot index, -1 on failure
    uint8_t Unknown3ca8[0xc];
    float F3cb4;                   // fVar2: gate/threshold value
};
// 0xa8-byte records at self + 0x70c + i*0xa8.
struct Slot_00492e20 {
    uint8_t Flag;                  // +0x00 (self+0x70c): 1 = occupied for loop 1, 0 = free
    uint8_t Pad01[3];
    float V1[3];                   // +0x04 (self+0x710..0x718)
    float V2[3];                   // +0x10 (self+0x71c..0x724)
    float F1c;                     // +0x1c (self+0x728)
    float F20;                     // +0x20 (self+0x72c)
    uint32_t F24;                  // +0x24 (self+0x730): compared to FUN_0048de30's mask
    int32_t Cnt28;                 // +0x28 (self+0x734)
    uint8_t Pad2c[0x30 - 0x2c];
    uint8_t Flag30;                // +0x30 (self+0x73c)
    uint8_t Pad31[0xa8 - 0x31];
};
struct Elem_00492e20 {
    uint8_t Unknown00[0x30b4];
    uint8_t Sel30b4;               // selects which of the two floats is "range"
    uint8_t Unknown30b5[0x3338 - 0x30b5];
    float F3338;
    uint8_t Unknown333c[0x3878 - 0x333c];
    float F3878;
};
struct Unknown_00492e20 {
    uint8_t Unknown00[0x14];
    uint8_t* Blk14;
    uint8_t Unknown18[0x498 - 0x18];
    int32_t Count498;              // number of Slot records
    uint8_t Unknown49c[0x4ac - 0x49c];
    int32_t Mode4ac;               // 1: fail, 2: no dot tests, 3: all tests
    uint8_t Unknown4b0[0x15f8 - 0x4b0];
    Elem_00492e20** Ptrs15f8;
};
#pragma pack(pop)

#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)
#define DAT_005f04dc GP4_GLOBAL(float, 0x005f04dc)
#define DAT_005f08fc GP4_GLOBAL(float, 0x005f08fc)
#define DAT_005f09f8 GP4_GLOBAL(float, 0x005f09f8)
#define DAT_00645354 GP4_GLOBAL(float, 0x00645354)
#define DAT_00645358 GP4_GLOBAL(float, 0x00645358)
#define DAT_0064535c GP4_GLOBAL(float, 0x0064535c)
#define DAT_00a4d6b0 GP4_GLOBAL(uint32_t, 0x00a4d6b0)
#define DAT_00a4db80 GP4_GLOBAL(uint32_t, 0x00a4db80)

// fnstsw ax; test ah,5; jnp  ==  "st0 < st1" (ordered); the jp paths are its negation.
static bool x87_lt(const gp4::x87::Ext& a, const gp4::x87::Ext& b) {
    return (gp4::x87::fcom(a, b) & 0x500) == 0x100;
}

// FUNCTION: GP4 0x00492e20
void __fastcall FUN_00492e20(Unknown_00492e20* self, void* /*edx*/, int32_t arg0, int32_t /*arg1*/) {
    using gp4::x87::Ext;
    using gp4::x87::ext_f32;
    Blk_00492e20* blk = reinterpret_cast<Blk_00492e20*>(self->Blk14 + arg0 * 0x78);
    float fVar2 = blk->F3cb4;
    // The original reuses arg0's caller stack slot as its fVar2 local ([esp+0x5c] = entry esp+4).
    *reinterpret_cast<float*>(&arg0) = fVar2;
    if (self->Mode4ac == 1 || fVar2 < DAT_0064535c) {
        blk->Out3ca4 = -1;
        return;
    }
    int32_t link = blk->Link3c4c;
    Elem_00492e20* elem = self->Ptrs15f8[link];
    uint32_t mask = gp4::thiscall_<0x0048de30, uint32_t>(elem);
    union { uint32_t u[3]; float f[3]; } vec1, vec2;
    gp4::thiscall_<0x00492dc0, void>(self,
        blk->Args3c64[0], blk->Args3c64[1], blk->Args3c64[2], blk->Args3c64[3],
        blk->Args3c64[4], blk->Args3c64[5], blk->Args3c64[6], blk->Args3c64[7],
        blk->Args3c64[8], blk->Args3c64[9], blk->Args3c64[10], blk->Args3c64[11],
        blk->Args3c64[12], blk->Args3c64[13], blk->Args3c64[14], blk->Args3c64[15],
        vec1.u, vec2.u);
    float range = elem->Sel30b4 ? elem->F3338 : elem->F3878;
    float fVar3 = blk->F3c54;
    Slot_00492e20* slots = reinterpret_cast<Slot_00492e20*>(
        reinterpret_cast<uint8_t*>(self) + 0x70c);
    Ext fVar2e = ext_f32(fVar2);
    bool matched = false;
    for (int32_t i = 0; i < self->Count498; i++) {
        Slot_00492e20* rec = slots + i;
        if (matched || rec->Flag != 1) continue;
        if (!(fVar2 < DAT_005f04dc)) {
            Ext d = ext_f32(range) - ext_f32(rec->F20);
            if (!x87_lt(d * d, ext_f32(DAT_005f08fc))) continue;
        }
        int32_t mode = self->Mode4ac;
        if (mode == 3) {
            Ext thr = (ext_f32(DAT_005f0428) - fVar2e) * ext_f32(DAT_00645354)
                    + ext_f32(DAT_00645358) * fVar2e;
            Ext dot1 = ext_f32(vec1.f[2]) * ext_f32(rec->V1[2])
                     + ext_f32(vec1.f[1]) * ext_f32(rec->V1[1])
                     + ext_f32(vec1.f[0]) * ext_f32(rec->V1[0]);
            if (!x87_lt(thr, dot1)) continue;
            Ext dot2 = ext_f32(vec2.f[2]) * ext_f32(rec->V2[2])
                     + ext_f32(vec2.f[1]) * ext_f32(rec->V2[1])
                     + ext_f32(vec2.f[0]) * ext_f32(rec->V2[0]);
            if (!x87_lt(thr, dot2)) continue;
        } else if (mode != 2) {
            continue;
        }
        if (mask != rec->F24) continue;
        if (mode == 3 && !(fVar2 < DAT_005f04dc)) {
            Ext d = ext_f32(fVar3) - ext_f32(rec->F1c);
            if (!x87_lt(d * d, ext_f32(DAT_005f09f8))) continue;
        }
        matched = true;
        rec->Cnt28 = rec->Cnt28 + 1;
        blk->Out3ca4 = i;
    }
    if (matched) return;
    if (DAT_00a4db80 < DAT_00a4d6b0) {
        DAT_00a4db80 = DAT_00a4db80 + 1;
        for (int32_t i = 0; i < self->Count498; i++) {
            Slot_00492e20* rec = slots + i;
            if (rec->Flag != 0 && rec->Cnt28 != 0) continue;
            rec->F24 = mask;
            rec->Flag30 = 1;
            rec->Flag = 1;
            rec->V1[0] = vec1.f[0]; rec->V1[1] = vec1.f[1]; rec->V1[2] = vec1.f[2];
            rec->V2[0] = vec2.f[0]; rec->V2[1] = vec2.f[1]; rec->V2[2] = vec2.f[2];
            rec->F20 = range;
            GP4_FIELD(int32_t, self, (i + 0xb) * 0xa8) = link;
            rec->F1c = fVar3;
            blk->Out3ca4 = i;
            rec->Cnt28 = 1;
            return;
        }
    }
    blk->Out3ca4 = -1;
}
GP4_IMPL(0x00492e20, FUN_00492e20, "thiscall(ptr[0x1610]:{0x14:ptr[0x3cc0]:{0x3c4c:u32{=0,1,2},0x3c54:f32{=0.0,1.0,-1.0,2.0},0x3c64*16/4:f32{=1e20,-1e20,1e10,0.0,1.0,-1.0},0x3cb4:f32{=-1e30,-1000.0,-1.0,0.0,1.0,2.0,1000.0,1e30}},0x498:i32[0..6],0x4ac:u32{=3,3,2,1,0},0x70c*20/0xa8:u8{=0,1,1},0x710*20/0xa8:f32{=1e20,-1e20,1e10,0.0,1.0,-1.0},0x714*20/0xa8:f32{=1e20,-1e20,1e10,0.0,1.0,-1.0},0x718*20/0xa8:f32{=1e20,-1e20,1e10,0.0,1.0,-1.0},0x71c*20/0xa8:f32{=1e20,-1e20,1e10,0.0,1.0,-1.0},0x720*20/0xa8:f32{=1e20,-1e20,1e10,0.0,1.0,-1.0},0x724*20/0xa8:f32{=1e20,-1e20,1e10,0.0,1.0,-1.0},0x728*20/0xa8:f32{=0.0,1.0,-1.0,2.0,0.5},0x72c*20/0xa8:f32{=0.0,1.0,-1.0,2.0,0.5},0x730*20/0xa8:u32{=0x1ffffff,0x1ffffff,0x1ffffff,0},0x734*20/0xa8:u32{=0,1,2},0x15f8:ptr[0xc]:{0*3/4:ptr[0x4200]:{0x174*25/0x2a0:u8{=1},0x168*25/0x2a0:u32{=0,25},0x30b4:u8{=0,1},0x3338:f32{=0.5,2.0,-1.0,100.0},0x3878:f32{=0.5,2.0,-1.0,100.0}}}}, i32{=0}, i32) -> void; gfields={0x00a4d6b0:u32[0..3],0x00a4db80:u32[0..3]}")
