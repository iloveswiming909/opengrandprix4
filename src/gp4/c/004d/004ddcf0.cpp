#include <gp4/gp4.h>
#include <string.h>

#pragma pack(push, 1)
struct Unknown_4ddcf0 {
    int32_t Unknown00;
    int32_t Unknown04;
    void* Unknown08;
    void* Unknown0c;
    uint8_t Unknown10;
    uint8_t Unknown11[0x28 - 0x11];
    float Matrix28[4][4];
    float Vector68[3];
    uint8_t Unknown74;
    uint8_t Unknown75[3];
    int32_t Unknown78;
    int32_t Unknown7c;
    uint8_t Unknown80;
    uint8_t Unknown81;
    uint8_t Unknown82;
    uint8_t Unknown83;
    void* Unknown84;
    void** Unknown88;
    void* Unknown8c;
    void* Unknown90;
    void* Unknown94;
    void* Unknown98;
    int32_t Unknown9c;
};
#pragma pack(pop)

typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void*, uint32_t, uint32_t);

#define DAT_00a94c18 GP4_GLOBAL(void*, 0x00a94c18)
#define DAT_00a94e58 GP4_GLOBAL(float, 0x00a94e58)
#define DAT_00a94e5c GP4_GLOBAL(float, 0x00a94e5c)
#define g_bCrewSys_TeamPitCrewMode GP4_GLOBAL(uint8_t, 0x00aa1b54)

// FUNCTION: GP4 0x004ddcf0
void __fastcall FUN_004ddcf0(Unknown_4ddcf0* self, void* /*edx*/, int32_t a, int32_t b, int32_t c, uint8_t d) {
    self->Unknown78 = a;
    self->Unknown7c = b;
    self->Unknown9c = c;
    self->Unknown74 = d;
    self->Unknown80 = 0;
    self->Unknown81 = 0;
    self->Unknown82 = 0;
    self->Unknown8c = 0;
    self->Unknown98 = 0;
    self->Unknown94 = 0;
    self->Unknown88 = 0;
    self->Unknown84 = 0;
    DAT_00a94c18 = 0;
    if (g_bCrewSys_TeamPitCrewMode) {
        DAT_00a94e5c = 0.0f;
        if (self->Unknown74) {
            DAT_00a94e58 = 1.0f;
        } else {
            DAT_00a94e58 = -1.0f;
        }
    } else {
        DAT_00a94e58 = 0.0f;
        DAT_00a94e5c = 1.0f;
    }
    self->Vector68[0] = 0.0f;
    self->Vector68[1] = 0.0f;
    self->Vector68[2] = 0.0f;
    memset(self->Matrix28, 0, sizeof(self->Matrix28));
    self->Matrix28[3][3] = 1.0f;
    self->Matrix28[2][2] = 1.0f;
    self->Matrix28[1][1] = 1.0f;
    self->Matrix28[0][0] = 1.0f;

    const GetProcessHeap_t getProcessHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x005f02a8);
    self->Unknown8c = heapAlloc(getProcessHeap(), 0, 0x2d0);
    self->Unknown90 = heapAlloc(getProcessHeap(), 0, 0x2c0);
    self->Unknown98 = heapAlloc(getProcessHeap(), 0, 0xb0);
    self->Unknown94 = heapAlloc(getProcessHeap(), 0, 0xb0);
    self->Unknown84 = heapAlloc(getProcessHeap(), 0, 0x5a);
    self->Unknown88 = (void**)heapAlloc(getProcessHeap(), 0, 0x168);
    memset(self->Unknown84, 0, 0x5a);
    for (int i = 0; i < 90; i++) {
        self->Unknown88[i] = heapAlloc(getProcessHeap(), 0, 0x5a);
        memset(self->Unknown88[i], 0, 0x5a);
    }
    self->Unknown04 = 0;
    self->Unknown00 = 60;
    self->Unknown08 = heapAlloc(getProcessHeap(), 0, 0xf0);
    self->Unknown0c = heapAlloc(getProcessHeap(), 0, self->Unknown00 * 8);
    void* object = heapAlloc(getProcessHeap(), 0, 0x14);
    DAT_00a94c18 = object;
    gp4::thiscall_<0x004e8a10, int>(object, 100, 0x18);
    self->Unknown10 = 0;
    gp4::thiscall_<0x004debd0, void>(self, 0);
}
GP4_IMPL(0x004ddcf0, FUN_004ddcf0, "thiscall(ptr[0x100]:bytes, i32, i32, i32, i32) -> void; globals=fuzz:i32; gfields={0x00aa1b54:u8{=0,1}}")
