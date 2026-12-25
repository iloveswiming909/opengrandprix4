#include <gp4/gp4.h>

typedef void (__stdcall* OutputDebugStringA_t)(const char*);
typedef uint32_t (__stdcall* timeGetTime_t)(void);

#pragma pack(push, 1)
struct Unknown_004e0dc0 {
    uint8_t Unknown00[0x24];
    int32_t Count24;
};
struct Global_004e0dc0 {
    uint8_t Unknown000[0x648];
    const char** Names648;
    const char** Files64c;
};
#pragma pack(pop)

#define DAT_00a539bc GP4_GLOBAL(Global_004e0dc0*, 0x00a539bc)
#define DAT_00a94ea0 GP4_ARRAY(char, 0x00a94ea0)

static bool StrEqualsFixed(const char* text, const char* target, int length) {
    for (int i = 0; i < length; i++) {
        if (text[i] != target[i]) {
            return false;
        }
    }
    return true;
}

// FUNCTION: GP4 0x004e0dc0
int __fastcall FUN_004e0dc0(Unknown_004e0dc0* self, void* /*edx*/, int, int, char param4) {
    const OutputDebugStringA_t outputDebugStringA = GP4_IAT(OutputDebugStringA_t, 0x5f0290);
    const timeGetTime_t timeGetTime = GP4_IAT(timeGetTime_t, 0x5f036c);
    outputDebugStringA(GP4_ARRAY(const char, 0x00662bbc));
    uint32_t startTime = timeGetTime();
    for (int index = 0; index < self->Count24; index++) {
        int mode = 0;
        if (param4 != '\0') {
            const char* name = DAT_00a539bc->Names648[index];
            if (StrEqualsFixed(name, GP4_ARRAY(const char, 0x00662bac), 0xf)) {
                mode = 1;
            }
            if (StrEqualsFixed(name, GP4_ARRAY(const char, 0x00662b98), 0x12)) {
                mode = 2;
            }
            if (StrEqualsFixed(name, GP4_ARRAY(const char, 0x00662b80), 0x15)) {
                mode = 3;
            }
        }
        const char* file = DAT_00a539bc->Files64c[index];
        int result = gp4::thiscall_<0x004dfe90, int>(self, file, index, mode);
        if (result != 0) {
            outputDebugStringA(GP4_ARRAY(const char, 0x00662b50));
            outputDebugStringA(GP4_ARRAY(const char, 0x00662b48));
            outputDebugStringA(DAT_00a539bc->Files64c[index]);
            outputDebugStringA(GP4_ARRAY(const char, 0x0063e31c));
            return (int)0x80004005;
        }
    }
    uint32_t elapsed = timeGetTime() - startTime;
    gp4::cdecl_<0x005db088, int>((int)DAT_00a94ea0, (int)GP4_ARRAY(const char, 0x00662b74), (int)elapsed);
    outputDebugStringA(DAT_00a94ea0);
    return 0;
}
GP4_IMPL(0x004e0dc0, FUN_004e0dc0, "thiscall(ptr[0x30]:{0x24:i32[0..1],0x28:ptr[0xa8]:{0:u8{=0}}}, i32, i32, i32{=0,1}) -> i32; gfields={0x00a539bc:ptr[0x650]:{0x648:ptr[0x10]:{0:u32{=0x00662bac,0x00662b98,0x00662b80,0x00662b48},4:u32{=0x00662bac,0x00662b98,0x00662b80,0x00662b48},8:u32{=0x00662bac,0x00662b98,0x00662b80,0x00662b48},12:u32{=0x00662bac,0x00662b98,0x00662b80,0x00662b48}},0x64c:ptr[0x10]:{0:u32{=0x00662bac,0x00662b98,0x00662b80,0x00662b48},4:u32{=0x00662bac,0x00662b98,0x00662b80,0x00662b48},8:u32{=0x00662bac,0x00662b98,0x00662b80,0x00662b48},12:u32{=0x00662bac,0x00662b98,0x00662b80,0x00662b48}}},0x00a05c28:u32{=0},0x00a05c30:u32{=0},0x00a05c38:u32{=0}}; seed=7")
