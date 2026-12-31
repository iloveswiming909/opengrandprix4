#include <gp4/gp4.h>

typedef void* (__stdcall* GetProcessHeap_t)(void);
typedef void* (__stdcall* HeapAlloc_t)(void* heap, unsigned long flags, unsigned long bytes);
typedef void* (__stdcall* HeapReAlloc_t)(void* heap, unsigned long flags, void* mem, unsigned long bytes);

#pragma pack(push, 1)
// 0x58-byte entry of the array grown at self+0x24b0.
struct Unknown_0044bd00_Entry {
    uint32_t Unknown00;
    uint32_t Unknown04;
    uint32_t Unknown08;
    float Unknown0c;
    float Unknown10;
    uint32_t Unknown14[0x10];
    uint8_t Unknown54;
    uint8_t Unknown55[3];
};

// Shared mesh table: +0 is the 0x14-stride block 0x44bd00 indexes, +4 the 0x3c cached
// records 0x45b260 uses.
struct Unknown_0044bd00_Table {
    void* Unknown00;
    void* Records04;
    void* Records08;
};

// 0x34-byte link record of the array at manager+0x1b4.
struct Unknown_0044bd00_Sub {
    uint32_t Unknown00;
    void* Unknown04;
    Unknown_0044bd00_Table* Table08;
    int32_t Index0c;
    uint8_t Unknown10[0x24];
};

struct Unknown_0044bd00_Manager {
    uint8_t Unknown00[0x1b0];
    uint32_t Count;
    Unknown_0044bd00_Sub* Records;
};

struct Unknown_0044bd00 {
    uint8_t Unknown00[0x2058];
    float Matrix[16];
    uint8_t Unknown2098[0x24a8 - 0x2098];
    uint32_t Count;
    uint32_t Capacity;
    Unknown_0044bd00_Entry* Entries;
    uint32_t* Indices;
};
#pragma pack(pop)

// Queues object `index` of a mesh for sorted drawing: grows the queue when it is full, then stores
// the mesh, the view depth of the object's centre, its world matrix, its flag and its material value.
// An index past the object count makes the original read through a null object.
// FUNCTION: GP4 0x0044bd00
void __fastcall FUN_0044bd00(Unknown_0044bd00* self, void* /*edx*/, Unknown_0044bd00_Manager* mgr, int index) {
    if (self->Count >= self->Capacity) {
        self->Capacity += 0x400;
        const GetProcessHeap_t getProcessHeap = GP4_IAT(GetProcessHeap_t, 0x5f02a4);
        const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x5f02a8);
        const HeapReAlloc_t heapReAlloc = GP4_IAT(HeapReAlloc_t, 0x5f029c);
        if (self->Entries == nullptr) {
            self->Entries = (Unknown_0044bd00_Entry*)heapAlloc(getProcessHeap(), 0, self->Capacity * 0x58);
        } else {
            self->Entries = (Unknown_0044bd00_Entry*)heapReAlloc(getProcessHeap(), 0, self->Entries, self->Capacity * 0x58);
        }
        if (self->Indices == nullptr) {
            self->Indices = (uint32_t*)heapAlloc(getProcessHeap(), 0, self->Capacity * 4);
        } else {
            self->Indices = (uint32_t*)heapReAlloc(getProcessHeap(), 0, self->Indices, self->Capacity * 4);
        }
    }
    if (self->Count >= self->Capacity) {
        return;
    }
    Unknown_0044bd00_Sub* sub = (uint32_t)index < mgr->Count ? &mgr->Records[index] : nullptr;
    float vec[3];
    float radius;
    gp4::thiscall_<0x0045b260, void>(sub, vec, &radius);
    float out[3];
    gp4::stdcall_<0x0055bd51, void>(out, vec, self->Matrix);
    Unknown_0044bd00_Entry* entry = &self->Entries[self->Count];
    entry->Unknown00 = (uint32_t)mgr;
    entry->Unknown04 = (uint32_t)index;
    entry->Unknown10 = out[2];
    const uint32_t* src = (const uint32_t*)gp4::thiscall_<0x00457f10, uint32_t>(mgr, index);
    for (int i = 0; i < 0x10; ++i) {
        entry->Unknown14[i] = src[i];
    }
    entry->Unknown54 = gp4::thiscall_<0x00457b40, uint8_t>(mgr, index) != 0;
    Unknown_0044bd00_Sub* sub2 = (uint32_t)index < mgr->Count ? &mgr->Records[index] : nullptr;
    const uint8_t* base = (const uint8_t*)sub2->Table08->Unknown00;
    entry->Unknown0c = *(const float*)(base + (uint32_t)sub2->Index0c * 0x14 + 0x10);
    self->Indices[self->Count] = self->Count;
    self->Count = self->Count + 1;
}

GP4_IMPL(0x0044bd00, FUN_0044bd00,
         "thiscall(ptr[0x24b8]:layout=drawqueue_0044bd00, ptr[0x2a0]:{0x1b0:u32[2..3], 0x1b4:ptr[0xd0]:{0x8*4/0x34:ptr[0x10]:{0:ptr[0x60]:{0x10*4/0x14:f32}, "
         "4:ptr[0x100]:{0x4*4/0x3c:f32, 0x8*4/0x3c:f32, 0xc*4/0x3c:f32, 0x10*4/0x3c:f32, 0x38*4/0x3c:u8{=0,1}}, "
         "8:ptr[0x260]:{0x8c*4/0x94:ptr[0x48]:f32, 0x90*4/0x94:u8{=0,1}}}, 0xc*4/0x34:i32[0..1]}, 0x1c0:ptr[0x180], 0x1f8:u8{=0}, 0x294:u8{=0}}, "
         "i32[0..1]) -> void")
