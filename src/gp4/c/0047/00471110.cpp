#include <gp4/gp4.h>

typedef void* (__stdcall *fn_GetProcessHeap)(void);
typedef void* (__stdcall *fn_HeapAlloc)(void*, uint32_t, uint32_t);
typedef int   (__stdcall *fn_HeapFree)(void*, uint32_t, void*);

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00471110
int __fastcall GP4FileWrapper_ctor(uint8_t* self, void* /*edx*/,
    int a1, uint8_t* src, uint32_t len, int a4, int a5, uint8_t* mode,
    int a7, int a8, int flags) {
    const fn_HeapFree heapFree = GP4_IAT(fn_HeapFree, 0x5f02a0);
    const fn_GetProcessHeap getHeap = GP4_IAT(fn_GetProcessHeap, 0x5f02a4);
    const fn_HeapAlloc heapAlloc = GP4_IAT(fn_HeapAlloc, 0x5f02a8);

    gp4::cdecl_<0x005dd19b, int>((int)(int8_t)(uint8_t)flags);
    *(uint32_t*)(self + 4) = gp4::cdecl_<0x005db23c, int>();
    *(uint32_t*)(self + 8) = 0;
    *(uint32_t*)(self + 0xc) = 0;

    uint8_t* buffer = (uint8_t*)heapAlloc(getHeap(), 0, len + 1);
    *(uint8_t**)(self + 0xc) = buffer;

    uint32_t n = len >> 2;
    uint32_t* d = (uint32_t*)buffer;
    const uint32_t* s = (const uint32_t*)src;
    while (n--) *d++ = *s++;
    uint32_t r = len & 3;
    uint8_t* d1 = (uint8_t*)d;
    const uint8_t* s1 = (const uint8_t*)s;
    while (r--) *d1++ = *s1++;

    buffer[len] = 0;
    *(uint32_t*)(self + 0x10) = 0;

    uint8_t* modeUsed = mode ? mode : (uint8_t*)&GP4_GLOBAL(uint8_t, 0x005f07d4);

    int idbuf = gp4::stdcall_<0x0046b070, int>((int)buffer);
    int stream = gp4::cdecl_<0x005dc713, int>(idbuf, (int)modeUsed);
    *(int*)(self + 8) = stream;
    if (stream != 0) {
        uint8_t* sp = (uint8_t*)stream;
        gp4::cdecl_<0x005dca8d, int>(*(int*)(sp + 0x10), 0x4000);
        gp4::cdecl_<0x005dcb47, int>(stream, 0, 0);
    }

    if (src) {
        uint8_t c = src[-1];
        if (c == 0 || c == 0xff) {
            heapFree(getHeap(), 0, src - 1);
        } else {
            src[-1] = (uint8_t)(c - 1);
        }
    }
    if (mode) {
        uint8_t c = mode[-1];
        if (c == 0 || c == 0xff) {
            heapFree(getHeap(), 0, mode - 1);
        } else {
            mode[-1] = (uint8_t)(c - 1);
        }
    }
    return (int)self;
}
GP4_IMPL(0x00471110, GP4FileWrapper_ctor,
    "thiscall(ptr[0x14]:bytes, i32, ptr[0x40]+1:bytes, u32[0..0x3c], i32, i32, nptr[0x40]+1:bytes, i32, i32, i32) -> i32")
