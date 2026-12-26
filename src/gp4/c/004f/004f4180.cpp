#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004f4180 {
    uint8_t Unknown000[0x17c];
    int32_t ScriptCount17c;
    uint8_t Unknown180[0x4c8];
    const uint8_t** ScriptTable648;
};

struct ParseFrame_004f4180 {
    int32_t CurrentRecord;
    int32_t MessageCount;
    int32_t File;
    int32_t StageCount;
    int32_t EventTreeIndex;
    int32_t StageIndex;
    int32_t Self;
    int32_t EventValue;
    char Label[40];
    char Script[80];
};
#pragma pack(pop)

typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void*, uint32_t, uint32_t);
typedef void(__stdcall* OutputDebugStringA_t)(const char*);

static inline int32_t CompareStrings_004f4180(const uint8_t* a, const uint8_t* b) {
    for (;;) {
        const uint8_t ca = *a;
        const uint8_t cb = *b;
        if (ca != cb) {
            return ca < cb ? -1 : 1;
        }
        if (ca == 0) {
            return 0;
        }
        a++;
        b++;
    }
}

static inline void ScanLabelInt_004f4180(int32_t file, char* label, int32_t* value) {
    gp4::cdecl_<0x005dd16e, int32_t>(file, GP4_ARRAY(const char, 0x00642988), label, value);
}

// Parser for one event-script file: stage records are stored in the event-tree slot selected by
// EVENT_TREE_INDEX, each with its script-table index and parallel event-type/event-data arrays.
// FUNCTION: GP4 0x004f4180
int32_t __fastcall FUN_004f4180(Unknown_004f4180* self, void* /*edx*/, const char* fileName) {
    ParseFrame_004f4180 frame;
    const GetProcessHeap_t getProcessHeap = GP4_IAT(GetProcessHeap_t, 0x5f02a4);
    const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x5f02a8);
    const OutputDebugStringA_t outputDebugString = GP4_IAT(OutputDebugStringA_t, 0x5f0290);

    frame.Self = reinterpret_cast<int32_t>(self);
    const int32_t identity = gp4::stdcall_<0x0046b070, int32_t>(reinterpret_cast<int32_t>(fileName));
    frame.File = gp4::stdcall_<0x0046b1a0, int32_t>(identity, reinterpret_cast<int32_t>(GP4_ARRAY(const char, 0x00642dd0)));
    if (frame.File == 0) {
        return static_cast<int32_t>(0x80004005);
    }

    ScanLabelInt_004f4180(frame.File, frame.Label, &frame.EventTreeIndex);
    if (CompareStrings_004f4180(reinterpret_cast<const uint8_t*>(frame.Label), GP4_ARRAY(const uint8_t, 0x006660a8)) != 0) {
        outputDebugString(GP4_ARRAY(const char, 0x00666248));
        outputDebugString(GP4_ARRAY(const char, 0x00666208));
        outputDebugString(fileName);
        outputDebugString(GP4_ARRAY(const char, 0x0063e31c));
        gp4::stdcall_<0x0046b280, int32_t>(frame.File);
        return static_cast<int32_t>(0x80004005);
    }

    ScanLabelInt_004f4180(frame.File, frame.Label, &frame.StageCount);
    if (CompareStrings_004f4180(reinterpret_cast<const uint8_t*>(frame.Label), GP4_ARRAY(const uint8_t, 0x006660d0)) != 0) {
        outputDebugString(GP4_ARRAY(const char, 0x00666210));
        outputDebugString(GP4_ARRAY(const char, 0x00666208));
        outputDebugString(fileName);
        outputDebugString(GP4_ARRAY(const char, 0x0063e31c));
        gp4::stdcall_<0x0046b280, int32_t>(frame.File);
        return static_cast<int32_t>(0x80004005);
    }

    GP4_ARRAY(int32_t, 0x00a9ec60)[frame.EventTreeIndex * 2] = frame.StageCount;
    if (frame.StageCount == 0) {
        int32_t* records = static_cast<int32_t*>(heapAlloc(getProcessHeap(), 0, 0x10));
        GP4_ARRAY(int32_t, 0x00a9ec64)[frame.EventTreeIndex * 2] = reinterpret_cast<int32_t>(records);
        records[0] = 0;
        gp4::stdcall_<0x0046b280, int32_t>(frame.File);
        return 0;
    }

    uint8_t* allocation = static_cast<uint8_t*>(heapAlloc(getProcessHeap(), 0, static_cast<uint32_t>(frame.StageCount) << 4));
    frame.StageIndex = 0;
    GP4_ARRAY(int32_t, 0x00a9ec64)[frame.EventTreeIndex * 2] = reinterpret_cast<int32_t>(allocation);
    if (frame.StageCount <= 0) {
        gp4::stdcall_<0x0046b280, int32_t>(frame.File);
        return 0;
    }

    frame.CurrentRecord = reinterpret_cast<int32_t>(allocation) + 8;
    while (true) {
        ScanLabelInt_004f4180(frame.File, frame.Label, &frame.MessageCount);
        if (CompareStrings_004f4180(reinterpret_cast<const uint8_t*>(frame.Label), GP4_ARRAY(const uint8_t, 0x006660f8)) != 0) {
            outputDebugString(GP4_ARRAY(const char, 0x006661b8));
            outputDebugString(fileName);
            outputDebugString(GP4_ARRAY(const char, 0x0063e31c));
            gp4::stdcall_<0x0046b280, int32_t>(frame.File);
            return static_cast<int32_t>(0x80004005);
        }

        gp4::cdecl_<0x005dd16e, int32_t>(frame.File, GP4_ARRAY(const char, 0x00642990), frame.Label, frame.Script);
        if (CompareStrings_004f4180(reinterpret_cast<const uint8_t*>(frame.Label), GP4_ARRAY(const uint8_t, 0x00666120)) != 0) {
            outputDebugString(GP4_ARRAY(const char, 0x0066617c));
            outputDebugString(fileName);
            outputDebugString(GP4_ARRAY(const char, 0x0063e31c));
            gp4::stdcall_<0x0046b280, int32_t>(frame.File);
            return static_cast<int32_t>(0x80004005);
        }

        int32_t scriptIndex;
        if (CompareStrings_004f4180(reinterpret_cast<const uint8_t*>(frame.Script), GP4_ARRAY(const uint8_t, 0x006661fc)) == 0) {
            scriptIndex = -1;
        }
        else {
            scriptIndex = gp4::stdcall_<0x004fb960, int32_t>(self->ScriptTable648, self->ScriptCount17c, frame.Script);
        }

        int32_t* record = reinterpret_cast<int32_t*>(frame.CurrentRecord);
        record[-2] = frame.MessageCount;
        record[-1] = scriptIndex;
        if (frame.MessageCount == 0) {
            record[0] = 0;
            record[1] = 0;
        }
        else {
            record[0] = reinterpret_cast<int32_t>(heapAlloc(getProcessHeap(), 0, static_cast<uint32_t>(frame.MessageCount) * 4));
            record[1] = reinterpret_cast<int32_t>(heapAlloc(getProcessHeap(), 0, static_cast<uint32_t>(frame.MessageCount) * 4));
        }

        for (int32_t message = 0; message < frame.MessageCount; message++) {
            int32_t* eventTypes = reinterpret_cast<int32_t*>(record[0]);
            eventTypes[message] = -1;
            ScanLabelInt_004f4180(frame.File, frame.Label, &frame.EventValue);

            for (int32_t type = 0; type < 80; type++) {
                const uint8_t* typeName = GP4_ARRAY(const uint8_t, 0x00665748) + type * 0x1e;
                if (CompareStrings_004f4180(reinterpret_cast<const uint8_t*>(frame.Label), typeName) == 0) {
                    eventTypes[message] = type;
                }
            }

            if (eventTypes[message] == -1) {
                outputDebugString(GP4_ARRAY(const char, 0x00666150));
                outputDebugString(frame.Label);
                outputDebugString(GP4_ARRAY(const char, 0x00666148));
                outputDebugString(fileName);
                outputDebugString(GP4_ARRAY(const char, 0x0063e31c));
                gp4::stdcall_<0x0046b280, int32_t>(frame.File);
                return static_cast<int32_t>(0x80004005);
            }
            reinterpret_cast<int32_t*>(record[1])[message] = frame.EventValue;
        }

        frame.StageIndex++;
        frame.CurrentRecord += 0x10;
        if (frame.StageIndex >= frame.StageCount) {
            break;
        }
    }

    gp4::stdcall_<0x0046b280, int32_t>(frame.File);
    return 0;
}
GP4_IMPL(0x004f4180, FUN_004f4180,
         "thiscall(ptr[0x700]:{0x17c:i32[0..4], 0x648:ptr[0x40]:{0*4/4:ptr[0x10]:u8{0x41,0x42,0,0}}}, ptr[0x100]:{0:u8{=0x78}}) -> i32; gfields={0x00a05c28:u32{=1}, 0x00a05c30:u32{=0}, 0x00a05c2c:u32{=0}, 0x00a05c3c:u32{=0}, 0x00a03a1c:u32{=1}, 0x00a03a18:u32{=0x009edd80}, 0x00a03a20:ptr[0x88]:{0:u8{=0x78}, 0x80:u32{=0xffffffff}}, 0x009edd80:u32{=0x00a9ec60}, 0x009edd84:u32{=0x63}, 0x009edd88:u32{=0x00a9ec60}, 0x009edd8c:u32{=0x11}, 0x009edd90:u32{=0xffffffff}, 0x009edd94:u32{=0}, 0x009edd98:u32{=0x63}, 0x009edd9c:u32{=0}, 0x00a9ec60:u32{=0x4e455645,0}, 0x00a9ec64:u32{=0x52545f54}, 0x00a9ec68:u32{=0x495f4545}, 0x00a9ec6c:u32{=0x5845444e}, 0x00a9ec70:u32{=0x4e0a3020}, 0x00a9ec74:u32{=0x45424d55,0}, 0x00a9ec78:u32{=0x464f5f52}, 0x00a9ec7c:u32{=0x4154535f}, 0x00a9ec80:u32{=0x20534547}, 0x00a9ec84:u32{=0x554e0a30,0x554e0a31,0x554e0a32}, 0x00a9ec88:u32{=0x5245424d}, 0x00a9ec8c:u32{=0x5f464f5f}, 0x00a9ec90:u32{=0x47415453}, 0x00a9ec94:u32{=0x454d5f45}, 0x00a9ec98:u32{=0x47415353}, 0x00a9ec9c:u32{=0x31205345}, 0x00a9eca0:u32{=0x4154530a}, 0x00a9eca4:u32{=0x535f4547}, 0x00a9eca8:u32{=0x50495243}, 0x00a9ecac:u32{=0x4f4e2054}, 0x00a9ecb0:u32{=0x5243535f}, 0x00a9ecb4:u32{=0x0a545049}, 0x00a9ecb8:u32{=0x535f5645}, 0x00a9ecbc:u32{=0x50555445}, 0x00a9ecc0:u32{=0x4e0a3020}, 0x00a9ecc4:u32{=0x45424d55}, 0x00a9ecc8:u32{=0x464f5f52}, 0x00a9eccc:u32{=0x4154535f}, 0x00a9ecd0:u32{=0x4d5f4547}, 0x00a9ecd4:u32{=0x41535345}, 0x00a9ecd8:u32{=0x20534547}, 0x00a9ecdc:u32{=0x54530a30}, 0x00a9ece0:u32{=0x5f454741}, 0x00a9ece4:u32{=0x49524353}, 0x00a9ece8:u32{=0x58205450}, 0x00a9ecec:u32{=0x0000000a}}")
