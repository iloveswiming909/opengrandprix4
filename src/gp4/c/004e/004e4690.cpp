#include <gp4/gp4.h>

typedef void* (__stdcall* GetProcessHeap_t)();
typedef int32_t (__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);

#pragma pack(push, 1)
struct Unknown_00a539bc {
    uint8_t Unknown00[0x16c];
    int32_t Field16c;
    int32_t Field170;
    uint8_t Unknown174[0x640 - 0x174];
    void* Field640;
    void* Field644;
};
#pragma pack(pop)

#define DAT_00a539bc GP4_GLOBAL(Unknown_00a539bc*, 0x00a539bc)

// Reads a count and then per-item tokens from the stream with fscanf, appends each token to the
// given suffix string, converts the result with 0x004fb810, looks it up with 0x004fb960 (with a
// fallback table), frees the conversion, and passes the result to 0x004e47f0 on this.
// FUNCTION: GP4 0x004e4690
int32_t __fastcall FUN_004e4690(void* self, void* /*edx*/, void* stream, char* suffix) {
    char token[256];
    char buf[256];
    int32_t count = 0x7fffffff;
    gp4::cdecl_<0x005dd16e, int32_t>((int)stream, (int)(const char*)0x00642998, (int)&count);
    int32_t i = 0;
    if (0 < count) {
        const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x005f02a0);
        const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
        do {
            gp4::cdecl_<0x005dd16e, int32_t>((int)stream, (int)(const char*)0x0063e910, (int)token);
            char* src = suffix;
            char* dst = buf;
            char c;
            do {
                c = *src++;
                *dst++ = c;
            } while (c != '\0');
            char* end = buf;
            while (*end != '\0') {
                end++;
            }
            char* tok = token;
            char tc;
            do {
                tc = *tok++;
                *end++ = tc;
            } while (tc != '\0');
            uint32_t mem = gp4::stdcall_<0x004fb810, uint32_t>(buf);
            int32_t result = gp4::stdcall_<0x004fb960, int32_t>(DAT_00a539bc->Field640, DAT_00a539bc->Field16c, mem);
            if (result == -1) {
                result = gp4::stdcall_<0x004fb960, int32_t>(DAT_00a539bc->Field644, DAT_00a539bc->Field170, mem);
                result += 0xfa;
            }
            heapFree(getHeap(), 0, (void*)mem);
            int32_t r = gp4::thiscall_<0x004e47f0, int32_t>(self, buf, result);
            if (r != 0) {
                return (int32_t)0x80004005;
            }
            i++;
        } while (i < count);
    }
    return 0;
}
GP4_IMPL(0x004e4690, FUN_004e4690, "thiscall(ptr[0x20]:{0:i32[0..4],4:ptr[0x800]:u32{=0},8:ptr[0x800]:u32{=0}}, ptr[0x60]:{0:ptr[0x40]:{0:u32{=0x2e412030,0x2e412031,0x2e412032},4:u32{=0x202e4220}},4:u32{=8},8:ptr[0x40]:{0:u32{=0x2e412030,0x2e412031,0x2e412032},4:u32{=0x202e4220}},0xc:u32{=0x9},0x10:u32{=0},0x18:u32{=0x1000}}, ptr[0x10]:{0:u32{=0x00005c41,0x00005c42,0x00005c43,0x00005c44}}) -> i32; gfields={0x00a539bc:ptr[0x648]:{0x16c:i32[1..2],0x170:i32[1..2],0x640:ptr[0x40]:{0*4/4:ptr[0x10]:{0:u32{=0x00000041,0x00000042,0x00000058}}},0x644:ptr[0x40]:{0*4/4:ptr[0x10]:{0:u32{=0x00000041,0x00000042,0x00000059}}}}}")
