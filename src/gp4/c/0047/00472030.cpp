#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);

#pragma pack(push, 1)
// A reference-counted string: the data is preceded by a count byte (0 or 0xff: last owner).
struct RefString {
    uint8_t Unknown00[4];
    uint8_t* Data04;
    uint32_t Length08;
    uint32_t Capacity0c;
};
#pragma pack(pop)

// Reallocates the string's buffer with capacity (n | 0x1f), copying the old contents and
// dropping one reference of the old buffer. Written as a regs routine because callers read the
// leftover ecx/edx: ecx is the old buffer's count byte address (or 0), edx the copy length with
// its low byte replaced by the decremented count (the emulated heap calls leave ecx/edx zero).
// FUNCTION: GP4 0x00472030
void __cdecl FUN_00472030(gp4::Regs* r, uint32_t n) {
    RefString* self = reinterpret_cast<RefString*>(r->ecx);
    uint32_t cap = n | 0x1f;
    if (cap > 0xfffffffdu) {
        cap = n;
    }
    int size = static_cast<int>(cap + 2);
    if (size < 0) {
        size = 0;
    }
    uint8_t* buf = static_cast<uint8_t*>(GP4_IAT(HeapAlloc_t, 0x005f02a8)(
        GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, static_cast<uint32_t>(size)));
    uint32_t edx = 0;
    uint32_t len = self->Length08;
    if (len != 0) {
        if (len > cap) {
            len = cap;
        }
        const uint8_t* s = self->Data04;
        uint8_t* d = buf + 1;
        for (uint32_t k = 0; k < len; k++) {
            d[k] = s[k];
        }
        edx = len;
    }
    uint8_t* old = self->Data04;
    uint32_t oldLen = self->Length08;
    uint32_t ecx = 0;
    if (old != nullptr) {
        uint8_t count = old[-1];
        if (count == 0 || count == 0xff) {
            GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, old - 1);
            edx = 0;
        } else {
            old[-1] = static_cast<uint8_t>(count - 1);
            edx = (edx & 0xffffff00u) | static_cast<uint8_t>(count - 1);
            ecx = reinterpret_cast<uint32_t>(old - 1);
        }
    }
    self->Length08 = 0;
    self->Data04 = buf + 1;
    buf[0] = 0;
    self->Capacity0c = cap;
    if (oldLen <= cap) {
        cap = oldLen;
    }
    self->Length08 = cap;
    uint8_t* data = self->Data04;
    data[cap] = 0;
    r->eax = reinterpret_cast<uint32_t>(data);
    r->ecx = ecx;
    r->edx = edx;
}
GP4_IMPL(0x00472030, FUN_00472030, "regs(ecx:ptr[0x40]:{4:ptr[0x80]+1:u8{=0,1,2,0xff,0x10}, 8:u32[0..0x40], 0xc:u32[0..0x40]}, arg0:u32{=0,1,0x20,0x3f,0x7fffffe0,0xffffffe0,0xfffffffe}) -> (eax, ecx, edx); pop=4")
