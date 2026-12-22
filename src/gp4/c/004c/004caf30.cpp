#include <gp4/gp4.h>
#include <gp4/types/Class_005f0d3c.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);
typedef void(__stdcall* OutputDebugStringA_t)(const char* text);

#pragma pack(push, 1)
struct Unknown_004caf30_Node {
    Unknown_004caf30_Node* Next00;
    uint16_t Word04;
    uint16_t Word06;
    uint32_t Data08[6];
    void* Extra20;
};
struct Unknown_004caf30_List { Unknown_004caf30_Node* Head00; };
#pragma pack(pop)

static __declspec(noinline) void FreeNode(void* mem) {
    GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, mem);
}

static __declspec(noinline) void DebugMsg() {
    GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x00660168));
}

// Clears the eight 0x1c-byte slots at +0x16c4, then drains the event list headed at *(this+4): the first
// eight nodes are copied into the slots (word, word, six dwords) and freed with their extra block; any
// further nodes are freed with a "Menu Event List Not Cleared" debug message each. The head is reset to 0.
// FUNCTION: GP4 0x004caf30
void __fastcall Class_005f0cbc_ClearEventList(Class_005f0d3c* self, void* /*edx*/) {
    uint8_t* base = (uint8_t*)self;
    gp4::thiscall_<0x005ae990, void>(self);
    for (int i = 0; i < 8; i++) {
        *(uint16_t*)(base + 0x16c4 + i * 0x1c) = 0;
    }
    Unknown_004caf30_List* list = (Unknown_004caf30_List*)self->field_004;
    if (list == nullptr || list->Head00 == nullptr) {
        return;
    }
    Unknown_004caf30_Node* node = list->Head00;
    uint8_t* slot = base + 0x16c4;
    for (int i = 0; i < 8; i++) {
        if (node != nullptr) {
            *(uint16_t*)slot = node->Word04;
            *(uint16_t*)(slot + 2) = node->Word06;
            for (int k = 0; k < 6; k++) {
                *(uint32_t*)(slot + 4 + k * 4) = node->Data08[k];
            }
            void* extra = node->Extra20;
            Unknown_004caf30_Node* next = node->Next00;
            if (extra != nullptr) {
                FreeNode(extra);
            }
            gp4::thiscall_<0x005ae990, void>(node);
            FreeNode(node);
            node = next;
        }
        slot += 0x1c;
    }
    while (node != nullptr) {
        Unknown_004caf30_Node* next = node->Next00;
        gp4::thiscall_<0x005ae990, void>(node);
        FreeNode(node);
        DebugMsg();
        node = next;
    }
    ((Unknown_004caf30_List*)self->field_004)->Head00 = nullptr;
}
GP4_IMPL(0x004caf30, Class_005f0cbc_ClearEventList, "thiscall(ptr[0x1700]:{4:nptr[0x10]:{0:nptr[0x28]:{0:nptr[0x28]:{0:nptr[0x28]:{0:nptr[0x28]:{0:nptr[0x28]:{0:nptr[0x28]:{0:nptr[0x28]:{0:nptr[0x28]:{0:nptr[0x28]:{0:nptr[0x28]:{0:nptr[0x28]:{0:u32{=0}, 0x20:nptr[0x10]:bytes}, 0x20:nptr[0x10]:bytes}, 0x20:nptr[0x10]:bytes}, 0x20:nptr[0x10]:bytes}, 0x20:nptr[0x10]:bytes}, 0x20:nptr[0x10]:bytes}, 0x20:nptr[0x10]:bytes}, 0x20:nptr[0x10]:bytes}, 0x20:nptr[0x10]:bytes}, 0x20:nptr[0x10]:bytes}, 0x20:nptr[0x10]:bytes}}}) -> void")
