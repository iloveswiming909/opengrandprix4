#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004fc2b0 {
    uint8_t Unknown00[0xc];
    int32_t RecSetupIndex0c;
    uint8_t Unknown10[0x16c];
    int32_t Count17c;
    uint8_t Unknown180[3];
    uint8_t Flag183;
    uint8_t Unknown184[8];
    int32_t Field18c;
    int32_t Field190;
    void* Object194;
    uint8_t Unknown198[0x4b0];
    char** Names648;
    char** Files64c;
};
#pragma pack(pop)

typedef void* (__stdcall* GetProcessHeap_t)();
typedef void* (__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);
typedef void (__stdcall* OutputDebugStringA_t)(const char* text);

static __forceinline void CopyPath_004fc2b0(char* dst, const char* dir, const char* name) {
    char c;
    do {
        c = *dir++;
        *dst++ = c;
    } while (c != '\0');
    dst--;
    do {
        c = *name++;
        *dst++ = c;
    } while (c != '\0');
}

static __forceinline bool NameIs_004fc2b0(const char* a, const char* b, int n) {
    for (int i = 0; i < n; i++) {
        if (a[i] != b[i]) {
            return false;
        }
    }
    return true;
}

// FUNCTION: GP4 0x004fc2b0
int32_t __fastcall FUN_004fc2b0(Unknown_004fc2b0* self, void* /*edx*/, int32_t stream, const char* dir) {
    char name[0x100];
    char path[0x100];

    gp4::cdecl_<0x005dd16e, int32_t>(stream, 0x00642998, (int32_t)&self->Count17c);
    const GetProcessHeap_t getProcessHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x005f02a8);

    self->Files64c = static_cast<char**>(heapAlloc(getProcessHeap(), 0, (uint32_t)self->Count17c << 2));
    self->Names648 = static_cast<char**>(heapAlloc(getProcessHeap(), 0, (uint32_t)self->Count17c << 2));

    for (int32_t index = 0; index < self->Count17c; index++) {
        gp4::cdecl_<0x005dd16e, int32_t>(stream, 0x0063e910, (int32_t)name);
        CopyPath_004fc2b0(path, dir, name);
        self->Files64c[index] = static_cast<char*>(heapAlloc(getProcessHeap(), 0, 0x50));
        char* out = self->Files64c[index];
        const char* in = path;
        char c;
        do {
            c = *in++;
            *out++ = c;
        } while (c != '\0');
        self->Names648[index] = gp4::stdcall_<0x004fb810, char*>(self->Files64c[index]);
        if (NameIs_004fc2b0(self->Names648[index], GP4_ARRAY(const char, 0x00666da8), 0xe)) {
            self->RecSetupIndex0c = index;
        }
    }

    self->Object194 = heapAlloc(getProcessHeap(), 0, 0x54);
    gp4::thiscall_<0x004df930, int32_t>(self->Object194, self->Count17c, 0x12c,
                                        self->Field18c, self->Field190, self->Flag183,
                                        self->RecSetupIndex0c);
    const uint32_t isFourteen = GP4_GLOBAL(uint32_t, 0x007ad894) == 0xe ? 1u : 0u;
    const int32_t result = gp4::thiscall_<0x004e0dc0, int32_t>(self->Object194, stream, (int32_t)dir, (int32_t)isFourteen);
    if (result != 0) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x00666d84));
        return (int32_t)0x80004005;
    }
    return 0;
}
GP4_IMPL(0x004fc2b0, FUN_004fc2b0, "thiscall(u32{=0x00a539bc}, ptr[0x60]:{0:ptr[0x200]:{0:u32{=0x20202030,0x20202031,0x20202032},4:u32{=0x3030736d},8:u32{=0x6365725f},12:u32{=0x75746573},16:u32{=0x78782e70},20:u32{=0x746f2020},24:u32{=0x2e726568},28:u32{=0x20207979},32:u32{=0x7a7a7a7a},36:u32{=0x207a7a2e}},4:u32{=40},8:ptr[0x200]:bytes,0xc:u32{=9},0x10:u32{=1},0x18:u32{=0x1000}}, ptr[0x10]:{0:u32{=0x00005c44}}) -> i32; gfields={0x00a539bc:u32{=0x00a539bc},0x00a539c8:i32[-1..2],0x00a53b38:i32[0..3],0x00a53b3f:u8{=0,1},0x00a53b48:i32[0..3],0x00a53b4c:i32[0..3],0x007ad894:u32{=0xe,1}}")
