#include <gp4/gp4.h>

#pragma pack(push, 1)
struct CrewReplayEvent {
    uint32_t Type;
    int32_t Time;
    uint16_t Car;
    uint16_t Crew;
    int32_t Data[1];  // length depends on the type (g_anCrewReplayEventLength, in dwords)
};
struct CrewReplayCrew {
    uint8_t Unknown00[3];
    uint8_t Unknown03;
    uint8_t Unknown04[0x84];
};
struct CrewReplayCar {
    int32_t Unknown00;
    int32_t Unknown04;
    uint8_t Unknown08[0x98];
};
struct CrewReplayOwner {
    uint8_t Unknown00[0x10];
    uint8_t* CrewFlags10;
};
struct CrewReplaySystem {
    int32_t Unknown00;
    CrewReplayOwner* Owner;
    int32_t Unknown08;
    int32_t CarCount;
    uint8_t Unknown10[0x34];
    CrewReplayCrew* Crews;
    CrewReplayCar* Cars;
    uint8_t Unknown4C[0x10];
    uint8_t Unknown5C;
    uint8_t Unknown5D[3];
    int32_t* EventBuffer;
    int32_t EventBufferUsed;
    int32_t EventCount;
};
#pragma pack(pop)

typedef void(__stdcall* OutputDebugStringA_t)(const char*);

#define g_anCrewReplayEventLength GP4_ARRAY(const int32_t, 0x00661e78)
#define DAT_00aa1b56 GP4_GLOBAL(int8_t, 0x00aa1b56)  // > 0: events 1 and 3 carry one more dword
#define S_UNEXPECTED_TOKEN GP4_ARRAY(const char, 0x00662038)
#define S_NOT_IMPLEMENTED GP4_ARRAY(const char, 0x0066208c)

static __forceinline void Log(const char* text) {
    GP4_IAT(OutputDebugStringA_t, 0x005f0290)(text);
}

static __forceinline void SendStateStageCommand(CrewReplaySystem* self, int type, int crew, int car,
                                                int32_t* args, int32_t* event) {
    gp4::thiscall_<0x004da6b0, int>(self, type, crew, car, args, event);
}

// Walks the crew replay buffer and sends every event with from <= time < to to the crew system.
// Both argument blocks live across the loop: an event that does not set them passes what the
// previous one left there.
// FUNCTION: GP4 0x004dd490
void __fastcall CrewSys_ReplayEventsInRange(CrewReplaySystem* self, void* /*edx*/, int from, int to) {
    int32_t args[3];
    int32_t event[8];

    if (from == to || self->EventCount == 0 || self->Unknown5C != 0) return;

    int pos = 0;
    CrewReplayEvent* record = (CrewReplayEvent*)self->EventBuffer;
    uint32_t type = record->Type;
    int car = record->Car;
    int crew = record->Crew;
    int time = record->Time;

    for (int i = 0; time < to;) {
        if (time >= from) {
            int32_t* data = record->Data;
            switch (type) {
            case 0x2f:
                args[0] = data[0];
                for (int k = 0; k < 8; k++) event[k] = data[1 + k];
                SendStateStageCommand(self, 0x2f, crew, 0, args, event);
                break;
            case 0x01:
                args[0] = data[0];
                if (DAT_00aa1b56 > 0) event[0] = data[1];
                SendStateStageCommand(self, 0x01, crew, car, args, event);
                break;
            case 0x03: case 0x04: case 0x10: case 0x12: case 0x1b: case 0x1c: case 0x1d:
            case 0x1e: case 0x1f: case 0x20: case 0x21: case 0x25: case 0x27: case 0x28:
            case 0x29: case 0x2b: case 0x2c: case 0x2d: case 0x2e: case 0x30: case 0x33:
            case 0x34: case 0x35: case 0x36: case 0x50:
                if (DAT_00aa1b56 > 0 && type == 0x03) event[0] = data[0];
                SendStateStageCommand(self, type, crew, car, args, event);
                break;
            case 0x32:
                args[0] = data[0];
                SendStateStageCommand(self, 0x32, crew, car, args, event);
                break;
            case 0x14:
                self->Crews[crew].Unknown03 = 1;
                self->Owner->CrewFlags10[crew] = 0;
                break;
            case 0x02:
                args[0] = data[0];
                self->Cars[car].Unknown04 = data[4];
                SendStateStageCommand(self, 0x02, crew, car, args, event);
                break;
            case 0x11: case 0x24: case 0x37: case 0x38: case 0x39: case 0x3a:
                args[0] = data[0];
                SendStateStageCommand(self, type, crew, car, args, &data[1]);
                break;
            case 0x23:
                SendStateStageCommand(self, 0x23, crew, car, args, event);
                break;
            case 0x13: case 0x22: case 0x31:
                event[4] = data[0];
                event[5] = data[1];
                event[6] = data[2];
                event[7] = data[3];
                SendStateStageCommand(self, type, crew, car, args, event);
                break;
            case 0x15:
                args[0] = (int32_t)data;
                SendStateStageCommand(self, 0x15, crew, car, args, event);
                break;
            case 0x17:
                args[0] = data[0];
                args[1] = (int32_t)&data[1];
                SendStateStageCommand(self, 0x17, crew, car, args, event);
                break;
            case 0x18: case 0x19: case 0x1a:
                Log(S_NOT_IMPLEMENTED);
                break;
            case 0x00: case 0x07: case 0x08: case 0x0a: case 0x0b: case 0x0c: case 0x0d:
            case 0x0e: case 0x26: case 0x2a: case 0x47: case 0x48:
                args[0] = data[0];
                SendStateStageCommand(self, type, crew, car, args, event);
                break;
            case 0x3b: case 0x3c: case 0x3d: case 0x3e: case 0x3f: case 0x40: case 0x41:
            case 0x42: case 0x43: case 0x44: case 0x45: case 0x46: case 0x49: case 0x4a:
            case 0x4b: case 0x4c: case 0x4d: case 0x4e: case 0x4f:
                SendStateStageCommand(self, type, crew, car, args, event);
                break;
            case 0x16:
                break;
            default:
                Log(S_UNEXPECTED_TOKEN);
                return;
            }
        }

        if (++i >= self->EventCount) return;

        if (type == 0x15) {
            pos += 3 * (self->CarCount + 1);
        } else if (type == 0x17) {
            pos += 2 * self->EventBuffer[pos + 4] + 5;
        } else {
            pos += g_anCrewReplayEventLength[type];
            if (DAT_00aa1b56 > 0 && (type == 0x03 || type == 0x01)) pos++;
        }
        record = (CrewReplayEvent*)&self->EventBuffer[pos];
        type = record->Type;
        car = record->Car;
        time = record->Time;
        crew = record->Crew;
    }
}

// The buffer holds words that are valid in every role (type, time, car, stage, argument), so an
// event of any length is followed by a readable one; the first event also varies its crew. Two
// combinations are left out because the original reads wild memory on them: a type above 0x50 that
// the time window skips (it still indexes the length table), and event 0x10 (it sets no
// argument, so the callee takes a leftover stack value as its stage index). this+0x6c is not a field
// this function reads; it only selects the unknown-type case.
GP4_IMPL(0x004dd490, CrewSys_ReplayEventsInRange,
    "thiscall(ptr[0x70]:{4:ptr[0x668]:{0x10:ptr[0x60]:bytes, 0x14:ptr[0x100]:u32[0..3], 0x18:ptr[0x100]:u32[0..3], "
    "0x194:ptr[0x40]:{0x30:u32{=0}}, 0x1fc:ptr[0x60]:u8{=0,1}, 0x200:ptr[0x60]:bytes, 0x20c:ptr[0x60]:bytes, "
    "0x210:ptr[0x400]:bytes, 0x214:ptr[0x60]:bytes, 0x218:ptr[0x3400]:bytes, 0x224:u32[0..8], "
    "0x650:ptr[0x200]:{0x18*16/0x20:u32{=0xffffffff,1}}, 0x658:ptr[0x100]:bytes, 0x664:ptr[0x60]:bytes}, "
    "0xc:u32[0..3], 0x30:ptr[0xe00]:{0x20*81/0x2c:u32[0..4], "
    "0x28*81/0x2c:ptr[0x18]:{0*4/4:u32{=0,1,2,3,4,0x10,0x11,0x12,0x13,0x1b,0x22,0x23,0x24,0x26,0x2e,0x2f,0x31,0x32}}}, "
    "0x44:ptr[0x220]:{*bytes, 0*4/0x88:u8{=0,1}, 0x24*4/0x88:u32[0..3], 0x28*4/0x88:u32[0..21]}, "
    "0x48:ptr[0x3400]:bytes, 0x58:ptr[0x100]:bytes, 0x5c:u8{=0,0,0,0,0,0,0,0,0,1}, "
    "0x60:ptr[0x4000]:{0*4096/4:u32{=0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80}, 4:u32[0..0x20], 8:u16[0..21], 0xa:u16[0..3]}, "
    "0x64:i32{=0x700,0x800}, 0x68:i32{=0,1,1,2,3,4,6}, 0x6c:u32{=0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}}, "
    "i32{=0,0,0,1,8,0x20}, i32{=0x51,0x51,0x51,0x40,0x20,0}) -> void; corr={ecx+0x60*+0:const_if_zero[ecx+0x6c,0x51], ecx+0x60*+4:const_if_zero[ecx+0x6c,0x20]}; "
    "cases=1000; wall=1800; gfields={0x00a51fd8*81/4:ptr[0x4400]:{0x2d4*25/0x2a0:u8{=0,1,0xff}, 0x414*24/0x2a0:u8{=0,1,1,0xff}, 0x408:u32{=0}, 0x6a8:u32[0..1], 0x948:u32[0..2], 0xbe8:u32[0..3], 0xe88:u32[0..4], 0x1128:u32[0..5], 0x13c8:u32[0..6], 0x1668:u32[0..7], 0x1908:u32[0..8], 0x1ba8:u32[0..9], 0x1e48:u32[0..10], 0x20e8:u32[0..11], 0x2388:u32[0..12], 0x2628:u32[0..13], 0x28c8:u32[0..14], 0x2b68:u32[0..15], 0x2e08:u32[0..16], 0x30a8:u32[0..17], 0x3348:u32[0..18], 0x35e8:u32[0..19], 0x3888:u32[0..20], 0x3b28:u32[0..21], 0x3dc8:u32[0..22], 0x4068:u32[0..23]}, "
    "0x00a96a8c:u8{=0,1}, 0x00aa1b56:u8{=0,1,0xff}, 0x00a96a84:i32[0..0x50], 0x00a96a98:i32, "
    "0x00aa1b20:u32[1..3], 0x00aa1b24:u32[1..3], 0x00aa1b30:u32[1..3], 0x00aa1b34:u32[1..2], 0x00aa1b38:u32[1..3], "
    "0x00aa1b40:u32[1..16], 0x00aa1b44:u32[0..40]}")
