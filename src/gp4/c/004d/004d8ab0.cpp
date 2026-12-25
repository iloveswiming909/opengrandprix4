#include <gp4/gp4.h>

#define trackIndex GP4_GLOBAL(int32_t, 0x007ad894)
#define DAT_00a96a80 GP4_GLOBAL(uint8_t, 0x00a96a80)

typedef void* (__stdcall *GetProcessHeap_t)(void);
typedef void* (__stdcall *HeapAlloc_t)(void*, uint32_t, uint32_t);

#pragma pack(push, 1)
struct Unknown_004d8ab0 {
    int32_t Mode00;
    uint8_t Unknown04[0x68];
    void* Buffer6c;
};
#pragma pack(pop)

// FUNCTION: GP4 0x004d8ab0
int32_t __fastcall FUN_004d8ab0(Unknown_004d8ab0* self, void* /*edx*/, const char* base, int32_t mode) {
    bool monaco = trackIndex == 6;
    DAT_00a96a80 = 0;
    self->Mode00 = mode;
    char script[0x50];
    char path[0x50];
    switch (mode) {
    case 5:
    case 0x80:
        gp4::cdecl_<0x005db088, int>(path, "%sRace\\", base);
        gp4::cdecl_<0x005db088, int>(script, "SceneScripts\\NormalChange.ssc");
        break;
    default:
        gp4::cdecl_<0x005db088, int>(path, "%sQualifying\\", base);
        if (monaco) {
            gp4::cdecl_<0x005db088, int>(script, "SceneScripts\\MonacoChange.ssc");
        } else {
            gp4::cdecl_<0x005db088, int>(script, "SceneScripts\\NormalChange.ssc");
        }
        break;
    }
    gp4::thiscall_<0x004db9c0, int>(self, path, script);
    self->Buffer6c = GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, 0x14);
    gp4::thiscall_<0x004e8a10, int>(self->Buffer6c, 0x168, 0x40);
    return 0;
}
GP4_IMPL(0x004d8ab0, FUN_004d8ab0, "thiscall(ptr[0x100]:bytes, u32{=0x0064a0c8}, i32{=0,1,5,0x80}) -> i32; gfields={0x007ad894:u32{=0,6}}")
