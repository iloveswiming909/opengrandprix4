#include <gp4/gp4.h>

typedef void(__stdcall* CriticalSectionFn_t)(void* cs);
typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);

// Once, under a lock created on first use: creates the 111 pools of 0x200 entries
// (0x3000 bytes each) with zero used counts.
// FUNCTION: GP4 0x0046b840
void __cdecl FUN_0046b840() {
    const uint8_t lockReady = GP4_GLOBAL(uint8_t, 0x00a49236);
    if (lockReady == 0) {
        GP4_IAT(CriticalSectionFn_t, 0x005f026c)(GP4_ARRAY(uint8_t, 0x00a4921c));
        GP4_GLOBAL(uint8_t, 0x00a49236) = 1;
    }
    GP4_IAT(CriticalSectionFn_t, 0x005f0270)(GP4_ARRAY(uint8_t, 0x00a4921c));
    if (GP4_GLOBAL(uint8_t, 0x00a49235) == 0) {
        const uint8_t done = GP4_GLOBAL(uint8_t, 0x00a49234);
        GP4_GLOBAL(uint8_t, 0x00a49235) = 1;
        if (done == 0) {
            const GetProcessHeap_t getProcessHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
            const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x005f02a8);
            GP4_GLOBAL(uint8_t, 0x00a49234) = 1;
            for (int i = 0; i < 0x6f; ++i) {
                GP4_ARRAY(uint32_t, 0x00a49058)[i] = 0x200;
                GP4_ARRAY(uint32_t, 0x00a48cd8)[i] = 0;
                GP4_ARRAY(void*, 0x00a48e98)[i] = heapAlloc(getProcessHeap(), 0, 0x3000);
            }
        }
    }
    GP4_IAT(CriticalSectionFn_t, 0x005f0268)(GP4_ARRAY(uint8_t, 0x00a4921c));
}
GP4_IMPL(0x0046b840, FUN_0046b840, "cdecl() -> void; gfields={0x00a49234:u8{=0,1}, 0x00a49235:u8{=0,1}, 0x00a49236:u8{=0,1}}")
