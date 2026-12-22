#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004d8940 {
    uint8_t Unknown00[4];
    uint32_t Field04;
    uint32_t Field08;
    uint32_t Field0c;
    uint8_t Unknown10[0x20];
    uint32_t Field30;
    uint8_t Unknown34[8];
    uint32_t Field3c;
    int32_t Count40;
    void* Buf44;
    void* Buf48;
    uint32_t Size4c;
    void* Buf50;
    uint8_t Unknown54[4];
    void* Buf58;
    uint8_t Flag5c;
    uint8_t Unknown5d[3];
    void* Cursor60;
    uint32_t Field64;
    uint32_t Field68;
    uint32_t Field6c;
};
#pragma pack(pop)

typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void*, uint32_t, uint32_t);
typedef void(__stdcall* OutputDebugStringA_t)(const char*);

#define DAT_00a96a80 GP4_ARRAY(uint32_t, 0x00a96a80)
#define DAT_00a94ba4 GP4_ARRAY(uint8_t, 0x00a94ba4)

// Sets up the animation replay storage: 40000 byte stream buffer (logged), per-car tables and the 0x16-entry table.
// FUNCTION: GP4 0x004d8940
void __fastcall AnimReplay_AllocStorage(Unknown_004d8940* self, void* /*edx*/, uint32_t a, int32_t count, int32_t carCount) {
    char text[80];
    self->Field04 = a;
    self->Field3c = (uint32_t)count;
    self->Count40 = carCount;
    self->Field0c = 0x16;
    self->Field08 = 0;
    self->Field30 = 0;
    self->Buf44 = nullptr;
    self->Field6c = 0;
    self->Cursor60 = nullptr;
    self->Field64 = 0;
    self->Field68 = 0;
    self->Buf58 = nullptr;
    self->Size4c = 40000;
    gp4::cdecl_<0x005db088, int>(text, GP4_ARRAY(const char, 0x00661650), 40000);
    GP4_IAT(OutputDebugStringA_t, 0x5f0290)(text);
    const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x5f02a4);
    const HeapAlloc_t alloc = GP4_IAT(HeapAlloc_t, 0x5f02a8);
    void* buf = alloc(getHeap(), 0, self->Size4c);
    self->Buf50 = buf;
    self->Cursor60 = buf;
    self->Field64 = 0;
    self->Field68 = 0;
    self->Buf58 = alloc(getHeap(), 0, self->Count40 * 4 + 4);
    self->Flag5c = 0;
    for (int i = 0; i < 10; i++) DAT_00a96a80[i] = 0;
    gp4::cdecl_<0x004dc1d0, void>(DAT_00a94ba4);
    self->Buf44 = alloc(getHeap(), 0, self->Count40 * 0x88);
    self->Buf48 = alloc(getHeap(), 0, self->Field0c * 0xa0);
}
GP4_IMPL(0x004d8940, AnimReplay_AllocStorage, "thiscall(ptr[0x80]:bytes, i32, i32, i32[0..8]) -> void")
