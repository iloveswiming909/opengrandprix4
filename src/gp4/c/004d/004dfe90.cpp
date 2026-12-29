#include <gp4/gp4.h>

typedef void* (__stdcall* GetProcessHeap_t)(void);
typedef void* (__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t size);
typedef void (__stdcall* OutputDebugStringA_t)(const char* text);

#pragma pack(push, 1)
struct ScriptItem_004dfe90 {            // one animation step, 0x24 bytes
    int32_t Type;                       // keyword index, 3..14
    float Value04;
    float Value08;
    float Value0c;
    float Value10;
    int32_t Name14;                     // index of the first name
    int32_t Name18;                     // index of the second name, or a plain number
    int32_t Number1c;
    int32_t Unknown20;
};
struct Script_004dfe90 {                // one script, 0x38 bytes
    int32_t MoveCount;                  // items of types 3, 4 and 10
    int32_t BlendCount;                 // items of types 5, 6 and 7
    int32_t TotalCount;
    int32_t OtherCount;                 // items of types 8, 9, 11, 13 and 14
    int32_t ItemCount;
    ScriptItem_004dfe90* Items;
    uint8_t HasStart;
    uint8_t HasLink19;
    uint8_t HasLink1a;
    uint8_t Unknown1b;
    float Start[4];
    int32_t LinkedScript;
    int32_t* Tweens;
    uint8_t Flag34;
    uint8_t Unknown35[3];
};
struct ScriptOwner_004dfe90 {
    uint8_t Unknown00[0x10];
    uint8_t Mirror;                     // scale the x values of the first MirrorCount scripts
    uint8_t Unknown11[3];
    int32_t MirrorCount;
    uint8_t Unknown18[0xc];
    int32_t ScriptCount;
    Script_004dfe90* Scripts;
};
struct ScriptNames_004dfe90 {           // *0x00a539bc
    uint8_t Unknown000[0x16c];
    int32_t PrimaryCount;
    int32_t SecondaryCount;
    uint8_t Unknown174[0x4cc];
    const char** PrimaryNames;
    const char** SecondaryNames;
    const char** ScriptNames;
};
#pragma pack(pop)

#define DAT_00a539bc GP4_GLOBAL(ScriptNames_004dfe90*, 0x00a539bc)
#define DAT_005f06b0 GP4_GLOBAL(const float, 0x005f06b0)
#define FMT(addr) ((int)GP4_ARRAY(const char, addr))

static const int kFail = (int)0x80004005;   // E_FAIL
static const int kSecondaryBase = 1000;     // indices of the second name table start here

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

static int FindName(const char** names, int count, const char* name) {
    return gp4::stdcall_<0x004fb960, int>(names, count, name);
}

static int FindPrimary(const char* name) {
    return FindName(DAT_00a539bc->PrimaryNames, DAT_00a539bc->PrimaryCount, name);
}

static int FindSecondary(const char* name) {
    return FindName(DAT_00a539bc->SecondaryNames, DAT_00a539bc->SecondaryCount, name);
}

static void ReportMissingName(int index, const char* path, const char* name) {
    char text[256];
    gp4::cdecl_<0x005db088, int>((int)text, FMT(0x00662ad8), index, (int)path, (int)name);
    GP4_IAT(OutputDebugStringA_t, 0x5f0290)(text);
}

// The primary table first, then the secondary one (its indices follow at 1000; a missing name gives 999).
static int FindInBothTables(const char* name, int index, const char* path) {
    int found = FindPrimary(name);
    if (found == -1) {
        found = FindSecondary(name);
        if (found == -1) {
            ReportMissingName(index, path, name);
        }
        found += kSecondaryBase;
    }
    return found;
}

// Reads one animation script into Scripts[index]: item count, flag, one keyword block per item (keyword table
// at 0x00662800) and count-1 tween values. Returns 0, or E_FAIL on an unknown keyword or a missing tween.
// Name: the function's own message says "LoadScript failed on script"; the table is the one
// RenderResource_ReleaseTables frees.
// FUNCTION: GP4 0x004dfe90
int __fastcall RenderResource_LoadScript(ScriptOwner_004dfe90* self, void* /*edx*/, const char* path, int index, int mode) {
    int file = gp4::stdcall_<0x0046b1a0, int>(gp4::stdcall_<0x0046b070, int>(path),
                                              GP4_ARRAY(const char, 0x00642dd0));
    if (file == 0) {
        return kFail;
    }

    const GetProcessHeap_t getProcessHeap = GP4_IAT(GetProcessHeap_t, 0x5f02a4);
    const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x5f02a8);
    const OutputDebugStringA_t outputDebugStringA = GP4_IAT(OutputDebugStringA_t, 0x5f0290);
    Script_004dfe90* script = &self->Scripts[index];

    int flag;
    gp4::cdecl_<0x005dd16e, int>(file, FMT(0x00662b44), (int)&script->ItemCount);
    gp4::cdecl_<0x005dd16e, int>(file, FMT(0x00662b44), (int)&flag);
    script->Flag34 = flag != 0;
    script->Items = (ScriptItem_004dfe90*)heapAlloc(getProcessHeap(), 0,
                                                    script->ItemCount * sizeof(ScriptItem_004dfe90));
    script->HasStart = 0;
    script->HasLink19 = 0;
    script->HasLink1a = 0;
    script->Tweens = (int32_t*)heapAlloc(getProcessHeap(), 0, script->ItemCount * sizeof(int32_t));
    script->MoveCount = 0;
    script->BlendCount = 0;
    script->OtherCount = 0;
    script->TotalCount = 0;
    for (int i = 0; i < script->ItemCount; i++) {
        int32_t* words = (int32_t*)&script->Items[i];
        for (int k = 0; k < 9; k++) {
            words[k] = 0;
        }
    }

    int itemsRead = 0;
    while (itemsRead < script->ItemCount) {
        char keyword[40];
        char name[80];
        char secondName[80];

        gp4::cdecl_<0x005dd16e, int>(file, FMT(0x0063f8d4), (int)keyword);
        int type = 0;
        const char* entry = GP4_ARRAY(const char, 0x00662800);
        while (type < 15 && !StringsEqual(keyword, entry)) {
            type++;
            entry += 0x28;
        }
        if (type >= 15) {
            gp4::stdcall_<0x0046b280, int>(file);
            return kFail;
        }

        ScriptItem_004dfe90* item = &script->Items[itemsRead];
        const bool mirrored = self->Mirror != 0 && index < self->MirrorCount;
        int32_t* counter = nullptr;
        switch (type) {
        case 0:
            script->HasStart = 1;
            gp4::cdecl_<0x005dd16e, int>(file, FMT(0x00662b18), (int)&script->Start[0], (int)&script->Start[1],
                                         (int)&script->Start[2], (int)&script->Start[3]);
            if (mirrored) {
                script->Start[0] *= DAT_005f06b0;
                script->Start[2] *= DAT_005f06b0;
            }
            break;
        case 1:
            script->HasLink19 = 1;
            gp4::cdecl_<0x005dd16e, int>(file, FMT(0x0063e910), (int)name);
            script->LinkedScript = FindName(DAT_00a539bc->ScriptNames, self->ScriptCount, name);
            break;
        case 2:
            script->HasLink1a = 1;
            gp4::cdecl_<0x005dd16e, int>(file, FMT(0x0063f8d4), (int)name);
            script->LinkedScript = FindName(DAT_00a539bc->ScriptNames, self->ScriptCount, name);
            break;
        case 3:
        case 4:
            item->Type = type;
            gp4::cdecl_<0x005dd16e, int>(file, FMT(0x00662b08), (int)&item->Value04, (int)&item->Value08,
                                         (int)&item->Value0c, (int)&item->Value10, (int)name);
            item->Name14 = FindSecondary(name);
            if (type == 4) {
                if (mode == 1) {
                    item->Value08 = 7.0f;
                } else if (mode == 2) {
                    item->Value08 = 9.5f;
                } else if (mode == 3) {
                    item->Value04 = 2.8f;
                    item->Value08 = -2.0f;
                }
            }
            if (item->Name14 == -1) {
                ReportMissingName(index, path, name);
            }
            item->Name14 /= 3;
            if (mirrored) {
                item->Value04 *= DAT_005f06b0;
                item->Value0c *= DAT_005f06b0;
            }
            counter = &script->MoveCount;
            break;
        case 5:
            item->Type = 5;
            gp4::cdecl_<0x005dd16e, int>(file, FMT(0x00662ac8), (int)&item->Value04, (int)&item->Value08,
                                         (int)name, (int)secondName, (int)&item->Number1c);
            item->Name14 = FindInBothTables(name, index, path);
            item->Name18 = FindInBothTables(secondName, index, path);
            if (mirrored) {
                item->Value04 *= DAT_005f06b0;
            }
            counter = &script->BlendCount;
            break;
        case 6:
            item->Type = 6;
            gp4::cdecl_<0x005dd16e, int>(file, FMT(0x00662abc), (int)name, (int)secondName, (int)&item->Number1c);
            item->Name14 = FindInBothTables(name, index, path);
            item->Name18 = FindInBothTables(secondName, index, path);
            counter = &script->BlendCount;
            break;
        case 7:
            // Reads two integers into the float slots and never looks the names up.
            item->Type = 7;
            gp4::cdecl_<0x005dd16e, int>(file, FMT(0x00662aac), (int)&item->Value04, (int)&item->Value08,
                                         (int)name, (int)secondName, (int)&item->Number1c);
            if (mirrored) {
                item->Value04 *= DAT_005f06b0;
            }
            counter = &script->BlendCount;
            break;
        case 8:
            item->Type = 8;
            gp4::cdecl_<0x005dd16e, int>(file, FMT(0x00662aa0), (int)name, (int)secondName, (int)&item->Number1c);
            item->Name14 = FindInBothTables(name, index, path);
            item->Name18 = FindInBothTables(secondName, index, path);
            counter = &script->OtherCount;
            break;
        case 9:
            item->Type = 9;
            gp4::cdecl_<0x005dd16e, int>(file, FMT(0x00662a98), (int)name, (int)&item->Name18);
            item->Name14 = FindInBothTables(name, index, path);
            counter = &script->OtherCount;
            break;
        case 10: {
            item->Type = 10;
            gp4::cdecl_<0x005dd16e, int>(file, FMT(0x00662b08), (int)&item->Value04, (int)&item->Value08,
                                         (int)&item->Value0c, (int)&item->Value10, (int)name);
            int found = FindPrimary(name);
            if (found == -1) {
                found = FindSecondary(name);
                if (found == -1) {
                    ReportMissingName(index, path, name);
                }
                found /= 3;
            }
            item->Name14 = found;
            if (mirrored) {
                item->Value04 *= DAT_005f06b0;
                item->Value0c *= DAT_005f06b0;
            }
            counter = &script->MoveCount;
            break;
        }
        case 11: {
            item->Type = 11;
            gp4::cdecl_<0x005dd16e, int>(file, FMT(0x0063f8d4), (int)name);
            int found = FindPrimary(name);
            if (found == -1) {
                ReportMissingName(index, path, name);
            }
            item->Name14 = found;
            counter = &script->OtherCount;
            break;
        }
        case 12:
            break;
        case 13: {
            item->Type = 13;
            gp4::cdecl_<0x005dd16e, int>(file, FMT(0x00662b08), (int)&item->Value04, (int)&item->Value08,
                                         (int)&item->Value0c, (int)&item->Value10, (int)name);
            int found = FindPrimary(name);
            if (found == -1) {
                ReportMissingName(index, path, name);
            }
            item->Name14 = found;
            if (mirrored) {
                item->Value04 *= DAT_005f06b0;
                item->Value0c *= DAT_005f06b0;
            }
            counter = &script->OtherCount;
            break;
        }
        case 14:
            item->Type = 14;
            gp4::cdecl_<0x005dd16e, int>(file, FMT(0x00662a90), (int)&item->Name18, (int)name);
            item->Name14 = FindInBothTables(name, index, path);
            counter = &script->OtherCount;
            break;
        default:
            outputDebugStringA(GP4_ARRAY(const char, 0x00662b28));
            break;
        }
        if (counter != nullptr) {
            (*counter)++;
            itemsRead++;
        }
    }

    for (int i = 0; i < script->ItemCount - 1; i++) {
        int got = gp4::cdecl_<0x005dd16e, int>(file, FMT(0x00642998), (int)&script->Tweens[i]);
        if (got == -1 || got == 0) {
            outputDebugStringA(GP4_ARRAY(const char, 0x00662a60));
            outputDebugStringA(GP4_ARRAY(const char, 0x00662a58));
            outputDebugStringA(path);
            outputDebugStringA(GP4_ARRAY(const char, 0x0063e31c));
            gp4::stdcall_<0x0046b280, int>(file);
            return kFail;
        }
    }
    script->TotalCount = script->MoveCount + script->BlendCount + script->OtherCount;
    gp4::stdcall_<0x0046b280, int>(file);
    return 0;
}
#define NAMES "ptr[0x28]:{0*10/4:ptr[4]:{0:u8[0x41..0x4a]}}"
GP4_IMPL(0x004dfe90, RenderResource_LoadScript,
    "thiscall(ptr[0x40]:{*bytes, 0x10:u8{=0,1}, 0x14:i32[0..3], 0x24:i32[0..10], 0x28:ptr[0xa8]:bytes}, "
    "ptr[0x10]:{0:u32{=0x00747761,0x00747762}}, i32[0..2], i32[0..4]) -> i32; "
    "gfields={0x00a539bc:ptr[0x650]:{0x16c:i32[0..10], 0x170:i32[0..10], 0x640:" NAMES ", 0x644:" NAMES ", 0x648:" NAMES "}, "
    "0x00a05c28:u32{=0}, 0x00a05c30:u32{=0,1}, 0x00a05c38:u32{=0}}; maxinsn=20000000; wall=2400; "
    "files={*!:anim_script}; cases=300")
