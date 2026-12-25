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
    int32_t Field10;
    int32_t Field14;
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
    int32_t Field20;
    int32_t Field24;
};

struct FlagPostRecord {
    uint32_t Words[4];
};
#pragma pack(pop)

#define g_aMarshalCrews GP4_ARRAY(MarshalCrewRecord, 0x00a94f70)
#define g_aMarshalTemplates GP4_ARRAY(MarshalCrewTemplateRecord, 0x00a96288)
#define g_abMarshalPostFlagged GP4_ARRAY(uint8_t, 0x00a95998)
#define g_abMarshalPostWaved GP4_ARRAY(uint8_t, 0x00a959cb)
#define g_anMarshalReq_QueueFlagPost GP4_ARRAY(int32_t, 0x00a95ad0)
#define g_pMarshalFlagMasks GP4_GLOBAL(uint32_t*, 0x00a95a04)
#define g_pFlagPostRecords GP4_GLOBAL(uint8_t*, 0x00a96ad8)
#define g_bMarshalCrew_FinishFlagManActive GP4_GLOBAL(uint8_t, 0x00a96b1c)
#define g_nMarshalReq_QueueHead GP4_GLOBAL(int32_t, 0x00a96b20)
#define g_nMarshalReq_QueueTail GP4_GLOBAL(int32_t, 0x00a96b24)
#define g_nMarshalCrew_NextSearchStart GP4_GLOBAL(int32_t, 0x00a96b28)
#define g_nCrewSys_NumMarshalCrews GP4_GLOBAL(int32_t, 0x00aa1b28)

static __forceinline int FindCrewForPost(int post)
{
    for (int c = 0; c < g_nCrewSys_NumMarshalCrews; c++) {
        if (g_aMarshalCrews[c].Active00 && g_aMarshalCrews[c].Field04 == post)
            return c;
    }
    return -1;
}

static __forceinline int FindFreeCrew()
{
    int num = g_nCrewSys_NumMarshalCrews;
    int c = g_nMarshalCrew_NextSearchStart;
    int last = (c + num - 1) % num;
    while (c != last) {
        if (!g_aMarshalCrews[c].Active00) {
            g_nMarshalCrew_NextSearchStart = (c + 1) % num;
            return c;
        }
        c = (c + 1) % num;
    }
    return -1;
}

static __forceinline int FindQueuedPost(int post)
{
    int q = g_nMarshalReq_QueueHead;
    int tail = g_nMarshalReq_QueueTail;
    if (q != tail) {
        int last = (tail - 1) % 51;
        while (q != last) {
            if (g_anMarshalReq_QueueFlagPost[q] == post)
                return q;
            q = (q + 1) % 51;
        }
    }
    return -1;
}

static __forceinline void CopyTemplate(MarshalCrewRecord& crew, const MarshalCrewTemplateRecord& t)
{
    crew.Field0b = t.Field05;
    crew.Field0a = t.Field04;
    crew.Field09 = t.Field03;
    crew.Field08 = t.Field02;
    crew.Field0c = t.Field14;
    crew.Field18 = t.Field0c;
    crew.Field1c = t.Field10;
    crew.Field28 = t.Field18;
    crew.Field2c = t.Field1c;
    crew.Field10 = t.Field20;
    crew.Field14 = t.Field24;
}

// FUNCTION: GP4 0x004e7d20
void __cdecl MarshalCrew_ProcessFlagPostEvents()
{
    int word = 0;
    int remaining;
    for (remaining = 51; remaining > -13; remaining -= 32, word++) {
        uint32_t mask = 1;
        uint32_t bits = g_pMarshalFlagMasks[word];
        unsigned count = remaining < 32 ? remaining : 32;
        for (unsigned bit = 0; bit < count; bit++, mask <<= 1) {
            int post = word * 32 + bit;
            if (mask & bits) {
                g_abMarshalPostFlagged[post] = 1;
                gp4::cdecl_<0x004e7b00, void>(post, *(FlagPostRecord*)(g_pFlagPostRecords + post * 16));
                if (g_pFlagPostRecords[post * 16] == 0x32 || post == 50) {
                    MarshalCrewRecord& flagman = g_aMarshalCrews[20];
                    CopyTemplate(flagman, g_aMarshalTemplates[post]);
                    g_bMarshalCrew_FinishFlagManActive = 1;
                    g_aMarshalTemplates[post].AssignedCrew08 = 20;
                    flagman.Active00 = 1;
                    flagman.Field04 = post;
                    flagman.Field03 = 0;
                    flagman.Field02 = 0;
                    flagman.Field38 = 0;
                } else {
                    int c = FindCrewForPost(post);
                    if (c != -1) {
                        g_aMarshalCrews[c].Unknown01 = 1;
                        g_aMarshalCrews[c].Field02 = 1;
                        g_aMarshalCrews[c].Field09 = g_aMarshalTemplates[post].Field03;
                    } else if ((c = FindFreeCrew()) != -1) {
                        g_aMarshalTemplates[post].AssignedCrew08 = c;
                        MarshalCrewRecord& crew = g_aMarshalCrews[c];
                        CopyTemplate(crew, g_aMarshalTemplates[post]);
                        crew.Active00 = 1;
                        crew.Field04 = post;
                        crew.Field03 = 0;
                        crew.Field02 = 0;
                        crew.Field38 = 0;
                    } else if (FindQueuedPost(post) == -1) {
                        int tail = g_nMarshalReq_QueueTail;
                        g_anMarshalReq_QueueFlagPost[tail] = post;
                        g_nMarshalReq_QueueTail = (tail + 1) % 51;
                    }
                }
            } else {
                g_abMarshalPostFlagged[post] = 0;
            }
        }
    }

    word = 0;
    for (remaining = 51; remaining > -13; remaining -= 32, word++) {
        uint32_t mask = 1;
        uint32_t bits = g_pMarshalFlagMasks[word + 2];
        unsigned count = remaining < 32 ? remaining : 32;
        for (unsigned bit = 0; bit < count; bit++, mask <<= 1) {
            int post = word * 32 + bit;
            if (mask & bits) {
                g_abMarshalPostWaved[post] = 1;
                int c = FindCrewForPost(post);
                if (c != -1) {
                    g_aMarshalCrews[c].Unknown01 = 1;
                    g_aMarshalCrews[c].Field02 = 0;
                    g_aMarshalCrews[c].Field03 = 1;
                }
            } else {
                g_abMarshalPostWaved[post] = 0;
            }
        }
    }
}
GP4_IMPL(0x004e7d20, MarshalCrew_ProcessFlagPostEvents, "cdecl() -> void; globals=fuzz:i32; gfields={0x00a95a04:ptr[0x18]:{*bytes, 0:u32{=0,1,0x80000001,0x0000ff00,0xf0f0f0f0}, 4:u32{=0,1,0x40000,0x7ffff,0x12345}}, 0x00a96ad8:ptr[0x340]:{*bytes, 0*51/16:u8{0x32,0x01,0x02}, 0xc*51/16:ptr[0x130]:bytes}, 0x00aa1b28:u32{=1,2,3,5,9,20,20,0xffffffff}, 0x00a96b28:u32{=0,0,1,2,3,5,9,19}, 0x00a96b20:u32[0..50], 0x00a96b24:u32[1..8], 0x00a95ad0*51/4:i32[0..50], 0x00a94f70*21/60:u8{=0,1,1,1}, 0x00a94f74*21/60:i32[0..50], 0x00a96288*2040:u8[0..255]}")
