#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_rec_004a6ed0 {
    uint8_t Unknown00[0x44];
    uint32_t Handle44;
    uint32_t Handle48;
};
struct Unknown_004a6ed0 {
    uint8_t Unknown00[4];
    uint8_t* Owner04;
    uint8_t Unknown08[0xc];
    uint8_t* Items14[0x10];
    uint8_t Count54;
};
#pragma pack(pop)

typedef void* (__stdcall* GetProcessHeap_t)(void);
typedef int (__stdcall* HeapFree_t)(void*, uint32_t, void*);

// Pops the record stack at +0x14 (top index = +0x54 - 1): releases each record's handles at +0x44
// (0x0044f350) and +0x48 (0x0044f3d0) through the slot manager at owner(+4)+4, zeroes them, then
// HeapFree's the record. eax on exit: HeapFree's return with al=0, or the entry eax with al=0 when
// the stack was empty.
// FUNCTION: GP4 0x004a6ed0
void __cdecl FUN_004a6ed0(gp4::Regs* r) {
    Unknown_004a6ed0* self = (Unknown_004a6ed0*)r->ecx;
    uint32_t last = r->eax;
    if (self->Count54 != 0) {
        const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x5f02a4);
        const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x5f02a0);
        while (self->Count54 != 0) {
            --self->Count54;
            Unknown_rec_004a6ed0* entry = (Unknown_rec_004a6ed0*)self->Items14[self->Count54];
            if (entry->Handle44 != 0) {
                gp4::thiscall_<0x0044f350, int>(*(void**)(self->Owner04 + 4), &entry->Handle44);
                ((Unknown_rec_004a6ed0*)self->Items14[self->Count54])->Handle44 = 0;
            }
            if (entry->Handle48 != 0) {
                gp4::thiscall_<0x0044f3d0, int>(*(void**)(self->Owner04 + 4), &entry->Handle48);
                ((Unknown_rec_004a6ed0*)self->Items14[self->Count54])->Handle48 = 0;
            }
            last = (uint32_t)heapFree(getHeap(), 0, self->Items14[self->Count54]);
        }
    }
    r->eax = last & 0xffffff00;
}
GP4_IMPL(0x004a6ed0, FUN_004a6ed0,
         "regs(eax:u32, ecx:ptr[0x55]:{0x4:ptr[8]:{4:ptr[0xba0]:{0xb80:u32{=0,1,2,3}, 0xb84:u32[0..3], 0xb90:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}}, 0xb94:ptr[0x40]:{8:u32{=0,0x00a58b88},0x14:u32{=0,0x00a58b88},0x20:u32{=0,0x00a58b88}}}}, 0x14*16/4:ptr[0x4c]:{0x44:u32{=0,0x00a80100,0x00a80200,0x00a80400}, 0x48:u32{=0,0x00a58b88}}, 0x54:u8{=0,1,2,3}}, edx:u32) -> (eax); pop=0; gfields={0x00a80000*0x500/1:u8, 0x00a80100:u32{=0x00a80300}, 0x00a80200:u32{=0x00a80300}, 0x00a80308:u32{=0x0046b3c0}, 0x00a58b88:ptr[0x40]:{8:u32{=0x0046b3c0}}}")
