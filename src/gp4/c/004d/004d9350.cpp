#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Obj_004d9350 {           // object at this+0x04; field +0x23c selects the sign mode
    uint8_t Unknown00[0x23c];
    int32_t Flag23c;
};

struct Rec48_004d9350 {         // 0xa0-byte record of the array at this+0x48
    uint8_t Unknown00[8];
    uint32_t Mask08;            // +0x08 new slot mask
    uint32_t Mask0c;            // +0x0c previous slot mask
    uint8_t Unknown10[4];
    int32_t Kind14;             // +0x14 set when the mask changed
    int32_t Kind18;             // +0x18 set when the mask changed
    uint8_t Unknown1c[0x4c];
    float X68, Y6c, Z70;        // +0x68 current position
    float OldX74, OldY78, OldZ7c;
    float F80;                  // +0x80 scaled fourth channel
    uint8_t Flag84, Flag85, Gate86;
    uint8_t Unknown87;
    float F88, F8c;             // +0x88 reference position
    uint8_t Gate90, Flag91;
    uint8_t Unknown92[2];
    uint32_t Timer94;           // +0x94 accumulated while inside radius
    float F98, F9c;             // +0x98 anchor position
};

struct Rec44_004d9350 {         // 0x88-byte record of the array at this+0x44
    uint8_t Unknown00[0x28];
    int32_t Index28;            // +0x28 record index into the this+0x48 array
    uint8_t Unknown2c[0x22];
    uint8_t Gate4e, Done4f;
    uint8_t Unknown50[0x10];
    float V60, V64, V68;        // +0x60 copied position
    float V6c;
    uint8_t Unknown70[0x18];
};

struct Unknown_004d9350 {
    uint8_t Unknown00[4];
    Obj_004d9350* Object04;
    uint8_t Unknown08[4];
    int32_t Count0c;            // +0x0c records in Arr48
    uint8_t Unknown10[0x24];
    int32_t Count34;            // +0x34 records in Arr44
    uint8_t Unknown38[0xc];
    Rec44_004d9350* Arr44;      // +0x44
    Rec48_004d9350* Arr48;      // +0x48
};
#pragma pack(pop)

#define DAT_00a955bc GP4_ARRAY(int32_t, 0x00a955bc)
#define arrCars GP4_ARRAY(Rec48_004d9350*, 0x00a51fd8)
#define g_dwBridgeVar_878 GP4_GLOBAL(int32_t, 0x00a69878)
#define g_dwBridgeVar_87C GP4_GLOBAL(int32_t, 0x00a6987c)
#define g_dwBridgeVar_880 GP4_GLOBAL(int32_t, 0x00a69880)
#define g_dwBridgeVar_884 GP4_GLOBAL(int32_t, 0x00a69884)
#define g_dwBridgeVar_888 GP4_GLOBAL(int32_t, 0x00a69888)
#define g_nCrewSys_FrameDeltaMs GP4_GLOBAL(uint32_t, 0x00a96a88)
#define g_bCrewSys_TimeWentBackwards GP4_GLOBAL(uint8_t, 0x00a96a8c)
#define g_bCrewSys_TeamPitCrewMode GP4_GLOBAL(uint8_t, 0x00aa1b54)
#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)
#define DAT_005f04bc GP4_GLOBAL(float, 0x005f04bc)
#define DAT_005f0828 GP4_GLOBAL(float, 0x005f0828)
#define DAT_005f082c GP4_GLOBAL(float, 0x005f082c)
#define DAT_005f0a98 GP4_GLOBAL(float, 0x005f0a98)
#define DAT_005f0b64 GP4_GLOBAL(float, 0x005f0b64)
#define DAT_005f0f74 GP4_GLOBAL(float, 0x005f0f74)

// Per-car update: refreshes each 0xa0 record's position from the channels CarAnimBridge_GetCarPosAndValue_878 leaves in
// 0x00a6987c..0x00a69888 (enabled by the 0x00a955bc table), rebuilds the 25-bit slot mask through
// FUN_0048e020 over arrCars[i], derives kind fields on a mask change and raises flags/timers from
// squared-distance thresholds. Then copies positions into the 0x88-byte listener array.
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_bCrewSys_TeamPitCrewMode, g_bCrewSys_TimeWentBackwards, g_dwBridgeVar_878, g_dwBridgeVar_87C, g_dwBridgeVar_880, g_dwBridgeVar_884, g_dwBridgeVar_888, g_nCrewSys_FrameDeltaMs.
// FUNCTION: GP4 0x004d9350
int32_t __fastcall FUN_004d9350(Unknown_004d9350* self, void* /*edx*/) {
    using namespace gp4::x87;
    const Ext scaleC = ext_f32(DAT_005f082c);
    const Ext scale8 = ext_f32(DAT_005f0828);
    for (int32_t i = 0; i < self->Count0c; i++) {
        Rec48_004d9350* rec = self->Arr48 + i;
        rec->OldX74 = rec->X68;
        rec->OldY78 = rec->Y6c;
        rec->OldZ7c = rec->Z70;
        g_dwBridgeVar_878 = DAT_00a955bc[i];
        if (g_dwBridgeVar_878 == 0) {
            continue;
        }
        {
            gp4::Regs r = {};
            gp4::call_regs(0x0051f924, r);
        }
        // fild 0xa6987c/80/84; fstp f32 for C; fild 0xa69888; fstp f32 for D; fxch; A,B used at
        // full precision, C and D reloaded as f32.
        const float chC = narrow_f32(ext_i32(g_dwBridgeVar_884));
        const float chD = narrow_f32(ext_i32(g_dwBridgeVar_888));
        const Ext chA = ext_i32(g_dwBridgeVar_87C);
        const Ext chB = ext_i32(g_dwBridgeVar_880);
        rec->X68 = narrow_f32(chA * scaleC * scale8);
        rec->Y6c = narrow_f32(chB * scaleC * scale8);
        rec->Z70 = narrow_f32(ext_f32(chC) * scaleC * scale8);
        gp4::Regs f = {};
        f.st_in = 1;
        set_in_st(f, 0, ext_f32(chD));
        gp4::call_regs(0x005daabc, f);          // __ftol
        rec->F80 = narrow_f32(ext_i32((int32_t)f.eax) * ext_f32(DAT_005f0a98));
        rec->Mask0c = rec->Mask08;
        uint32_t mask = 0;
        uint32_t bit = 1;
        for (int32_t slot = 0; slot < 0x19; slot++) {
            Rec48_004d9350* car = arrCars[i];
            if (car == 0 || gp4::thiscall_<0x0048e020, uint8_t>(car, (uint32_t)slot) != 0) {
                mask |= bit;
            }
            bit += bit;
        }
        rec->Mask08 = mask;
        if (g_bCrewSys_TimeWentBackwards == 0) {
            if (rec->Mask08 != rec->Mask0c) {
                rec->Kind14 = (rec->Mask08 & 0x1000) ? 0 : 1;
                const uint32_t m = rec->Mask08;
                if (m & 0x400) {
                    rec->Kind18 = 2;
                } else if (m & 0x100) {
                    rec->Kind18 = 3;
                } else if ((int8_t)m < 0) {
                    rec->Kind18 = 4;
                } else {
                    rec->Kind18 = 5;
                }
            }
            if (rec->Gate86 != 0) {
                // sum = f32(d1*d1) + Ext(d2*d2); flag when strictly greater than the threshold
                Ext d1 = ext_f32(rec->X68) - ext_f32(rec->OldX74);
                Ext d2 = ext_f32(rec->Z70) - ext_f32(rec->OldZ7c);
                Ext sum = ext_f32(narrow_f32(d1 * d1)) + d2 * d2;
                if ((fcom(sum, ext_f32(DAT_005f0f74)) & 0x4100) == 0) {
                    rec->Flag84 = 1;
                }
                d1 = ext_f32(rec->F88) - ext_f32(rec->X68);
                d2 = ext_f32(rec->F8c) - ext_f32(rec->Z70);
                sum = ext_f32(narrow_f32(d1 * d1)) + d2 * d2;
                if ((fcom(sum, ext_f32(DAT_005f0b64)) & 0x4100) == 0) {
                    rec->Flag85 = 1;
                }
            }
            if (rec->Gate90 != 0) {
                const Ext d1 = ext_f32(rec->F98) - ext_f32(rec->X68);
                const Ext d2 = ext_f32(rec->F9c) - ext_f32(rec->Z70);
                const Ext sum = ext_f32(narrow_f32(d1 * d1)) + d2 * d2;
                if ((fcom(sum, ext_f32(DAT_005f0428)) & 0x4100) != 0) {
                    rec->Timer94 += g_nCrewSys_FrameDeltaMs;
                    if (rec->Timer94 > 10000) {
                        rec->Flag91 = 1;
                    }
                } else {
                    rec->Timer94 = 0;
                    rec->F98 = rec->X68;
                    rec->F9c = rec->Z70;
                }
            }
        }
    }
    for (int32_t j = 0; j < self->Count34; j++) {
        Rec44_004d9350* out = self->Arr44 + j;
        if (out->Gate4e == 0 || out->Done4f != 0 || g_bCrewSys_TimeWentBackwards != 0) {
            continue;
        }
        const Rec48_004d9350* src = (const Rec48_004d9350*)((const uint8_t*)self->Arr48 + out->Index28 * 0xa0);
        out->V60 = src->X68;
        out->V64 = src->Y6c;
        out->V68 = src->Z70;
        out->V6c = src->F80;
        if (g_bCrewSys_TeamPitCrewMode != 0) {
            Ext v = ext_f32(out->V6c);
            if (self->Object04->Flag23c == 0) {
                v = fchs(v);
            }
            out->V6c = narrow_f32(v - ext_f32(DAT_005f04bc));
        }
        out->Done4f = 1;
    }
    return self->Count34;
}
GP4_IMPL(0x004d9350, FUN_004d9350, "thiscall(ptr[0x50]:{4:ptr[0x240]:{0x23c:u32{=0,1}}, 0xc:i32[0..3], 0x34:i32[0..3], 0x44:ptr[0x1a0]:{0x28*3/0x88:i32[0..2], 0x4e*3/0x88:u8{=0,1}, 0x4f*3/0x88:u8{=0,1}}, 0x48:ptr[0x1e0]:{0x8*3/0xa0:u32{0,0x1ffffff}, 0x68*3/0xa0:f32, 0x6c*3/0xa0:f32, 0x70*3/0xa0:f32, 0x86*3/0xa0:u8{=0,1}, 0x88*3/0xa0:f32, 0x8c*3/0xa0:f32, 0x90*3/0xa0:u8{=0,1}, 0x94*3/0xa0:u32[0..20000], 0x98*3/0xa0:f32, 0x9c*3/0xa0:f32}}) -> i32; globals=layout=carptrs_00a955bc; gfields={0x00a51fd8*3/4:nptr[0x41a0]:layout=chain_0048e020, 0x00a96a8c:u8{=0,1}, 0x00a96a88:u32[0..20000], 0x00aa1b54:u8{=0,1}, 0x00679be4:u32{=0,0x66fef0,0x67030c,0x67553c}}; corr={0x00679be4:copy[0x00a955bc],arg0+0x48*+0x68#3/0xa0:near_fixed[0x00a955bc#3/4*+0,1.8603516e-5,2.0],arg0+0x48*+0x6c#3/0xa0:near_fixed[0x00a955bc#3/4*+8,1.8603516e-5,2.0],arg0+0x48*+0x70#3/0xa0:near_fixed[0x00a955bc#3/4*+4,1.8603516e-5,2.0],arg0+0x48*+0x88#3/0xa0:near_fixed[0x00a955bc#3/4*+0,1.8603516e-5,2.0],arg0+0x48*+0x8c#3/0xa0:near_fixed[0x00a955bc#3/4*+4,1.8603516e-5,2.0],arg0+0x48*+0x98#3/0xa0:near_fixed[0x00a955bc#3/4*+0,1.8603516e-5,2.0],arg0+0x48*+0x9c#3/0xa0:near_fixed[0x00a955bc#3/4*+4,1.8603516e-5,2.0]}")
