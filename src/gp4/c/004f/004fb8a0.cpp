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

// Like 0x004fb810 (file name without directory or extension, heap copy), and sets *isP2 when the
// result ends in "_p2" (stripping that suffix).
// FUNCTION: GP4 0x004fb8a0
char* __fastcall FileName_BaseP2(void* /*self*/, void* /*edx*/, const char* path, uint8_t* isP2) {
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
    int n = 0;
    if (start < dot) {
        for (int i = start; i < dot; i++) {
            out[i - start] = path[i];
        }
        n = dot - start;
    }
    out[n] = 0;
    *isP2 = 0;
    int olen = StrLen(out);
    char* tail = out + olen - 3;
    const char* pat = GP4_ARRAY(const char, 0x00666ab4);
    int k = 0;
    while (k < 4 && tail[k] == pat[k]) {
        k++;
    }
    if (k == 4) {
        *isP2 = 1;
        *tail = 0;
    }
    return out;
}
GP4_IMPL(0x004fb8a0, FileName_BaseP2, "thiscall(ptr[0x10]:bytes, ptr[0x20]:u8{0x5c,0x2e,0x5f,0x70,0x32,0x41,0,0}, ptr[8]:bytes) -> u32")
