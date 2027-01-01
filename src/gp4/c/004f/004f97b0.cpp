#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t size);
typedef int32_t(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* block);

static __forceinline void* Allocate(uint32_t size)
{
    return GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, size);
}

// Builds the buffers of the object again, and the part at +0x1f8 that depends on them.
// FUNCTION: GP4 0x004f97b0
int __fastcall FUN_004f97b0(uint8_t* self, void* /*edx*/)
{
    enum { kPart = 0x1f8, kPartSize = 0xa0, kDistance = 0x42480000 };  // 50.0f
    gp4::thiscall_<0x004f9f00, void>(self);  // RenderObject_FreeAll
    gp4::thiscall_<0x004f9aa0, void>(self);  // RenderObject_AllocAll
    if (GP4_FIELD(void*, self, kPart) != 0) {
        gp4::thiscall_<0x004ddee0, void>(GP4_FIELD(void*, self, kPart));  // RenderObject_FreeBuffers
        void* const part = GP4_FIELD(void*, self, kPart);
        if (part != 0) {
            GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, part);
            GP4_FIELD(void*, self, kPart) = 0;
        }
    }
    void* const part = Allocate(kPartSize);
    GP4_FIELD(void*, self, kPart) = part;
    gp4::thiscall_<0x004ddcf0, void>(part, GP4_FIELD(int32_t, self, 0x30), GP4_FIELD(int32_t, self, 0x34), kDistance,
                                     GP4_FIELD(uint8_t, self, 0x183));
    gp4::thiscall_<0x004fc4b0, void>(self);
    gp4::thiscall_<0x004f45d0, void>(self);
    return 0;
}
GP4_IMPL(0x004f97b0, FUN_004f97b0, "thiscall(ptr[0x670]:{*bytes, 0x30:i32[6..10], 0x34:i32[0..2], 0x183:u8{=0,1}, 0x1f8:nptr[0xa0]:bytes}) -> i32; model=0x4f9f00+0x4f9aa0+0x4ddee0+0x4fc4b0+0x4f45d0")
