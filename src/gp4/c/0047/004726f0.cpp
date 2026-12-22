#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);

#pragma pack(push, 1)
struct Unknown_004726f0 {
    uint8_t Unknown00[0x38];
    uint8_t* Buf38;
    uint32_t Len3c;
    uint32_t Cap40;
    uint8_t Unknown44[4];
    uint8_t* Buf48;
    uint32_t Len4c;
    uint32_t Cap50;
    uint8_t Unknown54[4];
    uint8_t* Buf58;
    uint32_t Len5c;
    uint32_t Cap60;
};
#pragma pack(pop)

// Drops one reference of a reference-counted heap block (count byte just before the data; 0 or 0xff
// means the block is freed instead), then clears the pointer/length/capacity triple.
static uint32_t ReleaseBuf(uint8_t*& buf, uint32_t& len, uint32_t& cap, HeapFree_t heapFree, GetProcessHeap_t getHeap) {
    uint8_t* p = buf;
    uint32_t eax = 0;
    if (p != nullptr) {
        uint8_t count = p[-1];
        uint8_t* block = p - 1;
        if (count == 0 || count == 0xff) {
            eax = static_cast<uint32_t>(heapFree(getHeap(), 0, block));
        } else {
            *block = static_cast<uint8_t>(count - 1);
            eax = reinterpret_cast<uint32_t>(block);
        }
    }
    buf = nullptr;
    len = 0;
    cap = 0;
    return eax;
}

// Destructor body: runs the base destructor 0x00472df0, then releases the three shared buffers
// at +0x58, +0x48 and +0x38.
// FUNCTION: GP4 0x004726f0
uint32_t __fastcall TextObject_ReleaseBuffers(Unknown_004726f0* self) {
    const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x005f02a0);
    const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    gp4::thiscall_<0x00472df0, int>(self);
    ReleaseBuf(self->Buf58, self->Len5c, self->Cap60, heapFree, getHeap);
    ReleaseBuf(self->Buf48, self->Len4c, self->Cap50, heapFree, getHeap);
    return ReleaseBuf(self->Buf38, self->Len3c, self->Cap40, heapFree, getHeap);
}
GP4_IMPL(0x004726f0, TextObject_ReleaseBuffers, "thiscall(ptr[0x9f0]:{0x20:u8{=0,1}, 0x468:i32[-1..2], 0*2/4:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0}}}, 0x10*2/4:i32{=-1,0,1}, 0x68*256/4:nptr[16]:bytes, 0x5d8*3/0x154:nptr[16]:bytes, 0x470:u32{=0,0x00a80100,0x00a80200,0x00a80400}, 0x474:ptr[0x10]:{4:ptr[0xbc0]:{0x24:ptr[0xa0]:{0*2/0x4c:u32{=0,1,2}, 4*2/0x4c:nptr[0x10]:bytes, 0x38*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x40*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x44*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}}, 0xb80:u32{=0,1,2,3}, 0xb90:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}}}}, 0x38:nptr[0x20]+1:u8{0,1,2,0xff}, 0x48:nptr[0x20]+1:u8{0,1,2,0xff}, 0x58:nptr[0x20]+1:u8{0,1,2,0xff}}) -> u32; gfields={0x00a80000*0x500/1:u8, 0x00a80100:u32{=0x00a80300}, 0x00a80200:u32{=0x00a80300}, 0x00a80308:u32{=0x0046b3c0}}")
