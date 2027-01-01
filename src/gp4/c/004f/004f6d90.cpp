#include <gp4/gp4.h>
#include <gp4/d3d8.h>

typedef void*(__stdcall* CreateFileA_t)(const char*, uint32_t, uint32_t, void*, uint32_t, uint32_t, void*);
typedef void(__stdcall* OutputDebugStringA_t)(const char*);
typedef uint32_t(__stdcall* GetFileSize_t)(void*, uint32_t*);
typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void*, uint32_t, uint32_t);
typedef int(__stdcall* HeapFree_t)(void*, uint32_t, void*);
typedef int(__stdcall* ReadFile_t)(void*, void*, uint32_t, uint32_t*, void*);
typedef int(__stdcall* CloseHandle_t)(void*);

#pragma pack(push, 1)
struct Renderer_004f6d90 {
    uint8_t Unknown00[8];
    IDirect3DDevice8* device;       // 0x08
};
struct Self_004f6d90 {
    uint8_t Unknown00[0xe8];
    Renderer_004f6d90* renderer;    // 0xe8
};
#pragma pack(pop)

// Loads the skinning vertex shader file and creates the shader on the renderer's device.
// FUNCTION: GP4 0x004f6d90
int32_t __fastcall FUN_004f6d90(Self_004f6d90* self, void* /*edx*/, uint32_t* handle) {
    void* file = GP4_IAT(CreateFileA_t, 0x005f025c)(
        GP4_ARRAY(const char, 0x006666c0), 0x80000000u, 0, 0, 3, 0, 0);
    if (file == reinterpret_cast<void*>(-1)) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x00666690));
        return 0x80004005;
    }
    uint32_t size = GP4_IAT(GetFileSize_t, 0x005f021c)(file, 0);
    const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    void* buffer = GP4_IAT(HeapAlloc_t, 0x005f02a8)(getHeap(), 8, size);
    if (!buffer) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x00666664));
        return 0x80004005;
    }
    GP4_IAT(ReadFile_t, 0x005f0220)(file, buffer, size, reinterpret_cast<uint32_t*>(&size), 0);
    GP4_IAT(CloseHandle_t, 0x005f0224)(file);
    long hr =self->renderer->device->CreateVertexShader(
        GP4_ARRAY(uint32_t, 0x00666360), reinterpret_cast<const uint32_t*>(buffer), handle, 0);
    GP4_IAT(HeapFree_t, 0x005f02a0)(getHeap(), 0, buffer);
    if (hr < 0) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x00666648));
        return 0x80004005;
    }
    return 0;
}
GP4_IMPL(0x004f6d90, FUN_004f6d90, "thiscall(ptr[0x100]:{0xe8:ptr[0x10]:{8:ptr[16]:com=IDirect3DDevice8}}, ptr[0x10]:bytes) -> i32; allocfail=1; files={*:buf[0x24]:{0:u32{=0xfffe0101}, 4:u32{=0x1}, 8:u32{=0x800f0000}, 0xc:u32{=0x90e40000}, 0x10*5/4:u32{=0xffff}}}")
