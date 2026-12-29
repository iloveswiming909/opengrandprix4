#include <gp4/gp4.h>

#pragma pack(push, 1)
struct ReplayCrewLayout {
    uint8_t Unknown00[0x34];
    int32_t pitCrews;
    uint8_t Unknown38[0xc];
    int32_t pitCrewSize;
    int32_t recoveryCrewSize;
};
struct ReplayCrew {
    uint8_t Unknown00[4];
    int32_t Unknown04;
    uint8_t Unknown08[0x20];
    int32_t targetCar;
    uint8_t Unknown2c[0x5c];
};
struct ReplayPosition {
    uint8_t Unknown00[0x68];
    uint32_t x;
    uint8_t Unknown6c[4];
    uint32_t z;
    uint8_t Unknown74[0xc];
    uint32_t y;
    uint8_t Unknown84[0x1c];
};
struct ReplayList {
    uint32_t count;
    const uint32_t* data;
};
struct ReplayBuffer {
    uint8_t Unknown00[4];
    ReplayCrewLayout* layout;
    uint8_t Unknown08[0x2c];
    int32_t firstRecoveryCrew;
    uint8_t Unknown38[0xc];
    ReplayCrew* crews;
    ReplayPosition* positions;
    uint8_t Unknown4c[0xc];
    uint32_t* lastEventTime;
    uint8_t full;
    uint8_t Unknown5d[3];
    uint32_t* data;
    int32_t used;
    int32_t eventCount;
};
#pragma pack(pop)

#define g_nCrewSys_LastGameTime GP4_GLOBAL(uint32_t, 0x00a96a84)
#define g_nCrewSys_NumPitCrews GP4_GLOBAL(int32_t, 0x00aa1b20)
#define g_nCrewSys_NumRecoveryCrews GP4_GLOBAL(int32_t, 0x00aa1b24)
#define DAT_00aa1b30 GP4_GLOBAL(int32_t, 0x00aa1b30)
#define DAT_00aa1b34 GP4_GLOBAL(int32_t, 0x00aa1b34)
#define DAT_00aa1b38 GP4_GLOBAL(int32_t, 0x00aa1b38)
#define DAT_00aa1b40 GP4_GLOBAL(int32_t, 0x00aa1b40)
#define DAT_00aa1b44 GP4_GLOBAL(int32_t, 0x00aa1b44)
#define DAT_00aa1b56 GP4_GLOBAL(int8_t, 0x00aa1b56)

typedef void(__stdcall* OutputDebugStringA_t)(const char*);

static __forceinline void Put(ReplayBuffer* self, uint32_t value) {
    self->data[self->used] = value;
    self->used++;
}

static __forceinline void PutHeader(ReplayBuffer* self, uint32_t type, int crew) {
    int targetCar = self->crews[crew].targetCar;
    Put(self, type);
    Put(self, g_nCrewSys_LastGameTime);
    Put(self, crew * 0x10000 + targetCar);
}

static __forceinline void PutDwords(ReplayBuffer* self, const uint32_t* source, int count) {
    uint32_t* target = self->data + self->used;
    for (int i = 0; i < count; i++) {
        target[i] = source[i];
    }
    self->used += count;
}

static __forceinline void StampCrew(ReplayBuffer* self, int crew) {
    self->lastEventTime[crew] = g_nCrewSys_LastGameTime;
}

static __forceinline int RecoveryCrewIndex(ReplayBuffer* self, int member) {
    ReplayCrewLayout* layout = self->layout;
    return (member - layout->pitCrewSize * layout->pitCrews) / layout->recoveryCrewSize +
           self->firstRecoveryCrew;
}

// Appends one crew command to the replay buffer: type, time, crew and target car, then the
// command's own data. Command 0x17 overwrites an earlier one that 0x004ddc00 finds, after
// shifting the events behind it.
// FUNCTION: GP4 0x004dc340
void __fastcall FUN_004dc340(ReplayBuffer* self, void* /*edx*/, int crew, int type,
                             const ReplayList* list, const uint32_t* extra) {
    if (self->full) {
        return;
    }
    switch (type) {
    case 0x18: case 0x19: case 0x1a:
        PutHeader(self, type, crew);
        self->eventCount++;
        break;
    case 1:
        PutHeader(self, 1, crew);
        Put(self, list->count);
        if (DAT_00aa1b56 > 0) {
            Put(self, extra[0]);
        }
        StampCrew(self, crew);
        self->eventCount++;
        break;
    case 3: case 4: case 0x10: case 0x14: case 0x1b: case 0x1c: case 0x1d: case 0x1e: case 0x1f:
    case 0x20: case 0x21: case 0x25: case 0x27: case 0x28: case 0x29: case 0x2b: case 0x2c:
    case 0x2d: case 0x2e: case 0x30: case 0x33: case 0x34: case 0x35: case 0x36: case 0x50:
        PutHeader(self, type, crew);
        if (DAT_00aa1b56 > 0 && type == 3) {
            Put(self, extra[0]);
        }
        StampCrew(self, crew);
        self->eventCount++;
        break;
    case 0: case 7: case 8: case 10: case 0xb: case 0xc: case 0xd: case 0xe: case 0xf:
    case 0x26: case 0x2a: case 0x32: case 0x47: case 0x48:
        PutHeader(self, type, crew);
        Put(self, list->count);
        StampCrew(self, crew);
        self->eventCount++;
        break;
    case 2: {
        PutHeader(self, 2, crew);
        Put(self, self->crews[crew].Unknown04);
        const ReplayPosition* position = &self->positions[self->crews[crew].targetCar];
        uint32_t point[3];
        point[0] = position->x;
        point[1] = position->y;
        point[2] = position->z;
        PutDwords(self, point, 3);
        Put(self, gp4::stdcall_<0x004d9080, uint32_t>(self->crews[crew].targetCar));
        StampCrew(self, crew);
        self->eventCount++;
        break;
    }
    case 5: case 6: case 0x12: case 0x3b: case 0x3c: case 0x3d: case 0x3e: case 0x3f: case 0x40:
    case 0x41: case 0x42: case 0x43: case 0x44: case 0x45: case 0x46: case 0x49: case 0x4a:
    case 0x4b: case 0x4c: case 0x4d: case 0x4e: case 0x4f:
        PutHeader(self, type, crew);
        StampCrew(self, crew);
        self->eventCount++;
        break;
    case 0x11: case 0x24: case 0x37: case 0x38: case 0x39: case 0x3a:
        PutHeader(self, type, crew);
        Put(self, list->count);
        PutDwords(self, extra, 4);
        StampCrew(self, crew);
        self->eventCount++;
        break;
    case 0x23:
        PutHeader(self, 0x23, crew);
        PutDwords(self, extra, 4);
        StampCrew(self, crew);
        self->eventCount++;
        break;
    case 0x13: case 0x22: case 0x31:
        PutHeader(self, type, crew);
        PutDwords(self, extra + 4, 4);
        StampCrew(self, crew);
        self->eventCount++;
        break;
    case 0x2f:
        Put(self, 0x2f);
        Put(self, g_nCrewSys_LastGameTime);
        Put(self, crew << 16);
        Put(self, list->count);
        PutDwords(self, extra, 8);
        StampCrew(self, crew);
        self->eventCount++;
        break;
    case 0x16:
        // Commands 0x16 and 0x17 pass a crew member's index instead of the crew's.
        PutHeader(self, 0x16, RecoveryCrewIndex(self, crew));
        Put(self, crew);
        PutDwords(self, extra, 6);
        self->eventCount++;
        break;
    case 0x17: {
        int member = crew;
        int index;
        int pitMembers = DAT_00aa1b30 * g_nCrewSys_NumPitCrews;
        int recoveryMembers = DAT_00aa1b34 * g_nCrewSys_NumRecoveryCrews;
        if (member < pitMembers) {
            index = member / self->layout->pitCrewSize;
        } else if (member < recoveryMembers + pitMembers) {
            index = RecoveryCrewIndex(self, member);
        } else if (member < DAT_00aa1b44 - 1) {
            index = (member - recoveryMembers - pitMembers) / DAT_00aa1b38 +
                    g_nCrewSys_NumRecoveryCrews + g_nCrewSys_NumPitCrews;
        } else {
            index = DAT_00aa1b40 - 1;
        }
        int targetCar = self->crews[index].targetCar;
        int found = type;
        int position;
        uint32_t time = gp4::thiscall_<0x004ddc00, uint32_t>(self, g_nCrewSys_LastGameTime, index,
                                                             &found, &position);
        bool insert = static_cast<uint8_t>(found) != 0;
        int end = 0;
        if (insert) {
            int tail = self->used - position;
            if (tail) {
                gp4::cdecl_<0x005db480, int>(self->data + position + list->count * 2 + 5,
                                             self->data + position, tail * 4);
            }
            end = self->used;
            self->used = position;
        }
        Put(self, 0x17);
        Put(self, time);
        Put(self, index * 0x10000 + targetCar);
        Put(self, member);
        Put(self, list->count);
        uint32_t* target = self->data + self->used;
        const uint32_t* source = list->data;
        for (uint32_t i = 0; i < (list->count << 3) >> 2; i++) {
            target[i] = source[i];
        }
        self->used += list->count * 2;
        if (insert) {
            self->used = end + list->count * 2 + 5;
        }
        self->eventCount++;
        break;
    }
    default:
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(
            "FAILED TO ADD REPLAY EVENT - NOT RECOGNISED TYPE.\n");
        break;
    }
    if (self->used > 0x1f2c) {
        self->full = 1;
    }
}
GP4_IMPL(0x004dc340, FUN_004dc340,
         "thiscall(ptr[0x80]:{4:ptr[0x80]:{0x34:i32[0..3],0x44:i32[1..4],0x48:i32[1..4]},"
         "0xc:u32[0..3],0x34:i32[0..3],0x44:ptr[0x2000]+0x880:{0*2048/4:u32[0..7],0x28*60/136:u32[0..7]},"
         "0x48:ptr[0x500]:bytes,0x58:ptr[0x100]:bytes,0x5c:u8{=0,0,0,0,0,0,0,1},"
         "0x60:ptr[0x8000]:{0*4096/4:u32{=1,2,3,0x15,0x17},0x4000*4096/4:u32{=1,2,3,0x15,0x17}},"
         "0x64:i32{=0,1,4,8,12,20,30,40,0x1f28}}, i32[0..30], i32[0..0x51], "
         "ptr[8]:{0:u32[0..4],4:ptr[0x40]:bytes}, ptr[0x40]:bytes) -> void; cases=1000; wall=1800; "
         "gfields={0x00a51fd8*8/4:ptr[0x4400]:{0x2d4*25/0x2a0:u8{=0,1,0xff}, 0x414*24/0x2a0:u8{=0,1,1,0xff}, 0x408:u32{=0}, 0x6a8:u32[0..1], 0x948:u32[0..2], 0xbe8:u32[0..3], 0xe88:u32[0..4], 0x1128:u32[0..5], 0x13c8:u32[0..6], 0x1668:u32[0..7], 0x1908:u32[0..8], 0x1ba8:u32[0..9], 0x1e48:u32[0..10], 0x20e8:u32[0..11], 0x2388:u32[0..12], 0x2628:u32[0..13], 0x28c8:u32[0..14], 0x2b68:u32[0..15], 0x2e08:u32[0..16], 0x30a8:u32[0..17], 0x3348:u32[0..18], 0x35e8:u32[0..19], 0x3888:u32[0..20], 0x3b28:u32[0..21], 0x3dc8:u32[0..22], 0x4068:u32[0..23]},"
         "0x00a96a84:u32[0..0x18],0x00aa1b20:u32[1..3],0x00aa1b24:u32[1..3],"
         "0x00aa1b30:u32[1..3],0x00aa1b34:u32[1..2],0x00aa1b38:u32[1..3],0x00aa1b40:u32[1..16],"
         "0x00aa1b44:u32[0..40],0x00aa1b56:u8{=0,1,0xff}}")
