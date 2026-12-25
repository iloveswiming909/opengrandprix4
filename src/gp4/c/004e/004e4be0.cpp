#include <gp4/gp4.h>

#pragma pack(push, 1)
struct SourceEntry {
    int32_t key;
    int32_t value0;
    int32_t value1;
    int32_t value2;
};
struct QueuedItem {
    int32_t value0;       // +0x00
    int32_t value1;       // +0x04
    int32_t arg7;         // +0x08
    int32_t arg8;         // +0x0c
    int32_t arg9;         // +0x10
    int32_t value2;       // +0x14
    int32_t arg5;         // +0x18
    int32_t crewValue;    // +0x1c
    uint8_t arg6;         // +0x20
    uint8_t pad21[3];
};
struct Unknown_004e4be0 {
    uint8_t pad00[4];
    int32_t* counts;          // +0x04
    SourceEntry** tables;     // +0x08
    void* queue;              // +0x0c
};
#pragma pack(pop)

typedef void* (__stdcall *GetProcessHeap_t)();
typedef void* (__stdcall *HeapAlloc_t)(void*, uint32_t, uint32_t);

static __forceinline QueuedItem* NewItem() {
    QueuedItem* mem = (QueuedItem*)GP4_IAT(HeapAlloc_t, 0x005f02a8)(
        GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, 0x24);
    QueuedItem* item = 0;
    if (mem != 0) {
        mem->value0 = 0;
        mem->value1 = 0;
        mem->arg7 = 0;
        mem->arg8 = 0;
        mem->arg9 = 0;
        mem->value2 = 0;
        mem->arg6 = 0;
        mem->arg5 = -1;
        mem->crewValue = -1;
        item = mem;
    }
    return item;
}

static __forceinline int32_t CrewValue(int32_t arg5) {
    int32_t crew = arg5 / GP4_GLOBAL(int32_t, 0x00aa1b30);
    if (crew < GP4_GLOBAL(int32_t, 0x00aa1b20)) {
        uint8_t* records = *(uint8_t**)(GP4_GLOBAL(uint8_t*, 0x00a539c0) + 0x44);
        return *(int32_t*)(records + crew * 0x88 + 0x28);
    }
    return 0;
}

// FUNCTION: GP4 0x004e4be0
int __fastcall FUN_004e4be0(Unknown_004e4be0* self, void* /*edx*/, int32_t minKey, int32_t indexA,
                            int32_t maxKey, int32_t indexB, int32_t arg5, uint8_t arg6,
                            int32_t arg7, int32_t arg8, int32_t arg9) {
    if (indexA >= 1000) {
        indexA -= 750;
    }
    if (indexB >= 1000) {
        indexB -= 750;
    }
    if (self->tables[indexA] != 0) {
        for (int32_t i = 0; i < self->counts[indexA]; i++) {
            if (self->tables[indexA][i].key >= minKey) {
                QueuedItem* item = NewItem();
                item->value0 = self->tables[indexA][i].value0;
                item->value1 = self->tables[indexA][i].value1;
                item->value2 = self->tables[indexA][i].value2;
                item->arg6 = arg6;
                item->arg7 = arg7;
                item->arg8 = arg8;
                item->arg5 = arg5;
                item->arg9 = arg9;
                item->crewValue = CrewValue(arg5);
                gp4::thiscall_<0x004e4550, int>(self->queue, item);
            }
        }
    }
    if (self->tables[indexB] != 0) {
        for (int32_t j = 0; j < self->counts[indexB]; j++) {
            if (maxKey <= self->tables[indexB][j].key) {
                break;
            }
            QueuedItem* item = NewItem();
            item->value0 = self->tables[indexB][j].value0;
            item->value1 = self->tables[indexB][j].value1;
            item->value2 = self->tables[indexB][j].value2;
            item->arg6 = arg6;
            item->arg7 = arg7;
            item->arg8 = arg8;
            item->arg9 = arg9;
            item->arg5 = arg5;
            item->crewValue = CrewValue(arg5);
            gp4::thiscall_<0x004e4550, int>(self->queue, item);
        }
    }
    return 0;
}
GP4_IMPL(0x004e4be0, FUN_004e4be0,
         "thiscall(ptr[0x20]:{4:ptr[0x400]:{0:i32[0..3], 4:i32[0..3], 0x3e8:i32[0..3], 0x3ec:i32[0..3]}, "
         "8:ptr[0x400]:{0:nptr[0x40]:{*bytes, 0:i32[0..6], 0x10:i32[0..6], 0x20:i32[0..6]}, "
         "4:nptr[0x40]:{*bytes, 0:i32[0..6], 0x10:i32[0..6], 0x20:i32[0..6]}, "
         "0x3e8:nptr[0x40]:{*bytes, 0:i32[0..6], 0x10:i32[0..6], 0x20:i32[0..6]}, "
         "0x3ec:nptr[0x40]:{*bytes, 0:i32[0..6], 0x10:i32[0..6], 0x20:i32[0..6]}}, "
         "0xc:ptr[0x20]:{4:ptr[0x100]:bytes, 8:i32[0..40], 0xc:i32[0..40]}}, "
         "i32[0..6], u32{=0,1,0x3e8,0x3e9}, i32[0..6], u32{=0,1,0x3e8,0x3e9}, i32[0..11], i32, i32, i32, i32) -> i32; "
         "gfields={0x00aa1b30:u32{=1,2,3}, 0x00aa1b20:u32[0..4], 0x00a539c0:ptr[0x48]:{0x44:ptr[0x700]:bytes}}")
