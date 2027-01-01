#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef int(__stdcall* HeapFree_t)(void*, uint32_t, void*);
typedef void*(__stdcall* HeapAlloc_t)(void*, uint32_t, uint32_t);

#pragma pack(push, 1)
struct Item20_004666e0 { uint8_t Unknown00[0x20]; };
struct Item114_004666e0 { uint8_t Unknown00[0x114]; };
struct Self_004666e0 {
    uint8_t Unknown00[0x138];
    void* Buf138;
    uint8_t Unknown13c[0x34];
    int Count170;
    void* Buf174;
    int Count178;
    Item20_004666e0* Items17c;
    int Count180;
    Item114_004666e0* Items184;
    uint8_t Unknown188[0x14];
    uint8_t Flag19c;
};
#pragma pack(pop)

// FUNCTION: GP4 0x004666e0
void __fastcall FUN_004666e0(Self_004666e0* self, void* /*edx*/, int count1, int count2, int flag) {
    self->Flag19c = (uint8_t)flag;
    gp4::thiscall_<0x00466820, void>(self);
    const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x005f02a0);
    const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    if (self->Count170 != 0) {
        void* p = self->Buf174;
        self->Count170 = 0;
        heapFree(getHeap(), 0, p);
        self->Buf174 = nullptr;
    }
    if (self->Buf138 != nullptr) {
        heapFree(getHeap(), 0, self->Buf138);
        self->Buf138 = nullptr;
    }
    self->Count178 = count1;
    Item20_004666e0* a = (Item20_004666e0*)GP4_IAT(HeapAlloc_t, 0x005f02a8)(getHeap(), 0, count1 << 5);
    if (a != nullptr) {
        Item20_004666e0* it = a;
        if (count1 - 1 >= 0) {
            int n = count1;
            do {
                gp4::thiscall_<0x00459730, uint32_t>(it);
                ++it;
            } while (--n != 0);
        }
    } else {
        a = nullptr;
    }
    self->Items17c = a;
    self->Count180 = count2;
    Item114_004666e0* b = (Item114_004666e0*)GP4_IAT(HeapAlloc_t, 0x005f02a8)(getHeap(), 0, count2 * 0x114);
    if (b != nullptr) {
        Item114_004666e0* it = b;
        if (count2 - 1 >= 0) {
            int n = count2;
            do {
                gp4::thiscall_<0x00459770, int>(it);
                ++it;
            } while (--n != 0);
        }
        self->Items184 = b;
    } else {
        self->Items184 = nullptr;
    }
}
GP4_IMPL(0x004666e0, FUN_004666e0, "thiscall(ptr[0x1a8]:{4:ptr[0x1b0]:{0x1ac:ptr[0x10]:{4:ptr[0xbc0]:{0xb80:u32{=0,1,2,3}, 0xb84:u32[0..3], 0xba0:u32[0..8], 0xba8:ptr[0x80]:{4*8/12:u32[1..3]}, 0xb90:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}}, 0xb94:ptr[0x40]:{8:u32{=0,0x00a58b88}, 0x14:u32{=0,0x00a58b88}, 0x20:u32{=0,0x00a58b88}}}, 8:ptr[0x10]:{0:ptr[0x200]:{0x138:u32{=0x005a82a0}}}}}, 0x130:nptr[8]:{0:ptr[0x10]:{8:u32{=0x005a82b0}}}, 0x134:nptr[8]:{0:ptr[0x10]:{8:u32{=0x005a82b0}}}, 0x138:nptr[16]:bytes, 0x13c:u32{=0,0x00a80100,0x00a80200}, 0x140:u32{=0,0x00a58b88}, 0x144:i32{=-1,3}, 0x160:nptr[16]:bytes, 0x170:u32{=0,1}, 0x174:nptr[16]:bytes}, i32[0..4], i32[0..4], i32) -> void; gfields={0x00a80000*0x500/1:u8, 0x00a80100:u32{=0x00a80300}, 0x00a80200:u32{=0x00a80300}, 0x00a80308:u32{=0x0046b3c0}, 0x00a58b88:u32{=0x00a80300}}; allocfail=2; model=0x459730+0x459770+0x466820")
