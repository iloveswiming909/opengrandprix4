#include <gp4/gp4.h>

typedef uint32_t(__stdcall* GetCurrentDirectoryA_t)(uint32_t size, char* buf);
typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);

#define DAT_00a03608 GP4_GLOBAL(int32_t, 0x00a03608)
#define DAT_00a03a18 GP4_GLOBAL(int32_t, 0x00a03a18)
#define DAT_00a03a1c GP4_GLOBAL(int32_t, 0x00a03a1c)
#define DAT_00a03a20 GP4_GLOBAL(void*, 0x00a03a20)
#define DAT_00a05c28 GP4_GLOBAL(int32_t, 0x00a05c28)

// Builds "<cwd>\<name>", opens it (mode string at 0x0063ea60), reads a count and that many 0x88-byte records.
// FUNCTION: GP4 0x0046b4a0
void __cdecl Track_LoadRecordTable(const char* name) {
    char path[1024];
    char* cwd = GP4_ARRAY(char, 0x00a03610);
    const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x005f02a8);
    GP4_IAT(GetCurrentDirectoryA_t, 0x005f0298)(0x104, cwd);
    int32_t len = 0;
    while (cwd[len] != 0) {
        len++;
    }
    DAT_00a03608 = len;
    gp4::cdecl_<0x005db088, int32_t>((int32_t)path, 0x0063f8d8, (int32_t)cwd, (int32_t)name);
    DAT_00a05c28 = 1;
    DAT_00a03a18 = gp4::cdecl_<0x005dc713, int32_t>((int32_t)path, 0x0063ea60);
    if (DAT_00a03a18 != 0) {
        gp4::cdecl_<0x005dc726, int32_t>(0x00a03a1c, 4, 1, DAT_00a03a18);
        DAT_00a03a20 = heapAlloc(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, DAT_00a03a1c * 0x88);
        if (DAT_00a03a20 != nullptr) {
            gp4::cdecl_<0x005dc726, int32_t>((int32_t)DAT_00a03a20, DAT_00a03a1c * 0x88, 1, DAT_00a03a18);
        }
    }
}
GP4_IMPL(0x0046b4a0, Track_LoadRecordTable, "cdecl(ptr[0x40]:bytes) -> void")
