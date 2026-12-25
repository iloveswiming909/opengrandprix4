#include <gp4/gp4.h>

typedef int(__stdcall* HeapFree_t)(void*, uint32_t, void*);
typedef void*(__stdcall* GetProcessHeap_t)();

#pragma pack(push, 1)
struct Context_004fae00 {
    uint32_t Unknown00;
    void* Manager04;
};
struct HeapBlock_004fae00 {
    uint8_t** Object00;
    void* Handle04;
};
struct Unknown_004fae00 {
    uint8_t Unknown000[0xc8];
    void*** Object0c8;
    void* Resource0cc;
    uint8_t Unknown0d0[0x18];
    Context_004fae00* Context0e8;
    uint8_t Unknown0ec[0x80];
    int32_t Count16c;
    int32_t Count170;
    int32_t Count174;
    uint8_t Unknown178[0xd];
    uint8_t Released185;
    uint8_t Unknown186[2];
    uint8_t* Table188;
    uint8_t* Table18c;
    uint8_t* Table190;
    uint8_t Unknown194[4];
    void* Resources198;
    uint8_t Unknown19c[0x44];
    int32_t Count1e0;
    int32_t* Handles1e4;
    int32_t* Values1e8;
    void* Memory1ec;
    uint8_t Unknown1f0[0x430];
    void* Memory620;
    void* Memory624;
    uint8_t Unknown628[4];
    HeapBlock_004fae00* Block62c;
};
#pragma pack(pop)

typedef void(__fastcall* Deleting_004fae00)(void* self, void* edx, int flags);

template <class T>
static __forceinline void Free_004fae00(T*& p, HeapFree_t heapFree, GetProcessHeap_t getHeap) {
    if (p != nullptr) {
        heapFree(getHeap(), 0, p);
        p = nullptr;
    }
}

// FUNCTION: GP4 0x004fae00
void __fastcall FUN_004fae00(Unknown_004fae00* self, void* /*edx*/) {
    gp4::thiscall_<0x004fce10, void>(self);
    const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x5f02a4);
    const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x5f02a0);
    Free_004fae00(self->Memory620, heapFree, getHeap);
    Free_004fae00(self->Memory624, heapFree, getHeap);
    if (self->Resource0cc != nullptr) {
        gp4::thiscall_<0x004e4610, void>(self->Resource0cc);
        Free_004fae00(self->Resource0cc, heapFree, getHeap);
    }
    if (self->Resources198 != nullptr) {
        gp4::thiscall_<0x004eb480, void>(self->Resources198);
        Free_004fae00(self->Resources198, heapFree, getHeap);
    }
    if (self->Handles1e4 != nullptr) {
        for (int i = 0; i < self->Count1e0; i++) {
            gp4::thiscall_<0x00451220, void>(self->Context0e8->Manager04, self->Handles1e4[i]);
            self->Values1e8[i] = 0;
        }
        Free_004fae00(self->Handles1e4, heapFree, getHeap);
        Free_004fae00(self->Values1e8, heapFree, getHeap);
    }
    if (self->Table188 != nullptr) {
        for (int i = 0; i < self->Count174; i++)
            gp4::thiscall_<0x004e8b50, void>(self->Table188 + i * 0x74, self->Context0e8);
        Free_004fae00(self->Table188, heapFree, getHeap);
    }
    if (self->Object0c8 != nullptr) {
        reinterpret_cast<Deleting_004fae00>((*self->Object0c8)[0])(self->Object0c8, nullptr, 1);
        self->Object0c8 = nullptr;
    }
    HeapBlock_004fae00* block = self->Block62c;
    if (block != nullptr) {
        if (block->Handle04 != nullptr)
            gp4::thiscall_<0x0044f350, void>(*reinterpret_cast<void**>(block->Object00 + 1), &block->Handle04);
        heapFree(getHeap(), 0, block);
        self->Block62c = nullptr;
    }
    Free_004fae00(self->Memory1ec, heapFree, getHeap);
    self->Released185 = 1;
    for (int i = 0; i < self->Count16c; i++)
        gp4::thiscall_<0x004e4040, void>(self->Table18c + i * 0x28, 0);
    for (int j = 0; j < self->Count170; j++)
        gp4::thiscall_<0x004e4040, void>(self->Table190 + j * 0x28, 1);
}
GP4_IMPL(0x004fae00, FUN_004fae00, "thiscall(ptr[0x700]:{0xc8:nptr[8]:{0:ptr[0x10]:{0:u32{=0x0046b3c0}}}, 0xcc:nptr[0x20]:{0:i32[0..4], 4:nptr[0x20]:bytes, 8:nptr[0x40]:{0*4/4:nptr[0x20]:bytes}}, 0xe8:ptr[0x10]:{4:ptr[0xba0]:{0x24:ptr[0xa0]:{0*2/0x4c:u32{=0,1,2}, 4*2/0x4c:nptr[0x10]:bytes}, 0xb80:u32{=0,1,2,3}, 0xb84:u32[0..3], 0xb90:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}}, 0xb94:ptr[0x40]:{8:u32{=0,0x00a58b88},0x14:u32{=0,0x00a58b88},0x20:u32{=0,0x00a58b88}}}}, 0x16c:i32[0..2], 0x170:i32[0..2], 0x174:i32[0..2], 0x188:nptr[0x100]:{4:i32[0..4], 0xc:nptr[8]:bytes, 0x10:nptr[0x10]:{0*4/4:nptr[8]:bytes}, 0x18:nptr[8]:bytes, 0x28:nptr[0x48]:{8*4/0x10:nptr[8]:bytes}, 0x44:nptr[8]:bytes, 0x64:u32{=0,0x00a80100,0x00a80200}, 0x68:u32{=0,0x00a58b88}}, 0x18c:ptr[0x60]:{0*2/0x28:i32[-1..8], 4*2/0x28:i32[0..9], 0x20*2/0x28:ptr[0x40]:u32{0,0x1000,0x2000}}, 0x190:ptr[0x60]:{0*2/0x28:i32[-1..8], 4*2/0x28:i32[0..9], 0x20*2/0x28:ptr[0x40]:u32{0,0x1000,0x2000}}, 0x198:nptr[0x89f4]:{0x04:i32{=-1,0,1},0x08:i32{=-1,0,1},0x20:ptr[8]:{4:ptr[0xba0]:{0xb80:u32{=0,1,2,3},0xb84:u32{=0},0xb90:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}},0xb94:ptr[0x40]:{8:u32{=0,0x00a58b88},0x14:u32{=0,0x00a58b88},0x20:u32{=0,0x00a58b88}}}},0x24:i32{=-1,0,1},0x3c:ptr[0xc0]:{0*2/0x60:nptr[0x20]:bytes,0xc*2/0x60:nptr[0x20]:bytes,0x10*2/0x60:nptr[0x20]:bytes},0x897c:ptr[0x10]:{0*2/4:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x0046b3c0,0x005a82b0}}}},0x8980:ptr[0x10]:{0*2/4:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x0046b3c0,0x005a82b0}}}},0x89e4:u32{=0x00a58b88},0x89ec:u32{=0x00a58b88}}, 0x1e0:i32[0..3], 0x1e4:nptr[0x10]:{0*4/4:i32{=-1,0,1}}, 0x1e8:ptr[0x10]:bytes, 0x1ec:nptr[8]:bytes, 0x620:nptr[8]:bytes, 0x624:nptr[8]:bytes, 0x628:nptr[0x10]:{0:ptr[0x10]:{4:ptr[0xba0]:{0xb80:u32{=0,1,2,3}, 0xb90:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}}}}, 4:nptr[8]:{0:u32{=0x00a80100,0x00a80200,0x00a80400,0}}}, 0x62c:nptr[0x10]:{0:ptr[0x10]:{4:ptr[0xba0]:{0xb80:u32{=0,1,2,3}, 0xb90:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}}}}, 4:nptr[8]:{0:u32{=0x00a80100,0x00a80200,0x00a80400,0}}}, 0x630:i32{=-1,0,1}, 0x638:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}}) -> void; gfields={0x00a80000*0x500/1:u8, 0x00a80100:u32{=0x00a80300}, 0x00a80200:u32{=0x00a80300}, 0x00a80308:u32{=0x0046b3c0}, 0x00a58b88:ptr[0x40]:{8:u32{=0x0046b3c0}}}")
