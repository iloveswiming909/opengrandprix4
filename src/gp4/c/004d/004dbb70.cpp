#include <gp4/gp4.h>

typedef void* (__stdcall *GetProcessHeap_t)();
typedef void* (__stdcall *HeapAlloc_t)(void* heap, uint32_t flags, uint32_t size);
typedef void (__stdcall *OutputDebugStringA_t)(const char* text);

#define FMT_TOKEN       GP4_ARRAY(const char, 0x0063e910)  // "%s"
#define FMT_INT         GP4_ARRAY(const char, 0x00642998)  // "%d"
#define FMT_SCENE       GP4_ARRAY(const char, 0x00642988)  // "%s %d"
#define FMT_STEP        GP4_ARRAY(const char, 0x00661908)  // "%s %d %d"
#define FMT_ITEM        GP4_ARRAY(const char, 0x00661900)  // "%d %s"
#define S_BAD_TOKEN     GP4_ARRAY(const char, 0x006618b0)  // "Failed on token: %s\n"
#define S_UNHANDLED     GP4_ARRAY(const char, 0x006618c8)  // "Unhandled effect ID - %s\n"
#define S_BAD_EFFECT    GP4_ARRAY(const char, 0x006618e4)  // "Failed on effect token: %s\n"
#define S_BAD_STEP      GP4_ARRAY(const char, 0x00661914)  // "Failed on scene stage ID: %s\n"
#define S_BAD_SCENE     GP4_ARRAY(const char, 0x00661934)  // "Failed on scene script ID: %s\n"

// Keyword tables of the script language: fixed 0x1e-byte entries, compared case-sensitively.
typedef char Keyword[0x1e];
#define SceneKeywords   GP4_ARRAY(const Keyword, 0x00660a58)  // "SCENE", "SCENESCRIPT", "STAGE"
#define EffectKeywords  GP4_ARRAY(const Keyword, 0x00660ab8)  // "NEW_FRONT_JACKING_HEIGHT", ...
#define ItemKeywords    GP4_ARRAY(const Keyword, 0x00660c7c)  // "EVENT", "EFFECT"
#define StageKeywords   GP4_ARRAY(const Keyword, 0x00660cb8)  // "ss_setup", ...
#define EventKeywords   GP4_ARRAY(const Keyword, 0x00665748)  // "EV_SETUP", ...

#pragma pack(push, 1)
struct SceneStepItem {
    int32_t Time;
    int32_t Kind;    // 0: event, 1: effect
    int32_t Id;      // index in the event or the effect keyword table
    int32_t Value;
    uint8_t Unknown10[8];
};
struct SceneStep {
    char Name[0x20];
    int32_t StageId;  // index of Name in the stage keyword table, -1 if it is not there
    int32_t Duration;
    int32_t ItemCount;
    SceneStepItem* Items;
};
struct SceneRecord {
    char Name[0x20];
    int32_t StepCount;
    SceneStep* Steps;
    int32_t* StageIds;
};
struct SceneScript {
    uint8_t Unknown00[0x30];
    SceneRecord* Scenes;
};
#pragma pack(pop)

static int FindKeyword(const char* token, const Keyword* table, int count) {
    for (int i = 0; i < count; i++) {
        const char* a = token;
        const char* b = table[i];
        while (*a == *b) {
            if (*a == 0) return i;
            a++;
            b++;
        }
    }
    return -1;
}

static void LogToken(const char* format, const char* token) {
    char text[80];
    gp4::cdecl_<0x005db088, int>(text, format, token);
    GP4_IAT(OutputDebugStringA_t, 0x005f0290)(text);
}

static void* Alloc(uint32_t size) {
    return GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, size);
}

// Reads one scene of a .ssc script: its name and steps, and for each step its timed events and
// effects. 0x80004005 (E_FAIL) on a word that is not in the keyword table expected there.
// FUNCTION: GP4 0x004dbb70
int __fastcall SceneScript_ReadScene(SceneScript* self, void* /*edx*/, void* file, int sceneIndex) {
    const int fail = static_cast<int>(0x80004005);
    char token[32];
    char effect[32];
    char event[32];
    char kind[32];

    gp4::cdecl_<0x005dd16e, int>(file, FMT_TOKEN, token);
    if (FindKeyword(token, SceneKeywords, 3) != 1) {
        LogToken(S_BAD_SCENE, token);
        return fail;
    }

    SceneRecord* scene = &self->Scenes[sceneIndex];
    gp4::cdecl_<0x005dd16e, int>(file, FMT_SCENE, scene->Name, &scene->StepCount);
    scene->Steps = static_cast<SceneStep*>(Alloc(scene->StepCount * sizeof(SceneStep)));
    scene->StageIds = static_cast<int32_t*>(Alloc(scene->StepCount * sizeof(int32_t)));

    for (int s = 0; s < scene->StepCount; s++) {
        gp4::cdecl_<0x005dd16e, int>(file, FMT_TOKEN, token);
        if (FindKeyword(token, SceneKeywords, 3) != 2) {
            LogToken(S_BAD_STEP, token);
            return fail;
        }

        SceneStep* step = &scene->Steps[s];
        gp4::cdecl_<0x005dd16e, int>(file, FMT_STEP, step->Name, &step->ItemCount, &step->Duration);
        step->Items = static_cast<SceneStepItem*>(Alloc(step->ItemCount * sizeof(SceneStepItem)));
        step->StageId = FindKeyword(step->Name, StageKeywords, 81);
        scene->StageIds[s] = step->StageId;

        for (int i = 0; i < step->ItemCount; i++) {
            SceneStepItem* item = &step->Items[i];
            gp4::cdecl_<0x005dd16e, int>(file, FMT_ITEM, &item->Time, kind);
            // the second item of the third step of scene 2 gets time 0, whatever the file says
            if (sceneIndex == 2 && s == 2 && i == 1) {
                self->Scenes[2].Steps[2].Items[1].Time = 0;
            }

            item->Kind = FindKeyword(kind, ItemKeywords, 2);
            if (item->Kind == -1) return fail;

            if (item->Kind == 0) {
                gp4::cdecl_<0x005dd16e, int>(file, FMT_TOKEN, event);
                const int id = FindKeyword(event, EventKeywords, 80);
                if (id == -1) {
                    LogToken(S_BAD_TOKEN, event);
                    return fail;
                }
                item->Id = id;
            } else if (item->Kind == 1) {
                gp4::cdecl_<0x005dd16e, int>(file, FMT_TOKEN, effect);
                const int id = FindKeyword(effect, EffectKeywords, 15);
                if (id == -1) {
                    LogToken(S_BAD_EFFECT, effect);
                    return fail;
                }
                switch (id) {
                case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
                    gp4::cdecl_<0x005dd16e, int>(file, FMT_INT, &item->Value);
                    item->Id = id;
                    break;
                case 8: case 9: case 10: case 11: case 12: case 13: case 14:
                    item->Value = 0;
                    item->Id = id;
                    break;
                default:
                    LogToken(S_UNHANDLED, effect);
                    break;
                }
            }
        }
    }
    return 0;
}

// The FILE of the test cases reads from memory. Its text is one three-step script, four characters
// per dword; the alternatives of a dword turn it into the broken scripts:
//   SCENESCRIPT a 3
//   STAGE ss_setup 2 5     7 EVENT EV_SETUP    12 EFFECT NEW_FRONT_JACKING_HEIGHT 42
//   STAGE what 1 8         3 EFFECT CARNOSE 77
//   STAGE ss_setup 3 6     5 EFFECT FINISHED_ANY_JACKING_UP 88 EVENT EV_SETUPCHEQFLAGMAN   99 EVENT EV_PUSHERSINPLACE
#define SCRIPT_TEXT \
    "{0:u32{=0x4e454353,0x4e454353,0x4e454353,0x4e454353,0x4e454353,0x4e454353,0x4e454353,0x4e454358}," \
    "4:u32{=0x52435345,0x52435345,0x52435345,0x52435345,0x52435345,0x52435345,0x52435345,0x20202045}," \
    "8:u32{=0x20545049}," \
    "0xc:u32{=0x20202020}," \
    "0x10:u32{=0x20332061,0x20332061,0x20332061,0x20332061,0x20312061,0x20302061}," \
    "0x14:u32{=0x47415453,0x47415453,0x47415453,0x47415453,0x47415453,0x47415453,0x4e454353,0x47415458}," \
    "0x18:u32{=0x20202045}," \
    "0x1c:u32{=0x20202020}," \
    "0x20:u32{=0x20202020}," \
    "0x24:u32{=0x735f7373,0x735f7373,0x735f7378}," \
    "0x28:u32{=0x70757465}," \
    "0x2c:u32{=0x35203220,0x39203220,0x35203220,0x39203220,0x35203220,0x35203120,0x35203020}," \
    "0x30:u32{=0x20203720,0x2037332d}," \
    "0x34:u32{=0x4e455645,0x4e455645,0x4e455645,0x4e455645,0x4e455645,0x4e455645,0x4e455645,0x4e455658}," \
    "0x38:u32{=0x20202054}," \
    "0x3c:u32{=0x535f5645,0x535f5645,0x535f5645,0x535f5645,0x535f5645,0x535f5645,0x535f5645,0x585f5645}," \
    "0x40:u32{=0x50555445}," \
    "0x44:u32{=0x20323120}," \
    "0x48:u32{=0x45464645}," \
    "0x4c:u32{=0x20205443}," \
    "0x50:u32{=0x5f57454e,0x5f57454e,0x5f57454e,0x5f57454e,0x5f57454e,0x5f57454e,0x5f57454e,0x5f58454e}," \
    "0x54:u32{=0x4e4f5246},0x58:u32{=0x414a5f54},0x5c:u32{=0x4e494b43},0x60:u32{=0x45485f47},0x64:u32{=0x54484749}," \
    "0x68:u32{=0x20323420,0x20392d20}," \
    "0x6c:u32{=0x200a0d20}," \
    "0x70:u32{=0x47415453},0x74:u32{=0x20202045},0x78:u32{=0x20202020},0x7c:u32{=0x20202020}," \
    "0x80:u32{=0x74616877}," \
    "0x84:u32{=0x38203120}," \
    "0x88:u32{=0x20203320}," \
    "0x8c:u32{=0x45464645},0x90:u32{=0x20205443}," \
    "0x94:u32{=0x4e524143},0x98:u32{=0x2045534f}," \
    "0x9c:u32{=0x0a203737,0x0a203837}," \
    "0xa0:u32{=0x47415453},0xa4:u32{=0x20202045},0xa8:u32{=0x20202020},0xac:u32{=0x20202020}," \
    "0xb0:u32{=0x735f7373},0xb4:u32{=0x70757465}," \
    "0xb8:u32{=0x36203320,0x36203320,0x36203320,0x36203120}," \
    "0xbc:u32{=0x20203520}," \
    "0xc0:u32{=0x45464645},0xc4:u32{=0x20205443}," \
    "0xc8:u32{=0x494e4946},0xcc:u32{=0x44454853},0xd0:u32{=0x594e415f},0xd4:u32{=0x43414a5f},0xd8:u32{=0x474e494b},0xdc:u32{=0x2050555f}," \
    "0xe0:u32{=0x20383820}," \
    "0xe4:u32{=0x4e455645},0xe8:u32{=0x20202054}," \
    "0xec:u32{=0x535f5645},0xf0:u32{=0x50555445},0xf4:u32{=0x51454843},0xf8:u32{=0x47414c46},0xfc:u32{=0x204e414d}," \
    "0x100:u32{=0x20393920}," \
    "0x104:u32{=0x4e455645},0x108:u32{=0x20202054}," \
    "0x10c:u32{=0x505f5645},0x110:u32{=0x45485355},0x114:u32{=0x4e495352},0x118:u32{=0x43414c50},0x11c:u32{=0x20202045}," \
    "0x120:u32{=0x200a0d20}}"
GP4_IMPL(0x004dbb70, SceneScript_ReadScene,
    "thiscall(ptr[0x40]:{0x30:ptr[0x84]:bytes}, "
    "ptr[0x60]:{0:ptr[0x400]:" SCRIPT_TEXT ",4:u32{=0x400},8:ptr[0x400]:zero,0xc:u32{=9},0x10:u32{=0xffffffff},0x18:u32{=0x1000}}, "
    "i32[0..2]) -> i32")
