#include <gp4/gp4.h>

extern "C" void* __cdecl memcpy(void*, const void*, unsigned int);

#pragma pack(push, 1)
struct Unknown_004da6b0_Stage {
    int32_t Unknown00[8];
    int32_t IdCount20;
    int32_t Unknown24;
    int32_t* Ids28;
};
struct Unknown_004da6b0_Event {
    int32_t Unknown00[8];
};
struct Unknown_004da6b0_Crew {
    uint8_t Active00;
    uint8_t Unknown01;
    uint8_t Unknown02;
    uint8_t Unknown03;
    int32_t Unknown04;
    int32_t Unknown08;
    int32_t Unknown0C;
    int32_t StageIndex10;
    int32_t Unknown14;
    int32_t Unknown18;
    int32_t Unknown1C;
    int32_t Unknown20;
    int32_t Stage24;
    int32_t Target28;
    Unknown_004da6b0_Event Event2C;
    uint8_t Unknown4C;
    uint8_t Unknown4D;
    uint8_t Unknown4E;
    uint8_t Unknown4F;
    uint8_t Unknown50[0x20];
    int32_t Time70;
    uint8_t Unknown74[0x14];
};
struct Unknown_004da6b0_Triple {
    uint32_t Unknown00;
    uint32_t Unknown04;
    uint32_t Unknown08;
};
struct Unknown_004da6b0_Car {
    uint8_t Unknown00;
    uint8_t Unknown01;
    uint8_t Flags02;
    uint8_t Unknown03;
    uint8_t Unknown04[0x18];
    uint8_t Unknown1C;
    uint8_t Unknown1D[0x4b];
    uint16_t Unknown68;
    uint8_t Unknown6A;
    uint8_t Unknown6B[9];
    Unknown_004da6b0_Triple Unknown74;
    uint8_t Unknown80[0x20];
};
struct Unknown_004da6b0_Out {
    uint8_t Unknown00[0x9c];
    int32_t Unknown9C;
    };
struct Unknown_004da6b0_Owner {
    uint8_t Unknown00[0x10];
    uint8_t* Flags10;
    uint8_t Unknown14[0x204];
    uint8_t* Records218;
};
struct Unknown_004da6b0 {
    uint8_t Unknown00[4];
    Unknown_004da6b0_Owner* Owner04;
    uint8_t Unknown08[4];
    int32_t CarCount0C;
    uint8_t Unknown10[0x20];
    Unknown_004da6b0_Stage* Stages30;
    uint8_t Unknown34[0x10];
    Unknown_004da6b0_Crew* Crews44;
    Unknown_004da6b0_Car* Cars48;
};
#pragma pack(pop)

#define DAT_00a96a84 GP4_GLOBAL(int32_t, 0x00a96a84)
#define DAT_00a96a8c GP4_GLOBAL(uint8_t, 0x00a96a8c)
#define DAT_00a96a98 GP4_GLOBAL(int32_t, 0x00a96a98)
#define DAT_00a954d8 GP4_ARRAY(uint8_t, 0x00a954d8)

typedef void(__stdcall* OutputDebugStringA_t)(const char*);

static __forceinline void Log(const char* text) {
    GP4_IAT(OutputDebugStringA_t, 0x005f0290)(text);
}
#define S_POSDATA GP4_ARRAY(const char, 0x006616dc)
#define S_CARDATA GP4_ARRAY(const char, 0x006616f8)
#define S_OTHERWAIT GP4_ARRAY(const char, 0x00661710)
#define S_NEWTARGET GP4_ARRAY(const char, 0x00661740)
#define S_RECOVER GP4_ARRAY(const char, 0x00661770)
#define S_NOTACTIVE GP4_ARRAY(const char, 0x00661798)
#define S_WAVEFLAG GP4_ARRAY(const char, 0x006617ac)
#define S_NOSTAGE GP4_ARRAY(const char, 0x006617d0)
#define S_SETUP GP4_ARRAY(const char, 0x006617f0)

static __forceinline int FindStateStageIndex(const Unknown_004da6b0_Stage& stage, int id) {
    for (int i = 0; i < stage.IdCount20; i++) {
        if (stage.Ids28[i] == id) return i;
    }
    Log(S_NOSTAGE);
    return -1;
}

#define CREW self->Crews44[car]
#define CARREC self->Cars48[value]
#define FIND(id)                                                   \
    {                                                              \
        Unknown_004da6b0_Stage stage = self->Stages30[CREW.Stage24]; \
        CREW.StageIndex10 = FindStateStageIndex(stage, id);        \
    }
#define SEND(id)                                                                      \
    if (DAT_00a96a8c == 0) {                                                          \
        gp4::thiscall_<0x004dc340, int>(self, car, (int)(id), p5, p6);                \
        return 0;                                                                     \
    }
#define SETTIME CREW.Time70 = DAT_00a96a8c ? DAT_00a96a98 : DAT_00a96a84

// Command 0x15 reads *p5 as a pointer, every other command reads it as a small index, so the car
// count is pinned to 0 in the spec and the body of that copy loop is not exercised.
// FUNCTION: GP4 0x004da6b0
int __fastcall CrewSys_SendStateStageCommand(Unknown_004da6b0* self, void* /*edx*/, int type,
                                             int car, int value, int32_t* p5,
                                             Unknown_004da6b0_Event* p6) {
    switch (type) {
    case 0:
    case 0x26:
    case 0x2a:
        if (CREW.Active00) {
            Log(S_SETUP);
            return 0x80004005;
        }
        self->Owner04->Flags10[car] = 0;
        CREW.Target28 = value;
        CREW.Active00 = 1;
        CREW.Unknown02 = 1;
        CREW.Unknown01 = 1;
        CREW.Stage24 = *p5;
        FIND(type);
        CREW.Unknown1C = 0;
        CREW.Unknown20 = 0;
        CREW.Unknown18 = 0;
        CREW.Unknown14 = 0;
        SEND(type);
        break;
    case 1:
        self->Owner04->Flags10[car] = 0;
        CARREC.Unknown1C = 1;
        CARREC.Unknown03 = (uint8_t)*p5;
        CARREC.Unknown01 = 1;
        CREW.Unknown4F = 0;
        CREW.Unknown4E = 1;
        SETTIME;
        FIND(1);
        CREW.Unknown1C = 0;
        CREW.Unknown20 = 0;
        CREW.Unknown02 = 1;
        CREW.Unknown08 = p6->Unknown00[0];
        SEND(1);
        break;
    case 2:
        self->Owner04->Flags10[car] = 0;
        CREW.Unknown4F = 0;
        CREW.Unknown4E = 1;
        SETTIME;
        FIND(2);
        CREW.Unknown04 = *p5;
        CREW.Unknown1C = 0;
        CREW.Unknown20 = 0;
        CREW.Unknown02 = 1;
        SEND(2);
        break;
    case 3:
    case 4:
    case 0x28:
    case 0x50:
        self->Owner04->Flags10[car] = 0;
        CREW.Unknown02 = 1;
        CREW.Unknown1C = 0;
        CREW.Unknown20 = 0;
        FIND(type);
        CREW.Unknown03 = 1;
        CREW.Unknown4E = 0;
        CREW.Unknown4F = 0;
        self->Cars48[CREW.Target28].Unknown00 = 0;
        if (type == 3) CREW.Unknown08 = p6->Unknown00[0];
        SEND(type);
        break;
    case 5:
    case 6:
    case 0x12:
    case 0x30:
    case 0x32:
    case 0x33:
        if (!CREW.Active00) {
            Log(S_NOTACTIVE);
            return 0x80004005;
        }
        self->Owner04->Flags10[car] = 0;
        CREW.Unknown02 = 1;
        CREW.Unknown1C = 0;
        CREW.Unknown20 = 0;
        FIND(type);
        SEND(type);
        break;
    case 0x10:
        if (CREW.Active00) {
            Log(S_WAVEFLAG);
            return 0x80004005;
        }
        self->Owner04->Flags10[car] = 0;
        CREW.Active00 = 1;
        CREW.Unknown02 = 1;
        CREW.Unknown01 = 1;
        CREW.Stage24 = *p5;
        FIND(0x10);
        CREW.Unknown1C = 0;
        CREW.Unknown20 = 0;
        CREW.Unknown18 = 0;
        CREW.Unknown14 = 0;
        CREW.Unknown03 = 1;
        SEND(0x10);
        break;
    case 0x11:
    case 0x24:
    case 0x2f:
    case 0x37:
    case 0x38:
    case 0x39:
    case 0x3a:
        if (CREW.Active00) {
            Log(S_RECOVER);
            return 0x80004005;
        }
        self->Owner04->Flags10[car] = 0;
        CREW.Active00 = 1;
        CREW.Unknown02 = 1;
        CREW.Unknown01 = 1;
        CREW.Target28 = value;
        CREW.Stage24 = *p5;
        FIND(type);
        CREW.Unknown1C = 0;
        CREW.Unknown20 = 0;
        CREW.Unknown18 = 0;
        CREW.Unknown14 = 0;
        CREW.Unknown03 = 0;
        CREW.Event2C = *p6;
        SEND(type);
        break;
    case 0x13:
    case 0x31:
        self->Owner04->Flags10[car] = 0;
        CREW.Unknown02 = 1;
        CREW.Unknown1C = 0;
        CREW.Unknown20 = 0;
        FIND(type);
        CREW.Unknown03 = 1;
        CREW.Event2C = *p6;
        SEND(type);
        break;
    case 0x15: {
        Log(S_CARDATA);
        const uint8_t* src = (const uint8_t*)*p5;
        for (int i = 0; i < self->CarCount0C; i++) {
            self->Cars48[i].Unknown68 = *(const uint16_t*)src;
            self->Cars48[i].Unknown6A = src[2];
            self->Cars48[i].Unknown74 = *(Unknown_004da6b0_Triple*)&self->Cars48[i].Unknown68;
            src += 0xc;
        }
        break;
    }
    case 0x16:
        Log(S_POSDATA);
        return 0;
    case 0x17:
        ((Unknown_004da6b0_Out*)(self->Owner04->Records218 + p5[0] * 0xa0))->Unknown9C = p5[1];
        return 0;
    case 0x1b:
    case 0x1c:
    case 0x1e:
    case 0x1f:
    case 0x20:
    case 0x27:
    case 0x2b:
    case 0x2c:
    case 0x2d:
        if (!CREW.Active00) {
            return 0x80004005;
        }
        self->Owner04->Flags10[car] = 0;
        if (type == 0x1e) CARREC.Unknown01 = 0;
        CREW.Unknown02 = 1;
        CREW.Unknown1C = 0;
        CREW.Unknown20 = 0;
        FIND(type);
        SEND(type);
        break;
    case 0x22:
        self->Owner04->Flags10[car] = 0;
        CREW.Unknown03 = 1;
        CREW.Unknown02 = 1;
        CREW.Unknown01 = 1;
        CREW.Target28 = value;
        FIND(0x22);
        CREW.Unknown1C = 0;
        CREW.Unknown20 = 0;
        CREW.Event2C = *p6;
        SEND(0x22);
        break;
    case 0x23:
        self->Owner04->Flags10[car] = 0;
        CREW.Unknown03 = 0;
        CREW.Unknown02 = 1;
        CREW.Unknown01 = 1;
        CREW.Target28 = value;
        FIND(0x23);
        CREW.Unknown1C = 0;
        CREW.Unknown20 = 0;
        CREW.Event2C = *p6;
        SEND(0x23);
        break;
    case 0x2e:
        self->Owner04->Flags10[car] = 0;
        CREW.Unknown02 = 1;
        CREW.Unknown1C = 0;
        CREW.Unknown20 = 0;
        FIND(0x2e);
        CREW.Unknown03 = 1;
        CREW.Unknown4E = 1;
        CREW.Unknown4F = 0;
        SETTIME;
        self->Cars48[CREW.Target28].Unknown00 = 0;
        SEND(0x2e);
        break;
    case 0x34:
        gp4::thiscall_<0x004d8b90, int>(self, car);
        gp4::thiscall_<0x004f46d0, int>(self->Owner04, car);
        SEND(0x34);
        break;
    case 0x35:
        if (!CREW.Active00) {
            Log(S_NEWTARGET);
            return 0x80004005;
        }
        self->Owner04->Flags10[car] = 0;
        self->Cars48[CREW.Target28].Unknown01 = 0;
        CARREC.Unknown01 = 1;
        CREW.Target28 = value;
        SEND(0x35);
        break;
    case 0x36: {
        Unknown_004da6b0_Crew* crew = &CREW;
        if (!crew->Active00) {
            Log(S_OTHERWAIT);
            return 0x80004005;
        }
        crew->Unknown4C = 1;
        CREW.Unknown4D = (uint8_t)value;
        SEND(0x36);
        break;
    }
    case 0x3b:
        CARREC.Unknown00 = 1;
        CARREC.Flags02 &= 0xfe;
        return 0;
    case 0x3c:
        CARREC.Unknown00 = 1;
        CARREC.Flags02 |= 1;
        return 0;
    case 0x3d:
        CARREC.Unknown00 = 1;
        CARREC.Flags02 &= 0xfd;
        return 0;
    case 0x3e:
        CARREC.Unknown00 = 1;
        CARREC.Flags02 |= 2;
        return 0;
    case 0x3f:
        CARREC.Unknown00 = 1;
        CARREC.Flags02 &= 0xfb;
        return 0;
    case 0x40:
        CARREC.Unknown00 = 1;
        CARREC.Flags02 |= 4;
        return 0;
    case 0x41:
        CARREC.Unknown00 = 1;
        CARREC.Flags02 &= 0xf7;
        return 0;
    case 0x42:
        CARREC.Unknown00 = 1;
        CARREC.Flags02 |= 8;
        return 0;
    case 0x43:
        CARREC.Unknown00 = 1;
        CARREC.Flags02 &= 0xef;
        return 0;
    case 0x44:
        CARREC.Unknown00 = 1;
        CARREC.Flags02 |= 0x10;
        return 0;
    case 0x45:
        CARREC.Unknown00 = 1;
        CARREC.Flags02 &= 0xdf;
        return 0;
    case 0x46:
        CARREC.Unknown00 = 1;
        CARREC.Flags02 |= 0x20;
        return 0;
    case 0x47:
        GP4_GLOBAL(uint32_t, 0x00a9556c) |= 1u << value;
        DAT_00a954d8[value * 4] = (uint8_t)*p5;
        return 0;
    case 0x48:
        GP4_GLOBAL(uint32_t, 0x00a95570) |= 1u << value;
        DAT_00a954d8[value * 4] = (uint8_t)*p5;
        return 0;
    case 0x49:
        GP4_GLOBAL(uint32_t, 0x00a95574) |= 1u << value;
        return 0;
    case 0x4a:
        GP4_GLOBAL(uint32_t, 0x00a95578) |= 1u << value;
        return 0;
    case 0x4b:
        GP4_GLOBAL(uint32_t, 0x00a9557c) |= 1u << value;
        return 0;
    case 0x4c:
        GP4_GLOBAL(uint32_t, 0x00a95580) |= 1u << value;
        return 0;
    case 0x4d:
        GP4_GLOBAL(uint32_t, 0x00a95584) |= 1u << value;
        return 0;
    case 0x4e:
        GP4_GLOBAL(uint32_t, 0x00a95584) |= 1u << value;
        return 0;
    case 0x4f:
        GP4_GLOBAL(uint32_t, 0x00a95588) |= 1u << value;
        return 0;
    }
    return 0;
}
GP4_IMPL(0x004da6b0, CrewSys_SendStateStageCommand,
         "thiscall(ptr[0x70]:{0x58:ptr[0x10]:bytes,0x5c:u8{=0,0,0,1},0x60:ptr[0x100]:bytes,0x64:u32[0..8],4:ptr[0x668]:{0x10:ptr[8]:bytes,0x14:ptr[0x20]:u32[0..3],0x18:ptr[0x20]:u32[0..3],0x194:ptr[0x40]:{0x30:u32{=0}},0x1fc:ptr[0x10]:u8{0,1},0x200:ptr[0x10]:bytes,0x20c:ptr[0x10]:bytes,0x210:ptr[0x200]:bytes,0x214:ptr[0x10]:bytes,0x218:ptr[0x400]:bytes,0x224:u32[0..8],0x650:ptr[0x100]:{0x18*8/0x20:u32{=0xffffffff,1}},0x658:ptr[0x20]:bytes,0x664:ptr[0x10]:bytes},0xc:u32{=0},0x30:ptr[0xb8]:{0x20*4/0x2c:u32[0..4],0x28*4/0x2c:ptr[0x18]:{0*4/4:u32{=0,1,2,3,0x10,0x12,0x1b,0x22,0x23,0x26,0x2e,0x31}}},0x44:ptr[0x220]:{0*4/0x88:u8{=0,1},0x24*4/0x88:u32[0..3],0x28*4/0x88:u32[0..3]},0x48:ptr[0x280]:bytes}, i32[0..0x51], i32[0..3], i32[0..3], ptr[0x10]:{0:u32[0..3],4:u32[0..3]}, ptr[0x20]:bytes) -> i32; cases=1000; wall=1800; globals=fuzz:i32; gfields={0x00a96a8c:u8{=0,1},0x00aa1b56:u8{=0,1},0x00a51fd8*4/4:ptr[0x4400]:{0x2d4*25/0x2a0:u8{=0,1,0xff}, 0x414*24/0x2a0:u8{=0,1,1,0xff}, 0x408:u32{=0}, 0x6a8:u32[0..1], 0x948:u32[0..2], 0xbe8:u32[0..3], 0xe88:u32[0..4], 0x1128:u32[0..5], 0x13c8:u32[0..6], 0x1668:u32[0..7], 0x1908:u32[0..8], 0x1ba8:u32[0..9], 0x1e48:u32[0..10], 0x20e8:u32[0..11], 0x2388:u32[0..12], 0x2628:u32[0..13], 0x28c8:u32[0..14], 0x2b68:u32[0..15], 0x2e08:u32[0..16], 0x30a8:u32[0..17], 0x3348:u32[0..18], 0x35e8:u32[0..19], 0x3888:u32[0..20], 0x3b28:u32[0..21], 0x3dc8:u32[0..22], 0x4068:u32[0..23]}}")
