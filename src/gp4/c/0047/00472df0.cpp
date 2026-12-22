#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef int(__stdcall* HeapFree_t)(void*, uint32_t, void*);

#pragma pack(push, 1)
struct Mgr_00472df0 {
    uint8_t Unknown00[4];
    void* Slots04;
};
struct Rec_00472df0 {
    void* Buf00;
    uint8_t Unknown04[0x150];
};
struct Obj_00472df0 {
    void** Items00[4];
    int Handles10[4];
    uint8_t Flag20;
    uint8_t Unknown21[0x47];
    void* Bufs68[0x100];
    uint8_t Unknown468[0];
};
#pragma pack(pop)

typedef void(__stdcall* Release_t)(void*);

// HeapFree(GetProcessHeap(), 0, block), the GetProcessHeap slot read at each call.
static __declspec(noinline) void FreeBlock(HeapFree_t heapFree, void* block) {
    heapFree(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, block);
}

// TextObject_ReleaseHandles body over a raw layout: the object is larger than the fixed part above.
// FUNCTION: GP4 0x00472df0
void __fastcall TextObject_ReleaseHandles(uint8_t* self, void* /*edx*/) {
    const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x005f02a0);
    int count = *(int*)(self + 0x468);
    int i = 0;
    if (count + 1 > 0) {
        Rec_00472df0* rec = (Rec_00472df0*)(self + 0x5d8);
        do {
            FreeBlock(heapFree, rec->Buf00);
            i++;
            rec = (Rec_00472df0*)((uint8_t*)rec + 0x154);
        } while (i < *(int*)(self + 0x468) + 1);
    }
    void*** items = (void***)self;
    int* handles = (int*)(self + 0x10);
    Mgr_00472df0* mgr = *(Mgr_00472df0**)(self + 0x474);
    i = 0;
    if (self[0x20] == 0) {
        if (*(int*)(self + 0x468) > 0) {
            do {
                if (items[i] != nullptr) {
                    gp4::thiscall_<0x00451220, int>(mgr->Slots04, handles[i]);
                    handles[i] = -1;
                    items[i] = nullptr;
                }
                i++;
            } while (i < *(int*)(self + 0x468));
        }
    } else if (*(int*)(self + 0x468) > 0) {
        do {
            void*** o = (void***)items[i];
            if (o != nullptr) {
                ((Release_t)(*o)[2])(o);
            }
            i++;
        } while (i < *(int*)(self + 0x468));
    }
    void** p = (void**)(self + 0x68);
    for (int n = 0x100; n != 0; n--, p++) {
        if (*p != nullptr) {
            FreeBlock(heapFree, *p);
            *p = nullptr;
        }
    }
    gp4::thiscall_<0x0044f350, int>(mgr->Slots04, self + 0x470);
}
GP4_IMPL(0x00472df0, TextObject_ReleaseHandles, "thiscall(ptr[0x9f0]:{0x20:u8{=0,1}, 0x468:i32[-1..2], 0*2/4:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0}}}, 0x10*2/4:i32{=-1,0,1}, 0x68*256/4:nptr[16]:bytes, 0x5d8*3/0x154:nptr[16]:bytes, 0x470:u32{=0,0x00a80100,0x00a80200,0x00a80400}, 0x474:ptr[0x10]:{4:ptr[0xbc0]:{0x24:ptr[0xa0]:{0*2/0x4c:u32{=0,1,2}, 4*2/0x4c:nptr[0x10]:bytes, 0x38*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x40*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x44*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}}, 0xb80:u32{=0,1,2,3}, 0xb90:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}}}}}) -> void; gfields={0x00a80000*0x500/1:u8, 0x00a80100:u32{=0x00a80300}, 0x00a80200:u32{=0x00a80300}, 0x00a80308:u32{=0x0046b3c0}}")
