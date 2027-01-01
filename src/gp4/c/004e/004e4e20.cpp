#include <gp4/gp4.h>

#pragma pack(push, 1)
struct CashEvent {
    int32_t Type;
    int32_t Unknown04[5];
    int32_t Unknown18;
    int32_t Unknown1C;
    uint8_t Unknown20;
    uint8_t Unknown21[3];
};
struct CashEventSource {
    uint8_t Unknown00[0xc];
    void* Queue0C;
};
#pragma pack(pop)

typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t size);
typedef void(__stdcall* OutputDebugStringA_t)(const char*);

// Triggers the CASH reset event (type 0x12). A failed allocation is not handled: the original
// then writes through the null pointer.
// FUNCTION: GP4 0x004e4e20
int __fastcall FUN_004e4e20(CashEventSource* self, void* /*edx*/) {
    CashEvent* event = (CashEvent*)GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, 0x24);
    if (event) {
        event->Type = 0;
        for (int i = 0; i < 5; i++) event->Unknown04[i] = 0;
        event->Unknown18 = -1;
        event->Unknown1C = -1;
        event->Unknown20 = 0;
    }
    event->Type = 0x12;
    if (gp4::thiscall_<0x004e4550, int>(self->Queue0C, event) != 0) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x00663a20));
        return 0x80004005;
    }
    return 0;
}
GP4_IMPL(0x004e4e20, FUN_004e4e20, "thiscall(ptr[0x20]:{*bytes, 0xc:ptr[0x20]:{*bytes, 4:ptr[0x100]:bytes, 8:i32[0..40], 0xc:i32[0..40]}}) -> i32")
