#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_0045a110 {
    uint8_t Unknown00[4];
    void* Buffer04;
    void* Buffer08;
    uint8_t Unknown0c[4];
};
#pragma pack(pop)

typedef void*(__stdcall* GetProcessHeap_t)(void);
typedef void*(__stdcall* HeapAlloc_t)(void*, uint32_t, uint32_t);
typedef void(__stdcall* OutputDebugStringA_t)(const char*);

// Loads a mesh file into a heap buffer. The archive-disabled counter at 0x00a05c30 is seeded nonzero
// in the spec so the unfinished archive-open callee takes its fallback path; both this function's
// disk-size and WAD-size branches still run.
// FUNCTION: GP4 0x0045a110
int32_t __fastcall FUN_0045a110(Unknown_0045a110* self, void* /*edx*/, char* name) {
    int file = gp4::stdcall_<0x0046b1a0, int>(reinterpret_cast<int>(name), 0x0063ea60);
    if (file == 0) {
        return 0;
    }

    uint32_t size;
    if (GP4_GLOBAL(uint32_t, 0x00a05c28) != 0) {
        size = gp4::stdcall_<0x0046b740, int>(reinterpret_cast<int>(name));
    } else {
        int position = gp4::stdcall_<0x0046b3b0, int>(file);
        size = gp4::stdcall_<0x0046b3c0, int>(position);
    }

    GetProcessHeap_t getProcessHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x005f02a8);
    uint8_t* mem = static_cast<uint8_t*>(heapAlloc(getProcessHeap(), 0, size));
    if (mem != nullptr) {
        uint32_t* out = reinterpret_cast<uint32_t*>(mem);
        uint32_t count = size >> 2;
        while (count != 0) {
            *out = 0xefefefef;
            out = out + 1;
            count = count - 1;
        }
        uint8_t* outBytes = reinterpret_cast<uint8_t*>(out);
        count = size & 3;
        while (count != 0) {
            *outBytes = 0xef;
            outBytes = outBytes + 1;
            count = count - 1;
        }
        int read = gp4::stdcall_<0x0046b390, int>(reinterpret_cast<int>(mem), size, 1, file);
        if (read == 0) {
            OutputDebugStringA_t outputDebugString = GP4_IAT(OutputDebugStringA_t, 0x005f0290);
            outputDebugString(GP4_ARRAY(const char, 0x0063f28c));
        }
        self->Buffer04 = mem;
        self->Buffer08 = mem;
    }

    int closeResult = gp4::stdcall_<0x0046b280, int>(file);
    return (closeResult & ~0xff) | 1;
}
GP4_IMPL(0x0045a110, FUN_0045a110, "thiscall(ptr[0x10]:bytes, ptr[0x100]:u8{=65,66,0}) -> i32; gfields={0x00a05c28:u32{=0,1}, 0x00a05c30:u32{=1}, 0x00a05c2c:u32{=0}, 0x00a03a1c:u32{=0}, 0x00a03a20:u32{=0}, 0x00a05c3c:u32{=0}}")
