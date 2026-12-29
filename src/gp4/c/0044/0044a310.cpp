#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct D3DEngine_0044a310 {
    uint32_t Vtable00;
    void* Subobject04;
    IDirect3DDevice8* Device08;
    IDirect3D8* Direct3D0c;
    int32_t Field10;
    int32_t Field14;
    int32_t Field18;
    uint8_t Unknown1c[0x518];
    int32_t LightState534[8];
    int32_t Field554;
    int32_t Unknown558;
    int32_t Field55c;
    int32_t Field560;
    int32_t Field564;
    int32_t Field568;
    int32_t Unknown56c;
    int32_t Field570;
    uint8_t Unknown574[0x1b64];
    uint32_t Field20d8;
    uint32_t Field20dc;
    uint8_t Unknown20e0[0x3c4];
    uint8_t Flag24a4;
    uint8_t Unknown24a5[3];
    void* Ptr24a8;
    uint32_t Capacity24ac;
    void* Buffer24b0;
    void* Buffer24b4;
    uint8_t Flag24b8;
    uint8_t Flag24b9;
    uint8_t Unknown24ba[2];
    int32_t Field24bc;
    uint32_t Field24c0;
    uint8_t Unknown24c4[0x600];
    uint8_t Flag2ac4;
    uint8_t Flag2ac5;
    uint8_t Unknown2ac6[2];
    uint32_t Field2ac8;
};
#pragma pack(pop)

typedef void* (__stdcall *GetProcessHeapFn)(void);
typedef void* (__stdcall *HeapAllocFn)(void*, uint32_t, uint32_t);
typedef void* (__stdcall *HeapReAllocFn)(void*, uint32_t, void*, uint32_t);

// FUNCTION: GP4 0x0044a310
int __fastcall D3DEngine_Constructor(D3DEngine_0044a310* self, void* /*edx*/, IDirect3DDevice8* device) {
    const GetProcessHeapFn getProcessHeap = GP4_IAT(GetProcessHeapFn, 0x5f02a4);
    const HeapAllocFn heapAlloc = GP4_IAT(HeapAllocFn, 0x5f02a8);
    const HeapReAllocFn heapReAlloc = GP4_IAT(HeapReAllocFn, 0x5f029c);

    self->Vtable00 = 0x005f04b8;
    self->Device08 = device;
    gp4::thiscall_<0x0044d190, int>(self, &GP4_ARRAY(const char, 0x0063e338)[0], 1);
    self->Field14 = 0x40;
    self->Field10 = 1;
    self->Field18 = 0;
    device->GetDirect3D(&self->Direct3D0c);

    self->Field20d8 = 0;
    self->Field20dc = 0;
    void* subobject = heapAlloc(getProcessHeap(), 0, 0xbb0);
    if (subobject != nullptr) {
        self->Subobject04 = reinterpret_cast<void*>(gp4::thiscall_<0x0044ed00, int>(subobject, self));
    } else {
        self->Subobject04 = nullptr;
    }

    self->Field560 = 2;
    self->Field55c = 2;
    self->Flag24a4 = 0;
    self->Ptr24a8 = nullptr;
    self->Field554 = 3;
    self->Field564 = 1;
    self->Field568 = 1;
    self->Flag24b8 = 0;
    self->Flag24b9 = 0;
    self->Buffer24b0 = nullptr;
    self->Buffer24b4 = nullptr;
    self->Capacity24ac = 0x400;
    self->Buffer24b0 = heapAlloc(getProcessHeap(), 0, 0x16000);
    if (self->Buffer24b4 == nullptr) {
        self->Buffer24b4 = heapAlloc(getProcessHeap(), 0, self->Capacity24ac * 4);
    } else {
        self->Buffer24b4 = heapReAlloc(getProcessHeap(), 0, self->Buffer24b4, self->Capacity24ac * 4);
    }
    self->Field24bc = -1;
    self->Field24c0 = 0;

    for (int i = 0; i < 8; ++i) {
        self->LightState534[i] = 0;
        self->Device08->LightEnable(i, 0);
    }

    self->Field570 = -1;
    self->Flag2ac4 = 0;
    self->Flag2ac5 = 0;
    self->Field2ac8 = 0;
    gp4::thiscall_<0x0044acb0, void>(self);
    return (int32_t)(uintptr_t)self;
}
GP4_IMPL(0x0044a310, D3DEngine_Constructor, "thiscall(ptr[0x2ad0]:bytes, ptr[16]:com=IDirect3DDevice8) -> i32; allocfail=1; wall=1800")
