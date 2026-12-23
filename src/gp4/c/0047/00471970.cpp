#include <gp4/gp4.h>
#include <string.h>

typedef void* (__stdcall* GetProcessHeap_t)();
typedef void* (__stdcall* HeapAlloc_t)(void*, uint32_t, uint32_t);
typedef int (__stdcall* HeapFree_t)(void*, uint32_t, void*);

#pragma pack(push, 1)
struct Unknown_00471970 { uint8_t Unknown00[8]; void* Stream08; };
#pragma pack(pop)

// Writes the string argument (a by-value VC6 std::string: allocator, pointer, length, capacity) with its
// terminator to the end of the stream at +8, then releases the string's reference.
// FUNCTION: GP4 0x00471970
Unknown_00471970* __fastcall FUN_00471970(Unknown_00471970* self, void* /*edx*/, int32_t /*allocator*/,
                                          char* text, uint32_t length, uint32_t /*capacity*/) {
    const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    char* copy = static_cast<char*>(GP4_IAT(HeapAlloc_t, 0x005f02a8)(getHeap(), 0, length + 1));
    uint32_t count = 0xffffffffu;
    if (length < count) count = length;
    if (count > 0) memcpy(copy, text, count);
    copy[length] = 0;
    gp4::cdecl_<0x005dcb47, int>(self->Stream08, 0, 2);
    gp4::cdecl_<0x005dc5a9, int>(copy, strlen(copy) + 1, 1, self->Stream08);
    const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x005f02a0);
    heapFree(getHeap(), 0, copy);
    if (text != nullptr) {
        uint8_t* refs = reinterpret_cast<uint8_t*>(text) - 1;
        const uint8_t n = *refs;
        if (n == 0 || n == 0xff) heapFree(getHeap(), 0, refs);
        else *refs = static_cast<uint8_t>(n - 1);
    }
    return self;
}
GP4_IMPL(0x00471970, FUN_00471970, "thiscall(ptr[0x10]:{8:u32{=0x9edc80}}, i32, ptr[0x40]+4:u8{0,1,2,0xff,0x41}, u32[0..0x20], i32) -> i32; globals=layout=crtw_009edc80")
