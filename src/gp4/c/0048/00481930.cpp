#include <gp4/gp4.h>

typedef void* (__stdcall *GetProcessHeap_t)();
typedef int (__stdcall *HeapFree_t)(void*, uint32_t, void*);

// FUNCTION: GP4 0x00481930
int32_t __fastcall FUN_00481930(uint8_t* self) {
    void* engine = GP4_GLOBAL(void*, 0x00a4dc28);
    gp4::thiscall_<0x0044f350, void>(GP4_FIELD(void*, engine, 4), self + 0x28);
    void* block = GP4_FIELD(void*, self, 0);
    if (block != 0) {
        gp4::thiscall_<0x00482460, void>(block);
        GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, block);
    }
    void* owner = GP4_FIELD(void*, self, 0xc);
    int32_t result = gp4::thiscall_<0x00450e90, int32_t>(GP4_FIELD(void*, owner, 4), GP4_FIELD(int32_t, self, 0x2c));
    GP4_FIELD(uint32_t, self, 0) = 0;
    return result;
}
GP4_IMPL(0x00481930, FUN_00481930, "thiscall(ptr[0x30]:{0:nptr[0x100]:{0x3c*8/4:nptr[0x10]:{0:u32{=0}}}, 0xc:ptr[0x10]:{4:ptr[0x40]:{0x2c:ptr[0x40]:{0*8/4:nptr[0x40]:{0:u32{=0x005f0d14}, 4:ptr[0x20]:{0:u32{=0x005f0d14}}}}}}, 0x28:u32{=0x00a80100,0x00a80200,0x00a80400,0}, 0x2c:i32[0..7]}) -> i32; gfields={0x00a80000*0x500/1:u8, 0x00a80100:u32{=0x00a80300}, 0x00a80200:u32{=0x00a80300}, 0x00a80400:u32{=0x00a80300}, 0x00a80308:u32{=0x0046b3c0}, 0x00a4dc28:ptr[0x10]:{4:ptr[0xba0]:{0xb80:u32{=0,1,2,3}, 0xb90:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}}}}}")
