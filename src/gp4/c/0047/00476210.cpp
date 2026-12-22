#include <gp4/gp4.h>

typedef void* (__stdcall *GetProcessHeap_t)();
typedef int (__stdcall *HeapFree_t)(void*, uint32_t, void*);

#pragma pack(push, 1)
struct Unknown_00476210 {
    uint32_t Items00[3];
    uint8_t Unknown0c[0xc];
    uint8_t* Text18;
    uint32_t Field1c;
    uint32_t Field20;
    uint8_t Array24[0x60];
};
#pragma pack(pop)

// HeapFree(GetProcessHeap(), 0, p) with the registers threaded through, as callers read eax/edx.
static void FreeBlock(gp4::Regs& c, void* p) {
    const uint32_t noArgs[1] = {0};
    (void)noArgs;
    gp4::call_regs(reinterpret_cast<uintptr_t>(GP4_IAT(GetProcessHeap_t, 0x005f02a4)), c);
    const uint32_t args[3] = {c.eax, 0u, (uint32_t)p};
    gp4::call_regs_stdcall(reinterpret_cast<uintptr_t>(GP4_IAT(HeapFree_t, 0x005f02a0)), c, args);
}

// Destructor body: frees three owned items, destroys six 0x10-byte members and drops a refcounted string.
// Callers read eax, edx and ecx (the SEH prologue's saved chain head).
// FUNCTION: GP4 0x00476210
void __cdecl TextRecordGroup_Destroy(gp4::Regs* r) {
    const uint32_t seh = gp4::seh_head();
    Unknown_00476210* self = reinterpret_cast<Unknown_00476210*>(r->ecx);
    gp4::Regs c = *r;
    for (int i = 0; i < 3; i++) {
        void* item = (void*)self->Items00[i];
        if (item != nullptr) {
            c.ecx = (uint32_t)item;
            gp4::call_regs(0x004726f0, c);
            FreeBlock(c, item);
        }
    }
    const uint32_t vargs[4] = {(uint32_t)self->Array24, 0x10, 6, 0x00471da0};
    gp4::call_regs_stdcall(0x005dbbb0, c, vargs);
    uint8_t* text = self->Text18;
    c.eax = (uint32_t)text;
    if (text != nullptr) {
        uint8_t* p = text - 1;
        uint8_t cl = *p;
        c.eax = (uint32_t)p;
        if (cl == 0 || cl == 0xff) {
            FreeBlock(c, p);
        } else {
            *p = cl - 1;
        }
    }
    self->Text18 = nullptr;
    self->Field1c = 0;
    self->Field20 = 0;
    r->eax = c.eax;
    r->ecx = seh;
    r->edx = c.edx;
}
GP4_IMPL(0x00476210, TextRecordGroup_Destroy, "regs(ecx:ptr[0x100]:{0*3/4:nptr[0x9f0]:{0x20:u8{=0,1}, 0x468:i32[-1..2], 0*2/4:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0}}}, 0x10*2/4:i32{=-1,0,1}, 0x68*256/4:nptr[16]:bytes, 0x5d8*3/0x154:nptr[16]:bytes, 0x470:u32{=0,0x00a80100,0x00a80200,0x00a80400}, 0x474:ptr[0x10]:{4:ptr[0xbc0]:{0x24:ptr[0xa0]:{0*2/0x4c:u32{=0,1,2}, 4*2/0x4c:nptr[0x10]:bytes, 0x38*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x40*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x44*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}}, 0xb80:u32{=0,1,2,3}, 0xb90:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}}}}, 0x38:nptr[0x20]+1:u8{0,1,2,0xff}, 0x48:nptr[0x20]+1:u8{0,1,2,0xff}, 0x58:nptr[0x20]+1:u8{0,1,2,0xff}}, 0x18:nptr[0x20]+1:u8{0,1,2,0xff}}) -> (eax, ecx, edx); gfields={0x00a80000*0x500/1:u8, 0x00a80100:u32{=0x00a80300}, 0x00a80200:u32{=0x00a80300}, 0x00a80308:u32{=0x0046b3c0}}")
