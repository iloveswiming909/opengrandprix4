#include <gp4/gp4.h>

typedef void*(__stdcall* GetHeapFn)();
typedef char*(__stdcall* HeapAllocFn)(void*, uint32_t, uint32_t);

static int StrLen(const char* s) {
    int n = 0;
    while (s[n] != 0) {
        n++;
    }
    return n;
}

// Returns a new heap string holding the file name part of `path` (after the last '\') without its
// extension (up to the last '.'); empty when there is no extension after the last backslash.
// FUNCTION: GP4 0x004fb810
char* __stdcall FUN_004fb810(const char* path) {
    int len = StrLen(path);
    void* heap = GP4_IAT(GetHeapFn, 0x5f02a4)();
    char* out = GP4_IAT(HeapAllocFn, 0x5f02a8)(heap, 0, 0x28);
    int start = 0;
    for (int i = 1; i <= len; i++) {
        if (path[i - 1] == '\\') {
            start = i;
        }
    }
    int dot = 0;
    for (int i = 0; i < len; i++) {
        if (path[i] == '.') {
            dot = i;
        }
    }
    if (start < dot) {
        for (int i = start; i < dot; i++) {
            out[i - start] = path[i];
        }
        out[dot - start] = 0;
    } else {
        out[0] = 0;
    }
    return out;
}
GP4_IMPL(0x004fb810, FUN_004fb810, "stdcall(ptr[0x20]:u8{0x5c,0x2e,0x41,0x42,0,0}) -> u32")
