#include <gp4/gp4.h>

typedef void*(__stdcall* CreateFileA_t)(const char*, uint32_t, uint32_t, void*, uint32_t, uint32_t, void*);
typedef int(__stdcall* CloseHandle_t)(void*);
typedef int32_t(__stdcall* RegOpenKeyExA_t)(void*, const char*, uint32_t, uint32_t, void**);
typedef int32_t(__stdcall* RegQueryValueExA_t)(void*, const char*, uint32_t*, uint32_t*, uint8_t*, uint32_t*);
typedef int32_t(__stdcall* RegCloseKey_t)(void*);

#define s_sdkMediaPath GP4_ARRAY(char, 0x00b2cf30)
#define s_noMediaPath GP4_ARRAY(char, 0x00b2d034)

// Returns the DirectX 8 SDK media directory from the registry, or an empty string.
// The key handle lives in the caller's first argument slot, as the original's frame does.
static __declspec(noinline) const char* GetDXSDKMediaPath(void*& key) {
    uint32_t type;
    uint32_t size = 0x104;
    if (GP4_IAT(RegOpenKeyExA_t, 0x005f0008)(reinterpret_cast<void*>(0x80000002), "Software\\Microsoft\\DirectX", 0,
                                             0x20019, &key) != 0) {
        return s_noMediaPath;
    }
    const int32_t result = GP4_IAT(RegQueryValueExA_t, 0x005f0014)(
        key, "DX8SDK Samples Path", nullptr, &type, reinterpret_cast<uint8_t*>(s_sdkMediaPath), &size);
    GP4_IAT(RegCloseKey_t, 0x005f0004)(key);
    if (result != 0) {
        return s_noMediaPath;
    }
    char* end = s_sdkMediaPath;
    while (*end != '\0') {
        ++end;
    }
    // Append "\Media\" (8 bytes with the terminator).
    const uint32_t head = GP4_GLOBAL(uint32_t, 0x0066d76c);
    const uint32_t tail = GP4_GLOBAL(uint32_t, 0x0066d770);
    *reinterpret_cast<uint32_t*>(end) = head;
    *reinterpret_cast<uint32_t*>(end + 4) = tail;
    return s_sdkMediaPath;
}

static __forceinline void CopyString(char* dest, const char* src) {
    char c;
    do {
        c = *src;
        *dest = c;
        ++src;
        ++dest;
    } while (c != '\0');
}

// Puts into path the file name as given if it opens, else prefixed with the SDK media directory.
// DirectX 8 SDK sample utility (dxutil).
// FUNCTION: GP4 0x0050a690
int32_t __cdecl DXUtil_FindMediaFile(char* path, const char* filename) {
    if (filename == nullptr || path == nullptr) {
        return static_cast<int32_t>(0x80070057);
    }
    CopyString(path, filename);
    const CreateFileA_t createFile = GP4_IAT(CreateFileA_t, 0x005f025c);
    void* file = createFile(path, 0x80000000, 1, nullptr, 3, 0, nullptr);
    if (file != reinterpret_cast<void*>(-1)) {
        GP4_IAT(CloseHandle_t, 0x005f0224)(file);
        return 0;
    }
    char* const dest = path;
    gp4::cdecl_<0x005db088, int>(dest, "%s%s", GetDXSDKMediaPath(reinterpret_cast<void*&>(path)), filename);
    file = createFile(dest, 0x80000000, 1, nullptr, 3, 0, nullptr);
    if (file != reinterpret_cast<void*>(-1)) {
        GP4_IAT(CloseHandle_t, 0x005f0224)(file);
        return 0;
    }
    CopyString(dest, filename);
    return static_cast<int32_t>(0x80004005);
}
GP4_IMPL(0x0050a690, DXUtil_FindMediaFile,
         "cdecl(nptr[0x240]:bytes, nptr[0x48]:{0*32/1:u8{=0x41,0x62,0x2e,0}}) -> i32; emu=skip:win32 RegOpenKeyExA")
