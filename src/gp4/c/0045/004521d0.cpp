#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);

#define DAT_009fb0a0 GP4_GLOBAL(void*, 0x009fb0a0)
#define DAT_009fb0a4 GP4_GLOBAL(void*, 0x009fb0a4)
#define DAT_009fb0a8 GP4_GLOBAL(void*, 0x009fb0a8)
#define DAT_009fb0bc GP4_GLOBAL(void*, 0x009fb0bc)
#define DAT_009fb0c0 GP4_GLOBAL(void*, 0x009fb0c0)
#define DAT_009fb0c4 GP4_GLOBAL(uint32_t, 0x009fb0c4)
#define DAT_009fb0c8 GP4_GLOBAL(uint32_t, 0x009fb0c8)
#define DAT_009fb0d0 GP4_GLOBAL(uint8_t, 0x009fb0d0)
#define DAT_0063ede4 GP4_GLOBAL(uint32_t, 0x0063ede4)
#define DAT_0063ede8 GP4_GLOBAL(uint32_t, 0x0063ede8)
#define DAT_0063edec GP4_GLOBAL(uint32_t, 0x0063edec)
#define DAT_0063edf0 GP4_GLOBAL(uint32_t, 0x0063edf0)
#define DAT_0063edf4 GP4_GLOBAL(uint32_t, 0x0063edf4)
#define DAT_0063edf8 GP4_GLOBAL(uint32_t, 0x0063edf8)

// Frees the five heap buffers held in 0x009fb0a0/a4/a8/bc/c0 (when set), clears their pointers and the
// two counters at 0x009fb0c4/c8 and the flag at 0x009fb0d0, and resets the six bounding-box floats
// at 0x0063ede4..f8 to alternating FLT_MAX and -FLT_MAX bit patterns.
// FUNCTION: GP4 0x004521d0
void __cdecl CollisionMesh_FreeGrid() {
    const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x005f02a0);
    const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    DAT_009fb0d0 = 0;
    if (DAT_009fb0a0 != nullptr) {
        heapFree(getHeap(), 0, DAT_009fb0a0);
        DAT_009fb0a0 = nullptr;
    }
    if (DAT_009fb0a4 != nullptr) {
        heapFree(getHeap(), 0, DAT_009fb0a4);
        DAT_009fb0a4 = nullptr;
    }
    if (DAT_009fb0a8 != nullptr) {
        heapFree(getHeap(), 0, DAT_009fb0a8);
        DAT_009fb0a8 = nullptr;
    }
    if (DAT_009fb0bc != nullptr) {
        heapFree(getHeap(), 0, DAT_009fb0bc);
        DAT_009fb0bc = nullptr;
    }
    if (DAT_009fb0c0 != nullptr) {
        heapFree(getHeap(), 0, DAT_009fb0c0);
        DAT_009fb0c0 = nullptr;
    }
    DAT_009fb0c4 = 0;
    DAT_009fb0c8 = 0;
    DAT_0063ede4 = 0x7f7fffff;
    DAT_0063ede8 = 0xff7fffff;
    DAT_0063edec = 0x7f7fffff;
    DAT_0063edf0 = 0xff7fffff;
    DAT_0063edf4 = 0x7f7fffff;
    DAT_0063edf8 = 0xff7fffff;
}
GP4_IMPL(0x004521d0, CollisionMesh_FreeGrid, "cdecl() -> void; gfields={0x009fb0a0:nptr[0x20]:bytes, 0x009fb0a4:nptr[0x20]:bytes, 0x009fb0a8:nptr[0x20]:bytes, 0x009fb0bc:nptr[0x20]:bytes, 0x009fb0c0:nptr[0x20]:bytes}")
