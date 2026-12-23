#include <gp4/gp4.h>

typedef void(__stdcall* CriticalSectionFn_t)(void* cs);
typedef void*(__stdcall* GetProcessHeap_t)();
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);
typedef void(__cdecl* LogFn_t)(const char* text);

#pragma pack(push, 1)
struct Unknown_0046b8e0_Block {
    uint32_t size;
    const uint8_t* data;
    uint32_t Unknown08;
    uint32_t fileName;
    uint32_t line;
    uint32_t Unknown14;
};
struct Unknown_0046b8e0_Node {
    void* memory;
    uint32_t Unknown04;
    uint32_t Unknown08;
    Unknown_0046b8e0_Node* next;
};
#pragma pack(pop)

#define LOG_00640664 GP4_GLOBAL(LogFn_t, 0x00640664)
#define LIST_00a49264 GP4_GLOBAL(Unknown_0046b8e0_Node*, 0x00a49264)

// Debug memory cleanup on leaving the application: logs the leak list of the 111 block pools
// (checking each block's guard bytes), frees the pools and the linked list at 0x00a49264, then
// deletes the lock.
// FUNCTION: GP4 0x0046b8e0
void __cdecl FUN_0046b8e0() {
    char buffer[0xc8];
    LOG_00640664(GP4_ARRAY(const char, 0x006407b8));
    LOG_00640664(GP4_ARRAY(const char, 0x00640788));
    LOG_00640664(GP4_ARRAY(const char, 0x006407b8));
    if (GP4_GLOBAL(uint8_t, 0x00a49236) == 0) {
        GP4_IAT(CriticalSectionFn_t, 0x005f026c)(GP4_ARRAY(uint8_t, 0x00a4921c));
        GP4_GLOBAL(uint8_t, 0x00a49236) = 1;
    }
    GP4_IAT(CriticalSectionFn_t, 0x005f0270)(GP4_ARRAY(uint8_t, 0x00a4921c));
    GP4_GLOBAL(uint8_t, 0x00a49234) = 0;
    LOG_00640664(GP4_ARRAY(const char, 0x00640774));
    LOG_00640664(GP4_ARRAY(const char, 0x00640750));
    LOG_00640664(GP4_ARRAY(const char, 0x00640714));
    LOG_00640664(GP4_ARRAY(const char, 0x00640690));
    const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x005f02a0);
    for (int i = 0; i < 0x6f; ++i) {
        uint32_t count = GP4_ARRAY(uint32_t, 0x00a48cd8)[i];
        const Unknown_0046b8e0_Block* block = GP4_ARRAY(Unknown_0046b8e0_Block*, 0x00a48e98)[i];
        for (; count != 0; --count) {
            gp4::cdecl_<0x005db088, int>(buffer, GP4_ARRAY(const char, 0x00640678), block->fileName, block->line,
                                         block->data, block->size);
            gp4::cdecl_<0x0046ba60, int>(block);
            LOG_00640664(buffer);
            ++block;
        }
        void* pool = GP4_ARRAY(void*, 0x00a48e98)[i];
        heapFree(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, pool);
    }
    LOG_00640664(GP4_ARRAY(const char, 0x0063e31c));
    Unknown_0046b8e0_Node* node = LIST_00a49264;
    if (node != 0) {
        const GetProcessHeap_t getProcessHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
        do {
            LIST_00a49264 = node->next;
            void* memory = node->memory;
            heapFree(getProcessHeap(), 0, memory);
            heapFree(getProcessHeap(), 0, node);
            node = LIST_00a49264;
        } while (node != 0);
    }
    GP4_GLOBAL(uint8_t, 0x00a49235) = 0;
    LIST_00a49264 = node;
    GP4_IAT(CriticalSectionFn_t, 0x005f0268)(GP4_ARRAY(uint8_t, 0x00a4921c));
    if (GP4_GLOBAL(uint8_t, 0x00a49236) != 0) {
        GP4_IAT(CriticalSectionFn_t, 0x005f0264)(GP4_ARRAY(uint8_t, 0x00a4921c));
    }
    GP4_GLOBAL(uint8_t, 0x00a49236) = 0;
}
GP4_IMPL(0x0046b8e0, FUN_0046b8e0, "cdecl() -> void; maxinsn=40000000; wall=1800; gfields={0x0064066d:u8{=0,1}, 0x00a49234:u8{=0,1}, 0x00a49235:u8{=0,1}, 0x00a49236:u8{=0,1}, 0x00a48cd8*111/4:u32{=0,0,0,0,0,0,1,2},0x00a48e98*111/4:ptr[0x30]:{0:u32{=0,4,8}, 4:ptr[0x30]+8:u8{0xbd}, 0xc:u32{=0x00640830}, 0x10:u32[0..999], 0x18:u32{=0,4,8}, 0x1c:ptr[0x30]+8:u8{0xbd}, 0x24:u32{=0x00640830}, 0x28:u32[0..999]}, 0x00a49264:nptr[0x18]:{0:u32, 0xc:nptr[0x18]:{0:u32, 0xc:u32{=0}}}}")
