#include <gp4/gp4.h>

typedef void* (__stdcall* GetProcessHeap_t)();
typedef void* (__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);

// FUNCTION: GP4 0x004f2c20
// Allocates the D3D dynamic-vertex-buffer record (0x28 bytes), fills its descriptor
// fields and creates the tracked vertex buffer through 0x0044f0a0; the record is
// kept at self+0x62c. Returns 0 in both the success and the allocation-failure path.
int __fastcall FUN_004f2c20(void* self, void* /*edx*/) {
    uint8_t* const obj = (uint8_t*)self;
    const GetProcessHeap_t getProcessHeap = GP4_IAT(GetProcessHeap_t, 0x5f02a4);
    const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x5f02a8);
    uint32_t* const record = (uint32_t*)heapAlloc(getProcessHeap(), 0, 0x28);
    if (record == nullptr) {
        *(uint32_t*)(obj + 0x62c) = 0;
        return 0;
    }
    const uint32_t owner = *(const uint32_t*)(obj + 0xe8);
    record[3] = 0x112;
    record[5] = 0x200;
    record[6] = 0x20;
    *(uint8_t*)(record + 4) = 1;
    record[1] = 0;
    record[7] = 0;
    record[2] = 0x4000;
    record[9] = 0;
    record[8] = 0;
    record[0] = owner;
    gp4::thiscall_<0x0044f0a0, int>(*(void**)(owner + 4), 0x4000, 0x208, 0x112, 0,
                                   (int)(record + 1),
                                   (int)GP4_ARRAY(const char, 0x00664978));
    *(uint32_t**)(obj + 0x62c) = record;
    return 0;
}

GP4_IMPL(0x004f2c20, FUN_004f2c20,
         "thiscall(ptr[0x630]:{0xe8:ptr[0x10]:{4:ptr[0xba0]:{0xb80:u32{=0}, 0xb90:u32{=0}, 0xb98:i32{=0xffffffff}, 4:ptr[0x10]:{8:ptr[0x10]:com=IDirect3DDevice8}}}, 0x62c:nptr[0x28]:bytes}) -> i32; allocfail=1")
