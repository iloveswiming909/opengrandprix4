#include <gp4/gp4.h>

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
    uint8_t Pad10[8];
    int32_t Field18;
    int32_t Field1c;
    uint8_t Pad20[8];
    int32_t Field28;
    int32_t Field2c;
    uint8_t Pad30[8];
    int32_t Field38;
};

struct MarshalCrewTemplateRecord {
    uint8_t Pad00[2];
    uint8_t Field02;
    uint8_t Field03;
    uint8_t Field04;
    uint8_t Field05;
    uint8_t Pad06[2];
    int32_t AssignedCrew08;
    int32_t Field0c;
    int32_t Field10;
    int32_t Field14;
    int32_t Field18;
    int32_t Field1c;
    uint8_t Pad20[8];
};
#pragma pack(pop)

#define g_nMarshalReq_QueueHead GP4_GLOBAL(int32_t, 0x00a96b20)
#define g_nMarshalReq_QueueTail GP4_GLOBAL(int32_t, 0x00a96b24)
#define g_nMarshalCrew_NextSearchStart GP4_GLOBAL(int32_t, 0x00a96b28)
#define g_nCrewSys_NumMarshalCrews GP4_GLOBAL(int32_t, 0x00aa1b28)

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_nCrewSys_NumMarshalCrews, g_nMarshalCrew_NextSearchStart, g_nMarshalReq_QueueHead, g_nMarshalReq_QueueTail.
// FUNCTION: GP4 0x004e81a0
int __cdecl MarshalCrew_AssignQueuedFlagPosts() {
    MarshalCrewTemplateRecord* templates = GP4_ARRAY(MarshalCrewTemplateRecord, 0x00a96288);
    int32_t* queue = GP4_ARRAY(int32_t, 0x00a95ad0);

    int32_t head = g_nMarshalReq_QueueHead;
    if (head == g_nMarshalReq_QueueTail) {
        return g_nMarshalReq_QueueTail;
    }

    const int32_t numCrews = g_nCrewSys_NumMarshalCrews;
    int32_t searchStart = g_nMarshalCrew_NextSearchStart;

    for (;;) {
        const int32_t post = queue[head];
        const int32_t wrapped = searchStart + numCrews - 1;
        const int32_t startRemainder = wrapped % numCrews;
        const int32_t startQuotient = wrapped / numCrews;
        if (searchStart == startRemainder) {
            return startQuotient;
        }

        int32_t crew = searchStart;
        while (GP4_ARRAY(MarshalCrewRecord, 0x00a94f70)[crew].Active00 != 0) {
            crew = (crew + 1) % numCrews;
            if (crew == startRemainder) {
                return startQuotient;
            }
        }

        const int32_t foundQuotient = (crew + 1) / numCrews;
        searchStart = (crew + 1) % numCrews;
        g_nMarshalCrew_NextSearchStart = searchStart;
        if (crew == -1) {
            return foundQuotient;
        }

        templates[post].AssignedCrew08 = crew;
        MarshalCrewTemplateRecord& src = templates[crew];
        GP4_ARRAY(MarshalCrewRecord, 0x00a94f70)[crew].Field0b = src.Field05;
        GP4_ARRAY(MarshalCrewRecord, 0x00a94f70)[crew].Field0a = src.Field04;
        GP4_ARRAY(MarshalCrewRecord, 0x00a94f70)[crew].Field09 = src.Field03;
        GP4_ARRAY(MarshalCrewRecord, 0x00a94f70)[crew].Field08 = src.Field02;
        GP4_ARRAY(MarshalCrewRecord, 0x00a94f70)[crew].Field0c = src.Field14;
        GP4_ARRAY(MarshalCrewRecord, 0x00a94f70)[crew].Field18 = src.Field0c;
        GP4_ARRAY(MarshalCrewRecord, 0x00a94f70)[crew].Field1c = src.Field10;
        const int32_t srcField18 = src.Field18;
        const int32_t srcField1c = src.Field1c;
        GP4_ARRAY(MarshalCrewRecord, 0x00a94f70)[crew].Active00 = 1;
        GP4_ARRAY(MarshalCrewRecord, 0x00a94f70)[crew].Field04 = post;
        GP4_ARRAY(MarshalCrewRecord, 0x00a94f70)[crew].Field03 = 0;
        GP4_ARRAY(MarshalCrewRecord, 0x00a94f70)[crew].Field02 = 0;
        GP4_ARRAY(MarshalCrewRecord, 0x00a94f70)[crew].Field28 = srcField18;
        GP4_ARRAY(MarshalCrewRecord, 0x00a94f70)[crew].Field2c = srcField1c;
        GP4_ARRAY(MarshalCrewRecord, 0x00a94f70)[crew].Field38 = 0;

        head = (head + 1) % 51;
        g_nMarshalReq_QueueHead = head;
        if (head == g_nMarshalReq_QueueTail) {
            return g_nMarshalReq_QueueTail;
        }
    }
}
GP4_IMPL(0x004e81a0, MarshalCrew_AssignQueuedFlagPosts, "cdecl() -> i32; gfields={0x00aa1b28:i32[1..21],0x00a94f34:u8[0..1],0x00a96b20:i32[0..50],0x00a96b24:i32[0..50],0x00a96b28:i32[-1..20],0x00a95ad0*51/4:i32[0..50],0x00a94f70*21/0x3c:u8[0..1],0x00a9628a*21/0x28:u8[0..255],0x00a9628b*21/0x28:u8[0..255],0x00a9628c*21/0x28:u8[0..255],0x00a9628d*21/0x28:u8[0..255],0x00a96294*21/0x28:i32[-1000..1000],0x00a96298*21/0x28:i32[-1000..1000],0x00a9629c*21/0x28:i32[-1000..1000],0x00a962a0*21/0x28:i32[-1000..1000],0x00a962a4*21/0x28:i32[-1000..1000]}")
