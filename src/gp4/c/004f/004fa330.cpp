#include <gp4/gp4.h>

#pragma pack(push, 1)
// Draw limits of one detail class (distances are squared); read by 0x004f3390.
struct Detail_004fa330 {
    int32_t NearCount;
    int32_t MaxCount;
    int32_t FullCount;
    float NearDistSq;
    float CullDistSq;
    uint8_t Flag14;
    uint8_t Unknown15[3];
    float PartDistSq;
    float PartDrawDistSq;
};
struct TweenSys_004fa330 {
    uint8_t Unknown000[0x30];
    int32_t NumCrews;             // 0x030
    int32_t NumPitCrews;          // 0x034
    int32_t NumRecoveryCrews;     // 0x038
    int32_t NumMarshalCrews;      // 0x03c
    int32_t Count40;              // 0x040
    int32_t PitCrewSize;          // 0x044
    int32_t Count48;              // 0x048
    int32_t Count4c;              // 0x04c
    int32_t Count50;              // 0x050
    int32_t NumFigures;           // 0x054
    void* TrackModel;             // 0x058
    uint8_t Unknown05c[0xe8 - 0x5c];
    void* Engine;                 // 0x0e8
    uint8_t Unknown0ec[0x180 - 0xec];
    uint8_t Flag180;
    uint8_t Flag181;
    uint8_t Flag182;
    uint8_t Flag183;
    uint8_t Flag184;
    uint8_t Unknown185[0x238 - 0x185];
    int32_t SessionType;          // 0x238
    int32_t Slot23c;
    char SetupDir[0x50];          // 0x240
    char SetupFile[0x57c - 0x290];// 0x290
    int32_t NumDetails;           // 0x57c
    Detail_004fa330 Details[5];   // 0x580
};
#pragma pack(pop)

#define g_bCrewSys_TeamPitCrewMode    GP4_GLOBAL(uint8_t, 0x00aa1b54)
#define g_nCrewSys_NumPitCrews        GP4_GLOBAL(int32_t, 0x00aa1b20)
#define g_nCrewSys_NumRecoveryCrews   GP4_GLOBAL(int32_t, 0x00aa1b24)
#define g_nCrewSys_NumMarshalCrews    GP4_GLOBAL(int32_t, 0x00aa1b28)
#define DAT_00aa1b2c GP4_GLOBAL(int32_t, 0x00aa1b2c)
#define DAT_00aa1b30 GP4_GLOBAL(int32_t, 0x00aa1b30)
#define DAT_00aa1b34 GP4_GLOBAL(int32_t, 0x00aa1b34)
#define DAT_00aa1b38 GP4_GLOBAL(int32_t, 0x00aa1b38)
#define DAT_00aa1b3c GP4_GLOBAL(int32_t, 0x00aa1b3c)
#define DAT_00aa1b40 GP4_GLOBAL(int32_t, 0x00aa1b40)
#define DAT_00aa1b44 GP4_GLOBAL(int32_t, 0x00aa1b44)
#define DAT_00663aa0 GP4_GLOBAL(uint8_t, 0x00663aa0)
#define DAT_007ad827 GP4_GLOBAL(uint8_t, 0x007ad827)   // detail level 0..3
#define DAT_00a6643c GP4_GLOBAL(int32_t, 0x00a6643c)

typedef void(__stdcall* OutputDebugStringA_t)(const char* text);

static const int32_t kFail = (int32_t)0x80004005;

static void* OpenSetupFile(char* path, const char* dir, const char* name) {
    char c;
    char* d = path;
    do {
        c = *dir++;
        *d++ = c;
    } while (c != 0);
    d--;
    do {
        c = *name++;
        *d++ = c;
    } while (c != 0);
    const int openPath = gp4::stdcall_<0x0046b070, int>(path);
    return gp4::stdcall_<0x0046b1a0, void*>(openPath, GP4_ARRAY(const char, 0x00642dd0));
}

static void SetDetail(Detail_004fa330* d, int32_t nearCount, int32_t maxCount, int32_t fullCount, float nearDistSq,
                      float cullDistSq, float partDistSq, float partDrawDistSq) {
    d->NearCount = nearCount;
    d->MaxCount = maxCount;
    d->FullCount = fullCount;
    d->NearDistSq = nearDistSq;
    d->CullDistSq = cullDistSq;
    d->Flag14 = 0;
    d->PartDistSq = partDistSq;
    d->PartDrawDistSq = partDrawDistSq;
}

// Sets up the animated crews of a session: stores the options, reads the crew file "<dir><name>" and the setup
// file it selects, creates the render resources and fills the draw limits for the detail level.
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_bCrewSys_TeamPitCrewMode,
// g_nCrewSys_NumPitCrews, g_nCrewSys_NumRecoveryCrews, g_nCrewSys_NumMarshalCrews.
//
// Spec: the setup file holds zero counts (no models, animations or props), its second model count sometimes
// differs; the shadow texture is already loaded (the slot's name is the manager's own path buffer).
// FUNCTION: GP4 0x004fa330
int32_t __fastcall CTweenSys_SetupResources(TweenSys_004fa330* self, void* /*edx*/, const char* name, const char* dir,
                                            void* engine, int32_t flag180, int32_t flag181, int32_t flag182,
                                            int32_t flag184, int32_t flag183, void* trackModel, int32_t sessionType) {
    char path[0x100];

    self->TrackModel = trackModel;
    self->Flag181 = (uint8_t)flag181;
    self->Flag183 = (uint8_t)flag183;
    self->Engine = engine;
    self->Flag180 = (uint8_t)flag180;
    self->Flag182 = (uint8_t)flag182;
    self->Flag184 = (uint8_t)flag184;
    self->SessionType = sessionType;
    if (sessionType == 5) {
        g_bCrewSys_TeamPitCrewMode = 1;
    } else {
        g_bCrewSys_TeamPitCrewMode = 0;
        if (sessionType == 0x80) {
            g_bCrewSys_TeamPitCrewMode = 1;
        }
    }
    DAT_00663aa0 = 1;
    gp4::cdecl_<0x004e50e0, void>();

    void* file = OpenSetupFile(path, dir, name);
    if (file == 0) {
        gp4::cdecl_<0x005db088, int>(path, GP4_ARRAY(const char, 0x00666a48), name);
        return kFail;
    }

    self->Count48 = 2;
    self->NumRecoveryCrews = 8;
    if (g_bCrewSys_TeamPitCrewMode != 0) {
        self->NumPitCrews = 11;
        self->NumMarshalCrews = 20;
        self->Count40 = 1;
        self->PitCrewSize = 20;
        self->Count4c = 1;
        self->Count50 = 1;
    } else {
        self->NumPitCrews = 22;
        self->NumMarshalCrews = 20;
        self->Count40 = 1;
        self->PitCrewSize = 10;
        self->Count4c = 1;
        self->Count50 = 1;
    }
    self->NumCrews = self->NumPitCrews + 29;
    self->NumFigures = self->PitCrewSize * self->NumPitCrews + 37;
    g_nCrewSys_NumPitCrews = self->NumPitCrews;
    g_nCrewSys_NumRecoveryCrews = self->NumRecoveryCrews;
    g_nCrewSys_NumMarshalCrews = self->NumMarshalCrews;
    DAT_00aa1b2c = self->Count40;
    DAT_00aa1b30 = self->PitCrewSize;
    DAT_00aa1b34 = self->Count48;
    DAT_00aa1b38 = self->Count4c;
    DAT_00aa1b3c = self->Count50;
    DAT_00aa1b40 = self->NumCrews;
    DAT_00aa1b44 = self->NumFigures;
    gp4::cdecl_<0x004e5400, int>();
    gp4::thiscall_<0x004fa220, int>(self, file, dir);
    gp4::stdcall_<0x0046b280, int>(file);

    file = OpenSetupFile(path, self->SetupDir, self->SetupFile);
    if (file == 0) {
        return kFail;
    }
    if (gp4::thiscall_<0x004fcdb0, int>(self, GP4_ARRAY(const char, 0x00666a34)) != 0) {
        return kFail;
    }
    if (gp4::thiscall_<0x004fb210, int>(self, file, self->SetupDir) != 0) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x006669f0));
        gp4::stdcall_<0x0046b280, int>(file);
        return kFail;
    }
    gp4::stdcall_<0x0046b280, int>(file);
    if (gp4::thiscall_<0x004fb120, int>(self) != 0) {
        return kFail;
    }
    gp4::thiscall_<0x004f2cf0, int>(self);

    Detail_004fa330* details = self->Details;
    self->NumDetails = 5;
    switch (DAT_007ad827) {
    case 0:
        DAT_00a6643c = 0;
        SetDetail(&details[0], 0, 1, 1, 2500.0f, 62500.0f, 10000.0f, 122500.0f);
        SetDetail(&details[1], 0, 0, 0, 625.0f, 6400.0f, 625.0f, 6400.0f);
        SetDetail(&details[2], 0, 0, 0, 10000.0f, 160000.0f, 900.0f, 40000.0f);
        SetDetail(&details[3], 0, 0, 0, 900.0f, 160000.0f, 625.0f, 6400.0f);
        SetDetail(&details[4], 0, 1, 1, 3600.0f, 62500.0f, 10000.0f, 122500.0f);
        break;
    case 1:
        DAT_00a6643c = 0;
        SetDetail(&details[0], 1, 4, 2, 3600.0f, 122500.0f, 10000.0f, 160000.0f);
        SetDetail(&details[1], 1, 3, 1, 625.0f, 6400.0f, 625.0f, 6400.0f);
        SetDetail(&details[2], 0, 3, 0, 10000.0f, 160000.0f, 10000.0f, 160000.0f);
        SetDetail(&details[3], 0, 3, 0, 900.0f, 160000.0f, 625.0f, 6400.0f);
        SetDetail(&details[4], 1, 4, 2, 3600.0f, 122500.0f, 10000.0f, 160000.0f);
        break;
    case 2:
        DAT_00a6643c = 0;
        SetDetail(&details[0], 2, 8, 5, 3600.0f, 122500.0f, 22500.0f, 250000.0f);
        SetDetail(&details[1], 1, 1, 1, 625.0f, 6400.0f, 625.0f, 6400.0f);
        SetDetail(&details[2], 0, 3, 0, 10000.0f, 160000.0f, 10000.0f, 160000.0f);
        SetDetail(&details[3], 0, 3, 0, 900.0f, 90000.0f, 900.0f, 160000.0f);
        SetDetail(&details[4], 2, 8, 5, 3600.0f, 122500.0f, 22500.0f, 250000.0f);
        break;
    case 3:
        DAT_00a6643c = 1;
        SetDetail(&details[0], 3, 11, 5, 6400.0f, 122500.0f, 22500.0f, 360000.0f);
        SetDetail(&details[1], 1, 3, 2, 625.0f, 6400.0f, 625.0f, 6400.0f);
        SetDetail(&details[2], 0, 5, 0, 10000.0f, 160000.0f, 22500.0f, 250000.0f);
        SetDetail(&details[3], 2, 8, 5, 3600.0f, 122500.0f, 3600.0f, 122500.0f);
        SetDetail(&details[4], 3, 11, 5, 6400.0f, 122500.0f, 22500.0f, 360000.0f);
        break;
    }
    return 0;
}
GP4_IMPL(0x004fa330, CTweenSys_SetupResources,
    "thiscall(ptr[0x700]:bytes, ptr[0x10]:{0:u32{=0x6e612e61,0x6e612e62}, 4:u32{=0x6d}}, "
    "ptr[0x10]:{0:u32{=0x00005c41,0x005c4241}}, "
    "ptr[0x20]:{4:u32{=0x00a80000}, 8:ptr[0x10]:com=IDirect3DDevice8}, "
    "i32{=0,1}, i32{=0,1}, i32{=0,1}, i32{=0,1}, i32{=0,1}, i32, i32{=0,1,5,0x80}) -> i32; "
    "gfields={0x00a05c28:u32{=0}, 0x00a05c30:u32{=0}, 0x00a05c38:u32{=0}, 0x00b1d3dc:u32{=0}, "
    "0x007ad894:u32[0..16], 0x007ad827:u8{=0,1,2,3,4}, 0x007c2ea9:u8, "
    "0x00a539bc:ptr[0x650]:{0x183:u8{=0,1}, 0x188:ptr[0x40]:{0x38:ptr[0x400]:f32}}, "
    "0x00a80004:ptr[0x10]:{8:ptr[0x10]:com=IDirect3DDevice8}, 0x00a80008:u32{=1}, "
    "0x00a80024:ptr[0x4c]:{0:u32{=1,2}, 4:u32{=0x00a80353}}, 0x00a80030:u32{=0xffffffff}, 0x00a8003c:u32{=1}, "
    "0x00a80b80:u32{=2}, 0x00a80b84:u32{=2}, 0x00a80b90:ptr[0x18]:{8:u32{=0,1}}@heap, "
    "0x00a80b94:ptr[0x18]:{8:u32{=0,1}, 0x14:u32{=0,1}}@heap, 0x00a80b98:u32{=0xffffffff}, "
    "0x00a80b9c:u32{=0xffffffff}}; "
    "files={*.anm:buf[4]:{0:u8{=0x30,0x31}, 1:u8{=0x20}, 2:u8{=0x30}, 3:u8{=0x20}}, "
    "AnimSetup*.set!:buf[0x40]:{0*0x20/2:u8{=0x30}, 1*0x20/2:u8{=0x20}, 2:u8{=0x30,0x30,0x30,0x31}}, "
    "*!:buf[8]:{0:u32{=0xfffe0101}, 4:u32{=0x0000ffff}}}; "
    "comfail=off:IDirect3DIndexBuffer8::Lock")
