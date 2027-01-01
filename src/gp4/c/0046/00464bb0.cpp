#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)(void);
typedef void*(__stdcall* HeapAlloc_t)(void*, uint32_t, uint32_t);
typedef int(__stdcall* HeapFree_t)(void*, uint32_t, void*);

// Reads the named file (WAD or disk) into a heap buffer and hands it, with the other arguments,
// to 0x00560817; returns that result, or 0x8876086a when the file cannot be read.
// FUNCTION: GP4 0x00464bb0
int __cdecl FUN_00464bb0(uint32_t a1, const char* name, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6,
                         uint32_t a7, uint32_t a8, uint32_t a9, uint32_t a10, uint32_t a11, uint32_t a12,
                         uint32_t a13, uint32_t a14) {
    int file = gp4::stdcall_<0x0046b1a0, int>(name, GP4_ARRAY(const char, 0x0063ea60));
    if (file == 0) {
        return (int)0x8876086a;
    }
    uint32_t size;
    if (GP4_GLOBAL(int, 0x00a05c28) != 0) {
        size = gp4::stdcall_<0x0046b740, int>(name);
    } else {
        size = gp4::stdcall_<0x0046b3c0, int>(gp4::stdcall_<0x0046b3b0, int>(file));
    }
    const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    void* data = GP4_IAT(HeapAlloc_t, 0x005f02a8)(getHeap(), 0, size);
    if (data == 0) {
        return (int)0x8876086a;
    }
    if (gp4::cdecl_<0x005dc726, int>(data, size, 1, file) != 1) {
        GP4_IAT(HeapFree_t, 0x005f02a0)(getHeap(), 0, data);
        gp4::stdcall_<0x0046b280, int>(file);
        return (int)0x8876086a;
    }
    gp4::stdcall_<0x0046b280, int>(file);
    int result = gp4::stdcall_<0x00560817, int>(a1, data, size, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14);
    GP4_IAT(HeapFree_t, 0x005f02a0)(getHeap(), 0, data);
    return result;
}
GP4_IMPL(0x00464bb0, FUN_00464bb0, "cdecl(nptr[16]:com=IDirect3DDevice8, ptr[0x40]:u8{=65,66,0}, u32[0..0x100], u32, u32, u32, u32, u32, u32, u32, u32, nptr[0x40]:bytes, nptr[0x10]:bytes, nptr[0x10]:bytes) -> i32; gfields={0x00a03608:u32{=2,3,4},0x00a03612*8/1:u8{=65,66,0},0x00a03a18:u32{=0x9edc80},0x00a03a1c:u32{=0,1,2,3},0x00a03a20:ptr[0x400]:{0*3/0x88:u8{=65,66,0}},0x00a05c28:u32{=0,1},0x00a05c2c:u32{=0},0x00a05c30:u32{=0,1,2},0x00a05c3c:u32{=0,1,2,3,4}}; allocfail=1; model=0x560817+0x46b1a0+0x46b740+0x46b3b0+0x46b3c0+0x46b280+0x5dc726")
