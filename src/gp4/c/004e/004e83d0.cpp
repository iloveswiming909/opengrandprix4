#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct MarshalCrewRecord {
    uint8_t Active00;
    uint8_t Unknown01;
    uint8_t Field02;
    uint8_t Field03;
    int32_t Field04;
    uint8_t Field08;
    uint8_t Field09;
    uint8_t Field0a;
    uint8_t Field0b;
    int32_t Field0c;
    uint32_t Field10;
    uint32_t Field14;
    uint32_t Field18;
    uint32_t Field1c;
    float Field20[2];
    uint32_t Field28;
    uint32_t Field2c;
    float Field30[2];
    uint32_t Field38;
};

struct FinishFlagMan_00a95430 {
    uint32_t Field00;
    uint32_t Field04;
    uint32_t Field08;
    uint32_t Field0c;
    float Field10[2];
    uint32_t Field18;
    uint32_t Field1c;
    float Field20[2];
};

struct StageCommandData {
    uint32_t Header[3];
    uint32_t Values[8];
};
#pragma pack(pop)

typedef void(__stdcall* OutputDebugStringA_t)(const char*);

#define g_aMarshalCrews GP4_ARRAY(MarshalCrewRecord, 0x00a94f70)
#define g_pMarshalFlagMasks GP4_GLOBAL(uint32_t*, 0x00a95a04)
#define g_pFlagPostRecords GP4_GLOBAL(uint32_t, 0x00a96ad8)
#define g_dwBridgeVar_87C GP4_GLOBAL(uint32_t, 0x00a6987c)
#define g_anCrewSys_StateByCrew GP4_ARRAY(int32_t, 0x00a95614)
#define g_bMarshalCrew_FinishFlagManActive GP4_GLOBAL(uint8_t, 0x00a96b1c)
#define g_bCrewSys_TeamPitCrewMode GP4_GLOBAL(uint8_t, 0x00aa1b54)
#define g_bCrewSys_TimeWentBackwards GP4_GLOBAL(uint8_t, 0x00a96a8c)
#define g_nCrewSys_FrameDeltaMs GP4_GLOBAL(uint32_t, 0x00a96a88)
#define g_nCrewSys_NumPitCrews GP4_GLOBAL(int32_t, 0x00aa1b20)
#define g_nCrewSys_NumRecoveryCrews GP4_GLOBAL(int32_t, 0x00aa1b24)
#define g_nCrewSys_NumMarshalCrews GP4_GLOBAL(int32_t, 0x00aa1b28)
#define DAT_00a539bc GP4_GLOBAL(void*, 0x00a539bc)
#define DAT_00a539c0 GP4_GLOBAL(void*, 0x00a539c0)

static __forceinline void SendCommand(int command, int crew, StageCommandData& data) {
    gp4::thiscall_<0x004da6b0, int>(DAT_00a539c0, command, crew, 0, &data.Header[0], &data.Values[0]);
}

static __forceinline void BuildSetup(StageCommandData& data, uint8_t farApart, const uint32_t& fromX,
                                     const uint32_t& fromY, const uint32_t& toX, const uint32_t& toY,
                                     const float* dirA, const float* dirB, const uint8_t& variant) {
    if (farApart) {
        data.Header[0] = (g_bCrewSys_TeamPitCrewMode != 0) * 8 + 3;
        data.Values[0] = toX;
        data.Values[1] = toY;
        data.Values[2] = *reinterpret_cast<const uint32_t*>(&dirB[0]);
        data.Values[3] = *reinterpret_cast<const uint32_t*>(&dirB[1]);
        data.Values[4] = fromX;
        data.Values[5] = fromY;
        data.Values[6] = *reinterpret_cast<const uint32_t*>(&dirA[0]);
        data.Values[7] = *reinterpret_cast<const uint32_t*>(&dirA[1]);
    } else {
        data.Header[0] = (g_bCrewSys_TeamPitCrewMode != 0) * 8 + 5;
        data.Values[0] = fromX;
        data.Values[1] = fromY;
        data.Values[2] = *reinterpret_cast<const uint32_t*>(&dirA[0]);
        data.Values[3] = *reinterpret_cast<const uint32_t*>(&dirA[1]);
        data.Values[4] = 0;
        data.Values[5] = 0;
        data.Values[6] = 0;
        data.Values[7] = 0;
    }
    if (variant != 0) {
        data.Header[0]++;
    }
}

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31: g_nCrewSys_NumPitCrews, g_nCrewSys_NumRecoveryCrews,
// g_nCrewSys_NumMarshalCrews, g_anCrewSys_StateByCrew, g_bMarshalCrew_FinishFlagManActive.
// FUNCTION: GP4 0x004e83d0
void __cdecl MarshalCrew_UpdateStateMachine() {
    StageCommandData data;

    gp4::cdecl_<0x0051f9e1, void>();
    g_pMarshalFlagMasks = reinterpret_cast<uint32_t*>(g_dwBridgeVar_87C);
    gp4::cdecl_<0x0051f9ee, void>();
    g_pFlagPostRecords = g_dwBridgeVar_87C;

    uint32_t* bits = g_pMarshalFlagMasks;
    uint32_t* last = GP4_ARRAY(uint32_t, 0x00a95984);
    if (bits[0] != last[0] || bits[1] != last[1]) {
        last[0] = bits[0];
        last[1] = bits[1];
    }
    uint32_t* lastWaved = GP4_ARRAY(uint32_t, 0x00a9598c);
    if (bits[2] != lastWaved[0] || bits[3] != lastWaved[1]) {
        lastWaved[0] = bits[2];
        lastWaved[1] = bits[3];
    }

    gp4::cdecl_<0x004e7d20, void>();
    gp4::cdecl_<0x004e81a0, int>();

    int crew = g_nCrewSys_NumPitCrews + g_nCrewSys_NumRecoveryCrews;
    if (crew >= g_nCrewSys_NumMarshalCrews + g_nCrewSys_NumRecoveryCrews + g_nCrewSys_NumPitCrews + 1) {
        return;
    }
    do {
        const int index = crew - g_nCrewSys_NumRecoveryCrews - g_nCrewSys_NumPitCrews;
        switch (g_anCrewSys_StateByCrew[crew]) {
        case 0:
            if (g_bMarshalCrew_FinishFlagManActive != 0 && index == 20) {
                FinishFlagMan_00a95430& man = GP4_GLOBAL(FinishFlagMan_00a95430, 0x00a95430);
                const uint8_t variant = GP4_GLOBAL(uint8_t, 0x00a9542a);
                const uint8_t farApart = gp4::cdecl_<0x004e82f0, uint8_t>(
                    man.Field08, man.Field0c, man.Field18, man.Field1c, man.Field00, man.Field04,
                    &man.Field10[0], &man.Field20[0], static_cast<uint32_t>(variant));
                BuildSetup(data, farApart, man.Field08, man.Field0c, man.Field18, man.Field1c, man.Field10,
                           man.Field20, GP4_GLOBAL(uint8_t, 0x00a9542a));
            } else {
                MarshalCrewRecord& rec = g_aMarshalCrews[index];
                if (rec.Active00 == 0) {
                    break;
                }
                const uint8_t farApart = gp4::cdecl_<0x004e82f0, uint8_t>(
                    rec.Field18, rec.Field1c, rec.Field28, rec.Field2c, rec.Field10, rec.Field14,
                    &rec.Field20[0], &rec.Field30[0], static_cast<uint32_t>(rec.Field0a));
                BuildSetup(data, farApart, rec.Field18, rec.Field1c, rec.Field28, rec.Field2c, rec.Field20,
                           rec.Field30, rec.Field0a);
            }
            SendCommand(0x2f, crew, data);
            g_anCrewSys_StateByCrew[crew] = 0x2a;
            break;

        case 0x2a:
        case 0x2e:
            if (gp4::thiscall_<0x004f4120, uint8_t>(DAT_00a539bc, crew) != 0) {
                SendCommand(0x30, crew, data);
                g_anCrewSys_StateByCrew[crew] = 0x2b;
                g_aMarshalCrews[index].Field38 = 0;
            }
            break;

        case 0x2b: {
            MarshalCrewRecord& rec = g_aMarshalCrews[index];
            if (rec.Unknown01 != 0) {
                if (rec.Field03 != 0) {
                    *reinterpret_cast<float*>(&data.Values[6]) =
                        -rec.Field30[0];
                    data.Values[4] = rec.Field28;
                    data.Values[5] = rec.Field2c;
                    *reinterpret_cast<float*>(&data.Values[7]) =
                        -rec.Field30[1];
                    rec.Unknown01 = 0;
                    rec.Field03 = 0;
                    SendCommand(0x31, crew, data);
                    g_anCrewSys_StateByCrew[crew] = 0x2c;
                    break;
                }
                if (rec.Field02 != 0) {
                    rec.Unknown01 = 0;
                    rec.Field02 = 0;
                    SendCommand(0x32, crew, data);
                    g_anCrewSys_StateByCrew[crew] = 0x2d;
                    break;
                }
            }
            if (g_bCrewSys_TimeWentBackwards == 0) {
                rec.Field38 += g_nCrewSys_FrameDeltaMs;
                if (rec.Field38 > 120000) {
                    *reinterpret_cast<float*>(&data.Values[6]) =
                        -rec.Field30[0];
                    data.Values[4] = rec.Field28;
                    data.Values[5] = rec.Field2c;
                    *reinterpret_cast<float*>(&data.Values[7]) =
                        -rec.Field30[1];
                    rec.Unknown01 = 0;
                    rec.Field03 = 0;
                    rec.Field38 = 0;
                    SendCommand(0x31, crew, data);
                    g_anCrewSys_StateByCrew[crew] = 0x2c;
                }
            }
            break;
        }

        case 0x2c:
            if (gp4::thiscall_<0x004f4120, uint8_t>(DAT_00a539bc, crew) != 0) {
                g_anCrewSys_StateByCrew[crew] = 0;
                g_aMarshalCrews[index].Active00 = 0;
            }
            break;

        case 0x2d:
            if (gp4::thiscall_<0x004f4120, uint8_t>(DAT_00a539bc, crew) != 0) {
                MarshalCrewRecord& rec = g_aMarshalCrews[index];
                rec.Field09 = GP4_ARRAY(uint8_t, 0x00a9628b)[rec.Field04 * 40];
                SendCommand(0x33, crew, data);
                g_anCrewSys_StateByCrew[crew] = 0x2e;
                rec.Field38 = 0;
            }
            break;

        default:
            GP4_IAT(OutputDebugStringA_t, 0x005f0290)(
                GP4_ARRAY(const char, 0x00664120));
            break;
        }
    } while (++crew < g_nCrewSys_NumMarshalCrews + g_nCrewSys_NumRecoveryCrews + g_nCrewSys_NumPitCrews + 1);
}
GP4_IMPL(0x004e83d0, MarshalCrew_UpdateStateMachine, "cdecl() -> void; globals=fuzz:i32; gfields={0x00aa1b20:u32{=0,1,2}, 0x00aa1b24:u32{=0,1}, 0x00aa1b28:u32{=1,2,5,20,20,0xffffffff}, 0x00a96b20:u32{=0}, 0x00a96b24:u32{=0}, 0x00a95614*24/4:u32{=0,0,0x2a,0x2b,0x2b,0x2c,0x2d,0x2e,1,0x2f}, 0x00a96b1c:u8{=0,1}, 0x00aa1b54:u8{=0,1}, 0x00a96a8c:u8{=0,0,0,1}, 0x00a96a88:u32{=0,1,16,0x20000}, 0x00a94f70*21/60:u8{=0,1,1}, 0x00a94f71*21/60:u8{=0,1}, 0x00a94f72*21/60:u8{=0,1}, 0x00a94f73*21/60:u8{=0,1}, 0x00a94f74*21/60:i32[0..50], 0x00a94f7a*21/60:u8{=0,1}, 0x00a94f80*21/60:f32{=0.0,1.0,-1.0,2.5,10.0}, 0x00a94f84*21/60:f32{=0.0,1.0,-1.0,2.5,10.0}, 0x00a94f88*21/60:f32{=0.0,1.0,-1.0,2.5,10.0}, 0x00a94f8c*21/60:f32{=0.0,1.0,-1.0,2.5,10.0}, 0x00a94f98*21/60:f32{=0.0,1.0,-1.0,2.5,10.0}, 0x00a94f9c*21/60:f32{=0.0,1.0,-1.0,2.5,10.0}, 0x00a94fa0*21/60:f32{=0.0,1.0,-1.0,2.5,10.0}, 0x00a94fa4*21/60:f32{=0.0,1.0,-1.0,2.5,10.0}, 0x00a94fa8*21/60:u32{=0,100,0x1d4c0,0x1d4bf,0x30000,0xfffffff0}, 0x00a9542a:u8{=0,1}, 0x00a95430*10/4:f32{=0.0,1.0,-1.0,2.5,10.0}, 0x00a9628b*51/40:u8[0..255], 0x00a539bc:ptr[0x658]:{0x18:ptr[0x60]:i32[0..15], 0x650:ptr[0x200]:u8{0,1,0xff}, 0x654:ptr[0x180]:u8{0,1,0xff}}, 0x00a539c0:ptr[0x70]:{4:ptr[0x20]:{0x10:ptr[0x20]:bytes}, 0x30:ptr[0x2c0]:{0x20*16/44:i32{=0}}, 0x44:ptr[0xcc0]:{0*24/136:u8{=0,1}, 0x24*24/136:i32[0..15], 0x28*24/136:i32[0..15]}, 0x5c:u8{=1}}}")
