#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004a4810_Entry { uint8_t InUse; void* Block; };
struct Unknown_004a4810_Owner { uint8_t Unknown00[4]; };
struct Unknown_004a4810_Link { uint8_t Unknown00[4]; void* Owner04; };
struct Unknown_004a4810 {
    void* Vtbl00;
    Unknown_004a4810_Link* Link04;
    uint8_t Unknown08[0x14];
    uint8_t Pad1c;
    // 22 entries of 8 bytes starting at +0x1c: flag byte, then (at +0x20) the block pointer
    uint8_t Unknown1d[0xaf];
    uint8_t Count_cc;
};
#pragma pack(pop)

typedef void*(__stdcall* GetProcessHeap_t)();
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);
typedef int32_t(__stdcall* ReleaseFn)(void* object);

#define DAT_00a58b38 GP4_GLOBAL(void**, 0x00a58b38)
#define DAT_00a58b84 GP4_GLOBAL(uint32_t, 0x00a58b84)
#define DAT_00a58b88 GP4_GLOBAL(uint32_t, 0x00a58b88)
#define DAT_00a58b8c GP4_GLOBAL(uint32_t, 0x00a58b8c)
#define DAT_00a58b90 GP4_GLOBAL(uint32_t, 0x00a58b90)
#define DAT_00a58b94 GP4_GLOBAL(uint32_t, 0x00a58b94)
#define DAT_00a58b98 GP4_GLOBAL(uint32_t, 0x00a58b98)
#define DAT_00a58b9c GP4_GLOBAL(uint32_t, 0x00a58b9c)
#define DAT_00a58ba0 GP4_GLOBAL(uint32_t, 0x00a58ba0)
#define DAT_00a58ba4 GP4_GLOBAL(uint32_t, 0x00a58ba4)

// Destructor body: stamps the vptr, frees the 22 owned heap blocks, releases the global object and
// the two handles. Returns the last eax the original leaves behind (callers read it).
// FUNCTION: GP4 0x004a4810
int32_t __fastcall Class_005f0ae4_Destructor(Unknown_004a4810* self) {
    const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x005f02a0);
    *(uint32_t*)self = 0x005f0ae4;
    uint8_t* flags = (uint8_t*)self + 0x1c;
    void** blocks = (void**)((uint8_t*)self + 0x20);
    for (int i = 0; i < 0x16; i++) {
        if (flags[i * 8] != 0 && blocks[i * 2] != 0) {
            flags[i * 8] = 0;
            heapFree(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, blocks[i * 2]);
            blocks[i * 2] = 0;
            self->Count_cc = (uint8_t)(self->Count_cc - 1);
        }
    }
    self->Count_cc = 0;
    int32_t result = (int32_t)(uintptr_t)DAT_00a58b38;
    if (DAT_00a58b38 != 0) {
        void** obj = DAT_00a58b38;
        result = ((ReleaseFn)(*(void***)obj)[2])(obj);
    }
    if (DAT_00a58b88 != 0) {
        gp4::Regs r = {};
        r.edx = (uint32_t)(uintptr_t)self->Link04;
        r.ecx = (uint32_t)(uintptr_t)self->Link04->Owner04;
        const uint32_t args[1] = {0x00a58b88};
        gp4::call_regs_stdcall(0x0044f3d0, r, args);
        result = (int32_t)r.eax;
    }
    if (DAT_00a58b84 != 0) {
        gp4::Regs r = {};
        r.ecx = (uint32_t)(uintptr_t)self->Link04->Owner04;
        const uint32_t args[1] = {0x00a58b84};
        gp4::call_regs_stdcall(0x0044f350, r, args);
        result = (int32_t)r.eax;
    }
    DAT_00a58b90 = 0;
    DAT_00a58b8c = 0;
    DAT_00a58b88 = 0;
    DAT_00a58b84 = 0;
    DAT_00a58ba0 = 0;
    DAT_00a58b9c = 0;
    DAT_00a58ba4 = 0;
    DAT_00a58b98 = 0;
    DAT_00a58b94 = 0;
    return result;
}
GP4_IMPL(0x004a4810, Class_005f0ae4_Destructor, "thiscall(ptr[0xd0]:{0x1c*22/8:u8{=0,1}, 0x20*22/8:nptr[8]:bytes, 4:ptr[0x10]:{4:ptr[0xba0]:{0xb80:u32{=0,1,2,3}, 0xb84:u32{=0,1,2,3}, 0xb90:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}}, 0xb94:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}}}}, 0xcc:u8[0..22]}) -> i32; gfields={0x00a58b38:nptr[8]:{0:ptr[0x10]:{8:u32{=0x0046b3c0}}}, 0x00a58b84:u32{=0x00a80100,0x00a80200,0}, 0x00a58b88:u32{=0x00a80100,0x00a80200,0}, 0x00a80000*0x500/1:u8, 0x00a80100:u32{=0x00a80300}, 0x00a80200:u32{=0x00a80300}, 0x00a80308:u32{=0x0046b3c0}}")
