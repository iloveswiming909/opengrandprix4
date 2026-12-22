#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef int(__stdcall* HeapFree_t)(void*, uint32_t, void*);

#pragma pack(push, 1)
struct Mgr_00466820 {
    uint8_t Unknown00[4];
    void* Slots04;
    void** Device08;
};
struct Owner_00466820 {
    uint8_t Unknown00[0x1ac];
    Mgr_00466820* Mgr1ac;
};
struct Obj_00466820 {
    uint8_t Unknown00[4];
    Owner_00466820* Owner04;
    uint8_t Unknown08[0x128];
    void*** Obj130;
    void*** Obj134;
    uint8_t Unknown138[4];
    int Handle13c;
    int Handle140;
    int Handle144;
    uint8_t Unknown148[0x18];
    void* Buf160;
};
#pragma pack(pop)

typedef void(__stdcall* Release_t)(void*);
typedef void(__stdcall* Slot138_t)(void*, int);

// FUNCTION: GP4 0x00466820
void __fastcall RenderBuffers_Release(Obj_00466820* self, void* /*edx*/) {
    if (self->Obj134 != nullptr) {
        void*** o = self->Obj134;
        ((Release_t)(*o)[2])(o);
        self->Obj134 = nullptr;
    }
    if (self->Obj130 != nullptr) {
        gp4::thiscall_<0x0044f050, void>(self->Owner04->Mgr1ac->Slots04, (int)self->Obj130);
        void*** o = self->Obj130;
        ((Release_t)(*o)[2])(o);
        self->Obj130 = nullptr;
    }
    if (self->Buf160 != nullptr) {
        const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x005f02a0);
        heapFree(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, self->Buf160);
        self->Buf160 = nullptr;
    }
    if (self->Handle13c != 0) {
        gp4::thiscall_<0x0044f350, int>(self->Owner04->Mgr1ac->Slots04, &self->Handle13c);
    }
    if (self->Handle140 != 0) {
        gp4::thiscall_<0x0044f3d0, int>(self->Owner04->Mgr1ac->Slots04, &self->Handle140);
    }
    if (self->Handle144 != -1) {
        void** dev = self->Owner04->Mgr1ac->Device08;
        ((Slot138_t)(*(void***)dev)[0x138 / 4])(dev, self->Handle144);
        self->Handle144 = -1;
    }
}
GP4_IMPL(0x00466820, RenderBuffers_Release, "thiscall(ptr[0x168]:{4:ptr[0x1b0]:{0x1ac:ptr[0x10]:{4:ptr[0xbc0]:{0xb80:u32{=0,1,2,3}, 0xb84:u32[0..3], 0xba0:u32[0..8], 0xba8:ptr[0x80]:{4*8/12:u32[1..3]}, 0xb90:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}}, 0xb94:ptr[0x40]:{8:u32{=0,0x00a58b88}, 0x14:u32{=0,0x00a58b88}, 0x20:u32{=0,0x00a58b88}}}, 8:ptr[0x10]:{0:ptr[0x200]:{0x138:u32{=0x005a82a0}}}}}, 0x130:nptr[8]:{0:ptr[0x10]:{8:u32{=0x005a82b0}}}, 0x134:nptr[8]:{0:ptr[0x10]:{8:u32{=0x005a82b0}}}, 0x13c:u32{=0,0x00a80100,0x00a80200}, 0x140:u32{=0,0x00a58b88}, 0x144:i32{=-1,3}, 0x160:nptr[16]:bytes}) -> void; gfields={0x00a80000*0x500/1:u8, 0x00a80100:u32{=0x00a80300}, 0x00a80200:u32{=0x00a80300}, 0x00a80308:u32{=0x0046b3c0}, 0x00a58b88:u32{=0x00a80300}}")
