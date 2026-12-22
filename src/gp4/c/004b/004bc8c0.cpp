#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);

#pragma pack(push, 1)
// The argument's +4 field is the owner/manager pointer passed in ecx to the
// handle- and resource-release routines.
struct Unknown_004bc8c0 {
    uint8_t Unknown00[4];
    void* Owner04;
};
#pragma pack(pop)

#define DAT_00a66d40 GP4_GLOBAL(int32_t, 0x00a66d40)
#define DAT_00a6763c GP4_GLOBAL(int32_t, 0x00a6763c)
#define DAT_00a67660 GP4_GLOBAL(uint32_t, 0x00a67660)
#define DAT_00a67664 GP4_GLOBAL(uint32_t, 0x00a67664)
#define DAT_00a67668 GP4_GLOBAL(uint32_t, 0x00a67668)
#define DAT_00a6766c GP4_GLOBAL(uint32_t, 0x00a6766c)
#define DAT_00a67670 GP4_GLOBAL(uint32_t, 0x00a67670)
#define DAT_00a67674 GP4_GLOBAL(uint32_t, 0x00a67674)
#define DAT_00a67678 GP4_GLOBAL(uint32_t, 0x00a67678)
#define DAT_00a6767c GP4_GLOBAL(uint32_t, 0x00a6767c)
#define DAT_00a67680 GP4_GLOBAL(uint32_t, 0x00a67680)
#define DAT_00a67684 GP4_GLOBAL(uint32_t, 0x00a67684)
#define DAT_00a67688 GP4_GLOBAL(uint32_t, 0x00a67688)
#define DAT_00a6768c GP4_GLOBAL(uint32_t, 0x00a6768c)
#define DAT_00a67690 GP4_GLOBAL(uint32_t, 0x00a67690)
#define DAT_00a67694 GP4_GLOBAL(uint32_t, 0x00a67694)
#define DAT_00a67698 GP4_GLOBAL(uint32_t, 0x00a67698)
#define DAT_00a6769c GP4_GLOBAL(uint32_t, 0x00a6769c)
#define DAT_00a676a0 GP4_GLOBAL(uint32_t, 0x00a676a0)
#define DAT_00a676b0 GP4_GLOBAL(uint32_t, 0x00a676b0)
#define DAT_00a676b4 GP4_GLOBAL(uint32_t, 0x00a676b4)
#define DAT_00a676b8 GP4_GLOBAL(uint32_t, 0x00a676b8)

// Releases a handle through FUN_0044f350 (slot address as the stack argument, owner in
// ecx) and clears the slot. eax/edx keep whatever the callee left, like the original.
static void ReleaseHandle(gp4::Regs& c, uint32_t* slot, uint32_t owner) {
    if (*slot != 0) {
        c.eax = *slot;
        c.ecx = owner;
        const uint32_t args[1] = {reinterpret_cast<uint32_t>(slot)};
        gp4::call_regs_stdcall(0x0044f350, c, args);
        *slot = 0;
    }
}

// Frees a heap buffer and clears the slot. The emulated HeapFree leaves ecx/edx zero.
static void FreeBuffer(gp4::Regs& c, uint32_t* slot) {
    if (*slot != 0) {
        c.eax = GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(),
                                              0, reinterpret_cast<void*>(*slot));
        c.ecx = 0;
        c.edx = 0;
        *slot = 0;
    }
}

// Drops a resource reference through TexMgr_ReleaseTexture: the index is pushed and also left
// in eax, the owner goes in ecx.
static void ReleaseIndex(gp4::Regs& c, int32_t index, uint32_t owner) {
    c.eax = static_cast<uint32_t>(index);
    c.ecx = owner;
    const uint32_t args[1] = {static_cast<uint32_t>(index)};
    gp4::call_regs_stdcall(0x00451220, c, args);
}

// FUNCTION: GP4 0x004bc8c0
void __cdecl RendererResources_ReleaseAll(gp4::Regs* r, Unknown_004bc8c0* arg0) {
    gp4::Regs c = *r;  // edx flows through to the first callee, like the original
    const uint32_t owner = reinterpret_cast<uint32_t>(arg0->Owner04);

    ReleaseHandle(c, &DAT_00a67660, owner);
    FreeBuffer(c, &DAT_00a6766c);
    FreeBuffer(c, &DAT_00a67670);
    FreeBuffer(c, &DAT_00a6767c);
    FreeBuffer(c, &DAT_00a67680);
    FreeBuffer(c, &DAT_00a67684);
    FreeBuffer(c, &DAT_00a67698);
    ReleaseHandle(c, &DAT_00a67664, owner);
    FreeBuffer(c, &DAT_00a67674);
    FreeBuffer(c, &DAT_00a67688);
    FreeBuffer(c, &DAT_00a6768c);
    FreeBuffer(c, &DAT_00a67690);
    FreeBuffer(c, &DAT_00a6769c);
    ReleaseHandle(c, &DAT_00a67668, owner);
    FreeBuffer(c, &DAT_00a67678);
    FreeBuffer(c, &DAT_00a67694);
    FreeBuffer(c, &DAT_00a676a0);
    FreeBuffer(c, &DAT_00a676b0);
    FreeBuffer(c, &DAT_00a676b4);
    FreeBuffer(c, &DAT_00a676b8);

    if (DAT_00a66d40 != -1) {
        ReleaseIndex(c, DAT_00a66d40, owner);
    }
    if (DAT_00a6763c != -1) {
        ReleaseIndex(c, DAT_00a6763c, owner);
    }
    DAT_00a6763c = -1;
    DAT_00a66d40 = -1;

    int32_t* table0 = GP4_ARRAY(int32_t, 0x0065e430);
    int32_t* table1 = GP4_ARRAY(int32_t, 0x0065e498);
    int32_t* table2 = GP4_ARRAY(int32_t, 0x0065e500);
    int32_t* table3 = GP4_ARRAY(int32_t, 0x0065e568);
    for (int i = 0; i < 25; i++) {
        if (table0[i] != -1) {
            ReleaseIndex(c, table0[i], owner);
            table0[i] = -1;
        }
        if (table1[i] != -1) {
            ReleaseIndex(c, table1[i], owner);
            table1[i] = -1;
        }
        if (table2[i] != -1) {
            ReleaseIndex(c, table2[i], owner);
            table2[i] = -1;
        }
        if (table3[i] != -1) {
            ReleaseIndex(c, table3[i], owner);
            table3[i] = -1;
        }
    }
}
GP4_IMPL(0x004bc8c0, RendererResources_ReleaseAll, "regs(edx:u32, arg0:ptr[8]:{4:ptr[0xba0]:{0x24:ptr[0xa0]:{0*2/0x4c:u32{=0,1,2}, 4*2/0x4c:nptr[0x10]:bytes, 0x38*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x40*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x44*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}}, 0xb80:u32{=0,1,2,3}, 0xb90:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}}}}) -> (); gfields={0x00a67660:u32{=0x00a80100,0x00a80200,0x00a80400,0}, 0x00a67664:u32{=0x00a80100,0x00a80200,0x00a80400,0}, 0x00a67668:u32{=0x00a80100,0x00a80200,0x00a80400,0}, 0x00a6766c:nptr[0x40]:bytes, 0x00a67670:nptr[0x40]:bytes, 0x00a67674:nptr[0x40]:bytes, 0x00a67678:nptr[0x40]:bytes, 0x00a6767c:nptr[0x40]:bytes, 0x00a67680:nptr[0x40]:bytes, 0x00a67684:nptr[0x40]:bytes, 0x00a67688:nptr[0x40]:bytes, 0x00a6768c:nptr[0x40]:bytes, 0x00a67690:nptr[0x40]:bytes, 0x00a67694:nptr[0x40]:bytes, 0x00a67698:nptr[0x40]:bytes, 0x00a6769c:nptr[0x40]:bytes, 0x00a676a0:nptr[0x40]:bytes, 0x00a676b0:nptr[0x40]:bytes, 0x00a676b4:nptr[0x40]:bytes, 0x00a676b8:nptr[0x40]:bytes, 0x00a66d40:i32{=-1,0,1}, 0x00a6763c:i32{=-1,0,1}, 0x0065e430*25/4:i32{=-1,0,1}, 0x0065e498*25/4:i32{=-1,0,1}, 0x0065e500*25/4:i32{=-1,0,1}, 0x0065e568*25/4:i32{=-1,0,1}, 0x00a80000*0x500/1:u8, 0x00a80100:u32{=0x00a80300}, 0x00a80200:u32{=0x00a80300}, 0x00a80308:u32{=0x0046b3c0}}")
