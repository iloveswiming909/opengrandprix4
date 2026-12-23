#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004544c0 {
    uint8_t Unknown000[0x208];
    uint32_t Count208;
    uint32_t* Buffer20c;
};
#pragma pack(pop)

typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);
typedef void*(__stdcall* HeapReAlloc_t)(void* heap, uint32_t flags, void* mem, uint32_t bytes);

// FUNCTION: GP4 0x004544c0
int32_t __fastcall FUN_004544c0(Unknown_004544c0* self, void* /*edx*/, uint32_t delta) {
    const uint32_t old = self->Count208;
    uint32_t* buffer = self->Buffer20c;
    const uint32_t count = old + delta;
    self->Count208 = count;
    if (buffer == nullptr) {
        buffer = static_cast<uint32_t*>(GP4_IAT(HeapAlloc_t, 0x005f02a8)(
            GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, count * 4));
    } else {
        buffer = static_cast<uint32_t*>(GP4_IAT(HeapReAlloc_t, 0x005f029c)(
            GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, buffer, count * 4));
    }
    self->Buffer20c = buffer;
    for (uint32_t i = old; i < count; ++i) {
        buffer[i] = 0xffffffff;
    }
    return static_cast<int32_t>(old);
}
GP4_IMPL(0x004544c0, FUN_004544c0, "thiscall(ptr[0x220]:{0x208:u32[0..3], 0x20c:nptr[0x40]:bytes@heap}, u32[0..4]) -> i32")
