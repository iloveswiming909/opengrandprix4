#include <gp4/gp4.h>

typedef void* (__stdcall* GetProcessHeap_t)();
typedef void* (__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);

#pragma pack(push, 1)
struct AudioEvent_004e47f0 {            // one line of the file
    int32_t Value;                      // the number in front of the names
    int32_t MainId;                     // index in the "AudioIDMain_..." names
    int32_t SubId;                      // index in the "AudioIDSub_..." names
    int32_t Status;                     // index in the "AudioStatus_..." names
};
struct AudioEventLists_004e47f0 {
    uint8_t Unknown00[4];
    int32_t* Counts;                    // per list
    AudioEvent_004e47f0** Events;       // per list
};
#pragma pack(pop)

#define DAT_00642998 GP4_ARRAY(const char, 0x00642998)      // "%d"
#define DAT_0063e910 GP4_ARRAY(const char, 0x0063e910)      // "%s"
#define DAT_00642dd0 GP4_ARRAY(const char, 0x00642dd0)      // the open mode
#define DAT_00662f28 GP4_GLOBAL(int32_t, 0x00662f28)        // number of main ids
#define DAT_00662f2c GP4_GLOBAL(int32_t, 0x00662f2c)        // number of sub ids
#define DAT_00662f30 GP4_GLOBAL(int32_t, 0x00662f30)        // number of statuses
#define DAT_00662f38 GP4_ARRAY(const char, 0x00662f38)      // names, 0x3c bytes each
#define DAT_006633b0 GP4_ARRAY(const char, 0x006633b0)      // names, 0x2d bytes each
#define DAT_00663980 GP4_ARRAY(const char, 0x00663980)      // names, 0x28 bytes each

static const int32_t kFail = (int32_t)0x80004005;   // E_FAIL

static int32_t OpenFile(const char* path) {
    return gp4::stdcall_<0x0046b1a0, int32_t>(gp4::stdcall_<0x0046b070, int32_t>(path), DAT_00642dd0);
}

static void CloseFile(int32_t file) {
    gp4::stdcall_<0x0046b280, int32_t>(file);
}

static void Scan(int32_t file, const char* format, void* out) {
    gp4::cdecl_<0x005dd16e, int32_t>(file, format, out);     // fscanf
}

static bool StringsEqual(const char* a, const char* b) {
    while (*a == *b) {
        if (*a == '\0') {
            return true;
        }
        a++;
        b++;
    }
    return false;
}

// Index of `name` in a table of fixed-size strings, or -1.
static int32_t FindName(const char* name, const char* table, int32_t stride, int32_t count) {
    for (int32_t i = 0; i < count; i++) {
        if (StringsEqual(name, table + i * stride)) {
            return i;
        }
    }
    return -1;
}

// Reads one list of audio events from a text file: a count, then per event a number and the names of its main
// id, sub id and status. Returns 0, or E_FAIL when the file does not open or holds an unknown name (the list
// then keeps its full count).
// FUNCTION: GP4 0x004e47f0
int32_t __fastcall FUN_004e47f0(AudioEventLists_004e47f0* self, void* /*edx*/, const char* path, int32_t list) {
    int32_t count = 0;
    const int32_t file = OpenFile(path);
    if (file == 0) {
        return kFail;
    }
    Scan(file, DAT_00642998, &count);
    self->Counts[list] = count;
    self->Events[list] = (AudioEvent_004e47f0*)GP4_IAT(HeapAlloc_t, 0x005f02a8)(
        GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, count * sizeof(AudioEvent_004e47f0));

    int32_t value;
    char name[256];
    for (int32_t i = 0; i < count; i++) {
        Scan(file, DAT_00642998, &value);
        Scan(file, DAT_0063e910, name);
        const int32_t mainId = FindName(name, DAT_00662f38, 0x3c, DAT_00662f28);
        Scan(file, DAT_0063e910, name);
        const int32_t subId = FindName(name, DAT_006633b0, 0x2d, DAT_00662f2c);
        Scan(file, DAT_0063e910, name);
        const int32_t status = FindName(name, DAT_00663980, 0x28, DAT_00662f30);
        if (mainId == -1 || subId == -1 || status == -1) {
            CloseFile(file);
            return kFail;
        }
        self->Events[list][i].Value = value;
        self->Events[list][i].MainId = mainId;
        self->Events[list][i].SubId = subId;
        self->Events[list][i].Status = status;
    }
    CloseFile(file);
    return 0;
}
// The second and third entry of each name table are test names (Maa, Mb; Saa, Sb; Taa, Tb), the first is the
// game's own.
GP4_IMPL(0x004e47f0, FUN_004e47f0,
    "thiscall(ptr[0x10]:{*bytes, 4:ptr[0x10]:bytes, 8:ptr[0x10]:bytes}, "
    "ptr[0x10]:{0:u8[0x61..0x7a], 1:u8[0x61..0x7a], 2:u8{=0,0x61}}, i32[0..3]) -> i32; "
    "gfields={0x00662f28:i32{=3,3,3,3,3,2,0}, 0x00662f2c:i32{=3,3,3,3,3,2,0}, 0x00662f30:i32{=3,3,3,3,3,2,0}, "
    "0x00662f74:u32{=0x0061614d}, 0x00662fb0:u32{=0x0000624d}, "
    "0x006633dd:u32{=0x00616153}, 0x0066340a:u32{=0x00006253}, "
    "0x006639a8:u32{=0x00616154}, 0x006639d0:u32{=0x00006254}, "
    "0x00a05c28:u32{=0}, 0x00a05c30:u32{=0,1}, 0x00a05c38:u32{=0}}; "
    "files={*:text[1..1]{0|1~#~Maa~Saa~Taa|2~#~Mb~Sb~Tb~#~AudioIDMain_None~AudioIDSub_None~AudioStatus_None|"
    "3~#~AudioIDMain_None~Sb~Taa~-#~Mb~Saa~AudioStatus_None~#~Maa~AudioIDSub_None~Tb|"
    "2~#~Maa~Saa~Tb~#~Mc~Sb~Tb|1~#~Mb~Sc~Tb|1~#~Mb~Sb~Tc|2~#~Mb~Sb~Tb~#~Maa|1~#~Mbb~Saa~Taa|1~#~M~Saa~Taa}}; "
    "cases=300")
