#include <gp4/gp4.h>
#include <gp4/x87.h>

typedef void*(__stdcall* GetProcessHeap_t)(void);
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);

#pragma pack(push, 1)
struct Object_004e1830 {
    uint8_t Unknown00[4];
    int32_t Unknown04;
    int32_t Unknown08;
    int32_t Unknown0c;
    int32_t Unknown10;
    uint8_t Unknown14[4];
    int32_t Count18;
    uint32_t* Block1c;
    uint32_t Unknown20;
    uint32_t Unknown24;
    uint8_t Unknown28[8];
    float Unknown30;
    float Unknown34;
    uint8_t Unknown38[8];
    int32_t Count40;
    void* Block44;
    uint32_t* Block48;
    void* Block4c;
};
#pragma pack(pop)

// FUNCTION: GP4 0x004e1830
void __stdcall FUN_004e1830(Object_004e1830* self, uint32_t value, int32_t index)
{
    const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x005f02a8);
    float m[16];

    if (self->Block1c == 0) {
        self->Block1c = (uint32_t*)heapAlloc(getHeap(), 0, 4);
    }
    self->Count18 = 1;
    self->Block1c[0] = value;

    m[0] = -self->Unknown34;
    m[1] = 0.0f;
    m[2] = self->Unknown30;
    m[3] = 0.0f;
    m[4] = 0.0f;
    m[5] = 1.0f;
    m[6] = 0.0f;
    m[7] = 0.0f;
    m[8] = -self->Unknown30;
    m[9] = 0.0f;
    m[10] = -self->Unknown34;
    m[11] = 0.0f;
    m[12] = 0.0f;
    m[13] = 0.0f;
    m[14] = 0.0f;
    m[15] = 1.0f;

    self->Count40 = 1;
    self->Block48 = (uint32_t*)heapAlloc(getHeap(), 0, 8);
    self->Block44 = heapAlloc(getHeap(), 0, self->Count40 << 2);
    self->Block4c = heapAlloc(getHeap(), 0, self->Count40 << 5);
    self->Block48[0] = self->Unknown20;
    self->Block48[1] = self->Unknown24;
    gp4::stdcall_<0x0055d941, int>(self->Block4c, (float*)m);
    self->Unknown10 = self->Unknown0c + 1;
    self->Unknown08 = index * 100000 + self->Unknown04;
}
GP4_IMPL(0x004e1830, FUN_004e1830, "stdcall(ptr[0x58]:{0x1c:nptr[0x10]:bytes, 0x30:f32, 0x34:f32}, i32, i32) -> void")
