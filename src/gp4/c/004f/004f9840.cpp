#include <gp4/gp4.h>

typedef void* (__stdcall* GetProcessHeap_t)(void);
typedef void* (__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);
typedef int (__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);
typedef void (__stdcall* OutputDebugStringA_t)(const char* text);

#pragma pack(push, 1)
struct Unknown_004f9840 {
    uint8_t Flag00;          // set while (re)initialising, cleared at the end
    uint8_t Unknown01[0x2f];
    int32_t Count30;         // element count for the two dword arrays at 0x620/0x624
    uint8_t Unknown34[0x20];
    int32_t Count54;         // element count for the five arrays at 0xd0..0xe0
    uint8_t Unknown58[0x78];
    int32_t* PtrD0;
    int32_t* PtrD4;
    int32_t* PtrD8;
    uint8_t* PtrDC;
    uint8_t* PtrE0;
    uint8_t UnknownE4[0x88];
    int32_t Count16c;        // element count of pointer array 0x640
    int32_t Count170;        // element count of pointer array 0x644
    uint8_t Unknown174[8];
    int32_t Count17c;        // element count of pointer arrays 0x64c and 0x648
    uint8_t Unknown180[0x14];
    void* Sub194;            // script/compiler sub-object
    void* Sub198;            // sub-object released through 0x004ea590
    uint8_t Unknown19c[0x5c];
    void* Obj1f8;            // sub-object passed to 0x004debd0/0x004dfa70
    uint8_t Unknown1fc[0x1c];
    int32_t Arg218;
    uint8_t Unknown21c[0x404];
    void* Buf620;
    void* Buf624;
    uint8_t Unknown628[0x18];
    void** Arr640;
    void** Arr644;
    void** Arr648;
    void** Arr64c;
    int32_t Arg650;
    int32_t Arg654;
};
#pragma pack(pop)

// FUNCTION: GP4 0x004f9840
int __fastcall Scripts_Reload(Unknown_004f9840* self, void* /*edx*/) {
    self->Flag00 = 1;
    if (self->Sub194 != 0) {
        gp4::thiscall_<0x004dfa70, void>(self->Sub194, self->Obj1f8, self->Arg218,
                                       self->Arg650, self->Arg654);
    }
    if (self->Sub198 != 0) {
        gp4::thiscall_<0x004ea590, void>(self->Sub198, self->Arg218);
    }
    gp4::thiscall_<0x004debd0, int>(self->Obj1f8, 0);
    if (self->Sub194 != 0 && gp4::thiscall_<0x004e35b0, int>(self->Sub194) != 0) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x006669a8));
        return (int)0x80004005;
    }
    const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x5f02a4);
    const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x5f02a8);
    const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x5f02a0);
    self->Buf620 = heapAlloc(getHeap(), 0, (uint32_t)self->Count30 << 2);
    self->Buf624 = heapAlloc(getHeap(), 0, (uint32_t)self->Count30 << 2);
    for (int32_t i = 0; i < self->Count54; i++) {
        self->PtrD8[i] = 0;
        self->PtrD0[i] = 0;
        self->PtrD4[i] = 0;
        self->PtrDC[i] = 0;
        self->PtrE0[i] = 0;
    }
    int32_t n = self->Count16c;
    void** arr = self->Arr640;
    for (int32_t i = 0; i < n; i++) {
        heapFree(getHeap(), 0, arr[i]);
    }
    if (arr != 0) {
        heapFree(getHeap(), 0, arr);
        arr = 0;
    }
    self->Arr640 = arr;
    n = self->Count170;
    arr = self->Arr644;
    for (int32_t i = 0; i < n; i++) {
        heapFree(getHeap(), 0, arr[i]);
    }
    if (arr != 0) {
        heapFree(getHeap(), 0, arr);
        arr = 0;
    }
    self->Arr644 = arr;
    n = self->Count17c;
    arr = self->Arr64c;
    for (int32_t i = 0; i < n; i++) {
        heapFree(getHeap(), 0, arr[i]);
    }
    if (arr != 0) {
        heapFree(getHeap(), 0, arr);
        arr = 0;
    }
    self->Arr64c = arr;
    n = self->Count17c;
    arr = self->Arr648;
    for (int32_t i = 0; i < n; i++) {
        heapFree(getHeap(), 0, arr[i]);
    }
    if (arr != 0) {
        heapFree(getHeap(), 0, arr);
        arr = 0;
    }
    self->Arr648 = arr;
    self->Flag00 = 0;
    return 0;
}
GP4_IMPL(0x004f9840, Scripts_Reload,
         "thiscall(ptr[0x660]:{*bytes, 0x30:i32[0..8], 0x54:i32{=0,0xffffffff,1,2}, 0xd0:ptr[0x10]:bytes, 0xd4:ptr[0x10]:bytes, 0xd8:ptr[0x10]:bytes, 0xdc:ptr[8]:bytes, 0xe0:ptr[8]:bytes, 0x16c:i32{=0,0xffffffff,1,2}, 0x170:i32{=0,0xffffffff,1,2}, 0x17c:i32{=0,0xffffffff,1,2}, 0x194:nptr[0x100]:{0x24:i32[0..3], 0x28:ptr[0x200]:{8*3/0x38:i32{=0}, 0x34*3/0x38:u8{=0,1}}, 0x38:ptr[0x40]:{0:i32[0..3], 4:nptr[0x140]:{0x1c:u32{=0}}, 8:i32[0..3], 12:nptr[0x140]:{0x1c:u32{=0}}, 16:i32[0..3], 20:nptr[0x140]:{0x1c:u32{=0}}, 24:i32[0..3], 28:nptr[0x140]:{0x1c:u32{=0}}}}, 0x198:nptr[0x60]:bytes, 0x1f8:ptr[0xa0]:{*bytes, 0*2/4:i32[0..100], 0x84:ptr[0x10]:bytes, 0x88:ptr[0x18]:{0:ptr[8]:bytes, 4:ptr[8]:bytes, 8:ptr[8]:bytes, 0xc:ptr[8]:bytes}, 0x8c:ptr[0x30]:bytes, 0x90:ptr[0x30]:bytes, 0x94:ptr[0x10]:bytes, 0x98:ptr[0x10]:bytes}, 0x640:ptr[0x10]:{0*4/4:ptr[8]:bytes}, 0x644:ptr[0x10]:{0*4/4:ptr[8]:bytes}, 0x648:ptr[0x10]:{0*4/4:ptr[8]:bytes}, 0x64c:ptr[0x10]:{0*4/4:ptr[8]:bytes}}) -> i32")
