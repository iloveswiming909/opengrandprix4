#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);

// Scalar/vector deleting destructor for the 0x1cc-byte object whose destructor body is 0x00464e60.
// Bit 1 of `flags` selects the array form (element count in the dword before the array, elements
// destroyed through the CRT vector destructor iterator 0x005dbbb0, block starts 4 bytes before
// `self`); bit 0 frees the block from the process heap. Returns the start of the block.
// FUNCTION: GP4 0x00456960
void* __fastcall Class_005f06ec_DeletingDestructor(void* self, void* /*edx*/, uint8_t flags) {
    const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x005f02a0);
    const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    if ((flags & 2) != 0) {
        uint8_t* block = static_cast<uint8_t*>(self) - 4;
        gp4::stdcall_<0x005dbbb0, int>(self, 0x1cc, *reinterpret_cast<int32_t*>(block), 0x00464e60);
        if ((flags & 1) != 0) {
            heapFree(getHeap(), 0, block);
        }
        return block;
    }
    gp4::thiscall_<0x00464e60, int>(self);
    if ((flags & 1) != 0) {
        heapFree(getHeap(), 0, self);
    }
    return self;
}
GP4_IMPL(0x00456960, Class_005f06ec_DeletingDestructor, "thiscall(ptr[0x1d0]+4:{0:u32{=0,1}, 8:ptr[0x1b0]:{0x1ac:ptr[0x10]:{4:ptr[0xbc0]:{0xb80:u32{=0,1,2,3}, 0xb84:u32[0..3], 0xba0:u32[0..8], 0xba8:ptr[0x80]:{4*8/12:u32[1..3]}, 0xb90:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}}, 0xb94:ptr[0x40]:{8:u32{=0,0x00a58b88}, 0x14:u32{=0,0x00a58b88}, 0x20:u32{=0,0x00a58b88}}}, 8:ptr[0x10]:{0:ptr[0x200]:{0x138:u32{=0x005a82a0}}}}}, 0x134:nptr[8]:{0:ptr[0x10]:{8:u32{=0x005a82b0}}}, 0x138:nptr[8]:{0:ptr[0x10]:{8:u32{=0x005a82b0}}}, 0x13c:nptr[16]:bytes, 0x140:u32{=0,0x00a80100,0x00a80200}, 0x144:u32{=0,0x00a58b88}, 0x148:i32{=-1,3}, 0x164:nptr[16]:bytes, 0x174:u32{=0,1}, 0x178:nptr[16]:bytes}, u32[0..3]) -> u32; gfields={0x00a80000*0x500/1:u8, 0x00a80100:u32{=0x00a80300}, 0x00a80200:u32{=0x00a80300}, 0x00a80308:u32{=0x0046b3c0}, 0x00a58b88:u32{=0x00a80300}}")
