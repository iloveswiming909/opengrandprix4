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
struct Unknown_004e4aa0 {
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

// FUNCTION: GP4 0x004e4aa0
int __fastcall FUN_004e4aa0(Unknown_004e4aa0* self, void* /*edx*/, int from, int to, int index,
                            int crewSlot, uint8_t flag, int a, int b, int c) {
    int i = 0;
    if (self->tables[index] != 0) {
        if (index >= 1000) {
            index -= 750;
        }
        if (self->counts[index] > 0) {
            do {
                int key = self->tables[index][i].key;
                if (to <= key) {
                    return 0;
                }
                if (from <= key) {
                    QueuedItem* item = NewItem();
                    item->value0 = self->tables[index][i].value0;
                    item->value1 = self->tables[index][i].value1;
                    item->value2 = self->tables[index][i].value2;
                    item->arg6 = flag;
                    item->arg7 = a;
                    item->arg8 = b;
                    item->arg9 = c;
                    item->arg5 = crewSlot;
                    int crew = crewSlot / GP4_GLOBAL(int32_t, 0x00aa1b30);
                    if (crew < GP4_GLOBAL(int32_t, 0x00aa1b20)) {
                        uint8_t* crews = *(uint8_t**)(GP4_GLOBAL(uint8_t*, 0x00a539c0) + 0x44);
                        item->crewValue = *(int32_t*)(crews + 0x28 + crew * 0x88);
                    } else {
                        item->crewValue = 0;
                    }
                    gp4::thiscall_<0x004e4550, int>(self->queue, item);
                }
                ++i;
            } while (i < self->counts[index]);
        }
    }
    return 0;
}
GP4_IMPL(0x004e4aa0, FUN_004e4aa0, "thiscall(ptr[0x10]:{4:ptr[0x400]:{0:i32[0..3],4:i32[0..3],8:i32[0..3],0x3e8:i32[0..3],0x3ec:i32[0..3],0x3f0:i32[0..3]}, 8:ptr[0xfb0]:{0:nptr[0x40]:i32[0..6],4:nptr[0x40]:i32[0..6],8:nptr[0x40]:i32[0..6],0x3e8:ptr[0x40]:i32[0..6],0x3ec:ptr[0x40]:i32[0..6],0x3f0:ptr[0x40]:i32[0..6],0xfa0:nptr[0x40]:i32[0..6],0xfa4:nptr[0x40]:i32[0..6],0xfa8:nptr[0x40]:i32[0..6]}, 0xc:ptr[0x20]:{4:ptr[0x100]:bytes,8:i32[0..40],0xc:i32[0..40]}}, i32[0..3], i32[0..7], i32{=0,1,2,0x3e8,0x3e9,0x3ea}, i32[0..8], i32, i32, i32, i32) -> i32; gfields={0x00aa1b30:u32{=1,2,3},0x00aa1b20:u32[0..4],0x00a539c0:ptr[0x48]:{0x44:ptr[0x500]:bytes}}")
