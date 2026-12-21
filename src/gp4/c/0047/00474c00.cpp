#include <gp4/gp4.h>

typedef void* (__stdcall *GetProcessHeap_t)(void);
typedef void* (__stdcall *HeapAlloc_t)(void*, uint32_t, uint32_t);
typedef int (__stdcall *HeapFree_t)(void*, uint32_t, void*);

// Widens the NUL-terminated byte string (terminator included) to a temporary wide buffer, passes it to 0x00472fc0
// and frees it.
// FUNCTION: GP4 0x00474c00
void __fastcall FUN_00474c00(void* self, void* /*edx*/, int a, int b, int c, const uint8_t* str, int e) {
    const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x5f02a4);
    const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x5f02a0);
    int n = 0;
    while (str[n] != 0) n++;
    n++;
    uint16_t* buf = (uint16_t*)GP4_IAT(HeapAlloc_t, 0x5f02a8)(getHeap(), 0, n * 2);
    for (int i = 0; i < n; i++) buf[i] = str[i];
    gp4::thiscall_<0x00472fc0, int>(self, a, b, c, (int)buf, e);
    heapFree(getHeap(), 0, buf);
}
GP4_IMPL(0x00474c00, FUN_00474c00, "thiscall(ptr[0x1000]:{*bytes, 0x24:f32{=0.25,0.5,1.0,2.0}, 0x28:f32{=0.25,0.5,1.0,2.0}, 0x68*0x101/4:ptr[0x14]:{0:u8[0..3],4:f32[-100..100],8:f32[-100..100],0xc:f32[-100..100],0x10:f32[-100..100]}, 0x47c:u8{=0,1}, 0x47d:u8{=0,1}, 0x489:u8{=0,1}, 0x498:u8{=0}, 0x49a:u8{=0,1}, 0x5cc:i32[0..0x14], 0x5d4:ptr[0x8000]:bytes, 0x5dc:u32{=0,0xffffffff}, 0x5ec*20/0x10:u8{=0}, 0x5ed*20/0x10:u8{=0}, 0x5ee*20/0x10:u8{=0,1}, 0x740*20/0x10:u8{=0}, 0x741*20/0x10:u8{=0}, 0x742*20/0x10:u8{=0,1}, 0x894*20/0x10:u8{=0}, 0x895*20/0x10:u8{=0}, 0x896*20/0x10:u8{=0,1}, 0x9e8*20/0x10:u8{=0}, 0x9e9*20/0x10:u8{=0}, 0x9ea*20/0x10:u8{=0,1}, 0x720*4/0x154:i32[0..0x14], 0x728*4/0x154:ptr[0x8000]:bytes, 0x730*4/0x154:u32{=0,0xffffffff}}, f32[-500..500], f32[-500..500], i32, ptr[0x40]:u8{=0,0,0x41,0x62,0x63,0x20}, i32{=0,1}) -> void")
