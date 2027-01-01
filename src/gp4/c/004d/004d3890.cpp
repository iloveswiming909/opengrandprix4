#include <gp4/gp4.h>

enum { kFromStart = 0, kFromEnd = 2 };

static __declspec(noinline) uint32_t SizeOf(uint32_t file)
{
    gp4::cdecl_<0x004d4720, void>(file, 0, kFromEnd);
    return gp4::cdecl_<0x004d4770, uint32_t>(file);
}

// Loads the samples of the file into the object.
// FUNCTION: GP4 0x004d3890
void __fastcall FUN_004d3890(void* self, void* /*edx*/, const char* path)
{
    if (path == 0) return;
    const uint32_t file = gp4::cdecl_<0x004d4690, uint32_t>(path, 0);  // SamplePath_Resolve
    if (file == 0) return;
    const uint32_t size = SizeOf(file);
    gp4::cdecl_<0x004d4720, void>(file, 0, kFromStart);
    void* const block = gp4::cdecl_<0x00446a40, void*>(size);  // Mem_HeapAlloc
    if (block != 0) {
        gp4::cdecl_<0x004d4790, void>(file, block, size);
        gp4::cdecl_<0x004d4710, void>(file);
        gp4::thiscall_<0x004d2fb0, void>(self, block, size);
    }
    gp4::cdecl_<0x00446a60, void>(block);
}
GP4_IMPL(0x004d3890, FUN_004d3890, "thiscall(ptr[0x10]:bytes, nptr[0x20]:bytes) -> void; model=0x4d4690+0x4d4720+0x4d4770+0x446a40+0x4d4790+0x4d4710+0x4d2fb0+0x446a60")
