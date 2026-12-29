#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_483110 {
    uint8_t* Dst;              // 0x00 output byte map, Rows*Cols bytes
    uint8_t Unknown04[0x7c];
    int32_t Rows;              // 0x80
    int32_t Cols;              // 0x84
};
#pragma pack(pop)

typedef void* (__stdcall *GetProcessHeap_t)(void);
typedef void* (__stdcall *HeapAlloc_t)(void* heap, uint32_t flags, uint32_t size);
typedef int (__stdcall *HeapFree_t)(void* heap, uint32_t flags, void* mem);

// FUNCTION: GP4 0x00483110
int __fastcall FUN_00483110(Unknown_483110* self, void* /*edx*/) {
    const GetProcessHeap_t getProcessHeap = GP4_IAT(GetProcessHeap_t, 0x5f02a4);
    const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x5f02a8);
    const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x5f02a0);
    uint8_t* dst = self->Dst;
    uint8_t* m32 = (uint8_t*)heapAlloc(getProcessHeap(), 0, 0x400);
    uint8_t* m64 = (uint8_t*)heapAlloc(getProcessHeap(), 0, 0x1000);
    uint8_t* m128 = (uint8_t*)heapAlloc(getProcessHeap(), 0, 0x4000);
    uint8_t* m256 = (uint8_t*)heapAlloc(getProcessHeap(), 0, 0x10000);
    uint8_t* m512 = (uint8_t*)heapAlloc(getProcessHeap(), 0, 0x40000);
    gp4::thiscall_<0x00483660, int>(self, (int)m32, 1, 0);
    gp4::thiscall_<0x00483660, int>(self, (int)m64, 2, 0);
    gp4::thiscall_<0x00483660, int>(self, (int)m128, 3, 0);
    gp4::thiscall_<0x00483660, int>(self, (int)m256, 4, 0);
    gp4::thiscall_<0x00483660, int>(self, (int)m512, 5, 0);
    for (int r = 0; r < self->Rows; r++) {
        for (int c = 0; c < self->Cols; c++) {
            uint8_t v = m32[(r % 32) * 32 + (c % 32)] / 24;
            v += m64[(r % 64) * 64 + (c % 64)] >> 4;
            v += m128[(r % 128) * 128 + (c % 128)] >> 3;
            v += m256[(r % 256) * 256 + (c % 256)] >> 2;
            v += m512[(r % 512) * 512 + (c % 512)] >> 1;
            *dst++ = v;
        }
    }
    heapFree(getProcessHeap(), 0, m512);
    heapFree(getProcessHeap(), 0, m256);
    heapFree(getProcessHeap(), 0, m128);
    heapFree(getProcessHeap(), 0, m64);
    heapFree(getProcessHeap(), 0, m32);
    return 1;
}
GP4_IMPL(0x00483110, FUN_00483110, "thiscall(ptr[0x100]:{0:ptr[0x42080]:bytes, 0x80:i32{=520,9}, 0x84:i32{=520,9}, 0x88:i32}) -> i32; maxinsn=2000000000; wall=3600")
