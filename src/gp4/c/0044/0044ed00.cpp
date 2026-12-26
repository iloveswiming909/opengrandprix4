#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);

static void ZeroDwords(uint32_t* p, uint32_t count) {
    for (; count != 0; --count) *p++ = 0;
}

static void* AllocZero(uint32_t bytes) {
    return GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, bytes);
}

// Constructor: stamps the vtable 0x005f0504, allocates and clears the work buffers, and stores the
// current directory (with a trailing backslash) at +0x4b. Returns this.
// FUNCTION: GP4 0x0044ed00
void __cdecl Class_005f0504_Constructor(gp4::Regs* r, uint32_t owner) {
    uint8_t* self = (uint8_t*)r->ecx;
    GP4_FIELD(uint32_t, self, 0x00) = 0x005f0504;
    GP4_FIELD(uint32_t, self, 0x04) = owner;
    GP4_FIELD(uint32_t, self, 0x08) = 0;
    GP4_FIELD(uint32_t, self, 0x0c) = 0;
    GP4_FIELD(uint8_t, self, 0x14) = 0;
    GP4_FIELD(void*, self, 0x24) = AllocZero(0x26000);
    GP4_FIELD(void*, self, 0x28) = AllocZero(0x2a000);
    ZeroDwords(GP4_FIELD(uint32_t*, self, 0x24), 0x9800);
    ZeroDwords(GP4_FIELD(uint32_t*, self, 0x28), 0xa800);
    GP4_FIELD(uint32_t, self, 0x3c) = 0x800;
    GP4_FIELD(uint32_t, self, 0x40) = 0x800;

    GP4_FIELD(uint32_t, self, 0xb80) = 0x400;
    uint8_t* p = (uint8_t*)AllocZero(0x3000);
    GP4_FIELD(uint8_t*, self, 0xb90) = p;
    for (uint32_t n = GP4_FIELD(uint32_t, self, 0xb80) * 12; n != 0; --n) *p++ = 0;

    GP4_FIELD(uint32_t, self, 0xb84) = 0x400;
    p = (uint8_t*)AllocZero(0x3000);
    GP4_FIELD(uint8_t*, self, 0xb94) = p;
    for (uint32_t n = GP4_FIELD(uint32_t, self, 0xb84) * 12; n != 0; --n) *p++ = 0;

    GP4_FIELD(uint32_t, self, 0xba0) = 0x400;
    p = (uint8_t*)AllocZero(0x3000);
    GP4_FIELD(uint8_t*, self, 0xba8) = p;
    for (uint32_t n = GP4_FIELD(uint32_t, self, 0xba0) * 12; n != 0; --n) *p++ = 0;

    GP4_FIELD(uint32_t, self, 0x44) = 0x400;
    GP4_FIELD(int32_t, self, 0xb98) = -1;
    GP4_FIELD(int32_t, self, 0xb9c) = -1;
    GP4_FIELD(int32_t, self, 0xbac) = -1;
    p = (uint8_t*)AllocZero(0x1000);
    GP4_FIELD(uint8_t*, self, 0x2c) = p;
    for (uint32_t n = GP4_FIELD(uint32_t, self, 0x44) * 4; n != 0; --n) *p++ = 0;

    GP4_FIELD(uint32_t, self, 0x18) = 0;
    GP4_FIELD(uint8_t, self, 0x1c) = 0;
    GP4_FIELD(uint8_t, self, 0x1d) = 1;
    GP4_FIELD(uint8_t, self, 0x1e) = 7;
    GP4_FIELD(uint8_t, self, 0x1f) = 0;
    GP4_FIELD(uint8_t, self, 0x20) = 1;

    char* path = (char*)(self + 0x4b);
    self[0x48] = (uint8_t)(gp4::cdecl_<0x005db23c, int>() + 0x40);
    self[0x49] = ':';
    self[0x4a] = 0;
    gp4::cdecl_<0x005db109, int>(path, 0xff);
    self[0x14a] = 0;
    uint32_t len = 0;
    while (path[len] != 0) ++len;
    // ecx is left by the inlined strlen/strcat scans (the caller's liveness sees it as read).
    uint32_t scan = len;
    if (path[(int)len - 1] != '\\') {
        *(uint16_t*)(path + len) = GP4_GLOBAL(uint16_t, 0x0063e88c);
        scan = (uint32_t)-(int32_t)(len + 2);
    }
    self[0x24f] = 0;
    self[0x14b] = 0;
    self[0x8ec] = 8;
    GP4_FIELD(uint32_t, self, 0x8f0) = 0;
    GP4_FIELD(uint32_t, self, 0x8f4) = 0x50;
    GP4_FIELD(uint32_t, self, 0x8f8) = 4;
    GP4_FIELD(int32_t, self, 0x30) = -1;
    GP4_FIELD(int32_t, self, 0x34) = -1;
    GP4_FIELD(int32_t, self, 0x38) = -1;
    self[0xb7c] = 0;
    self[0x457] = 0;
    self[0x4d7] = 0;
    GP4_FIELD(uint32_t, self, 0x8e8) = 0;
    r->eax = (uint32_t)self;
    r->ecx = scan;
}
GP4_IMPL(0x0044ed00, Class_005f0504_Constructor, "regs(ecx:ptr[0xc00]:bytes, arg0:i32) -> (eax, ecx); pop=4; wall=1800")

// Lane A2 retry after the current-directory model.
