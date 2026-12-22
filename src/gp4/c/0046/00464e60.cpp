#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef int(__stdcall* HeapFree_t)(void*, uint32_t, void*);

#pragma pack(push, 1)
struct Obj_00464e60 {
    const void* Vtable00;
    uint8_t Unknown04[0x130];
    void* Buf134;
    void* Buf138;
    uint8_t Unknown13c[0x34];
    int Flag170;
    void* Buf174;
};
#pragma pack(pop)

#define DAT_00a03560 GP4_GLOBAL(int, 0x00a03560)

// Destructor body: restores the vtable, runs the member cleanup 0x00466820, frees the two heap
// buffers it owns and decrements the live-object counter, which it returns.
// FUNCTION: GP4 0x00464e60
int __fastcall Class_005f06ec_Destructor(Obj_00464e60* self, void* /*edx*/) {
    self->Vtable00 = GP4_ARRAY(const uint32_t, 0x005f06ec);
    gp4::thiscall_<0x00466820, void>(self);
    const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x005f02a0);
    const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    if (self->Flag170 != 0) {
        void* buf = self->Buf174;
        self->Flag170 = 0;
        heapFree(getHeap(), 0, buf);
        self->Buf174 = nullptr;
    }
    if (self->Buf138 != nullptr) {
        heapFree(getHeap(), 0, self->Buf138);
        self->Buf138 = nullptr;
    }
    int n = DAT_00a03560 - 1;
    DAT_00a03560 = n;
    return n;
}
GP4_IMPL(0x00464e60, Class_005f06ec_Destructor, "thiscall(ptr[0x180]:{4:ptr[0x1b0]:{0x1ac:ptr[0x10]:{4:ptr[0xbc0]:{0xb80:u32{=0,1,2,3}, 0xb84:u32[0..3], 0xba0:u32[0..8], 0xba8:ptr[0x80]:{4*8/12:u32[1..3]}, 0xb90:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}}, 0xb94:ptr[0x40]:{8:u32{=0,0x00a58b88}, 0x14:u32{=0,0x00a58b88}, 0x20:u32{=0,0x00a58b88}}}, 8:ptr[0x10]:{0:ptr[0x200]:{0x138:u32{=0x005a82a0}}}}}, 0x130:nptr[8]:{0:ptr[0x10]:{8:u32{=0x005a82b0}}}, 0x134:nptr[8]:{0:ptr[0x10]:{8:u32{=0x005a82b0}}}, 0x138:nptr[16]:bytes, 0x13c:u32{=0,0x00a80100,0x00a80200}, 0x140:u32{=0,0x00a58b88}, 0x144:i32{=-1,3}, 0x160:nptr[16]:bytes, 0x170:u32{=0,1}, 0x174:nptr[16]:bytes}) -> i32; gfields={0x00a80000*0x500/1:u8, 0x00a80100:u32{=0x00a80300}, 0x00a80200:u32{=0x00a80300}, 0x00a80308:u32{=0x0046b3c0}, 0x00a58b88:u32{=0x00a80300}}")
