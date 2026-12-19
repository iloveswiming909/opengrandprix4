#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004578c0 {
    uint8_t Unknown00[0x1b0];
    uint32_t Count1b0;
    uint8_t* Entries1b4;  // 0x34-byte entries
    uint8_t Unknown1b8[0xc];
    int32_t* Keys1c4;  // 0xc-byte records, first dword is a key
    uint8_t Unknown1c8[0x30];
    uint8_t Single1f8;
    uint8_t Unknown1f9[3];
    int32_t Current1fc;
    uint8_t Unknown200[0x94];
    uint8_t Dirty294;
};
#pragma pack(pop)

// With index -1: applies the transform to the current entry (+0x1fc) when the single flag is set, otherwise to
// every entry whose key is -1, then marks the mesh dirty. Other indices do nothing. Callers read eax and edx,
// which are whatever the last callee call (or the entry value) left, so this is a regs routine.
// FUNCTION: GP4 0x004578c0
void __cdecl MeshSetTransform(gp4::Regs* r, uint32_t transform, int32_t index) {
    Unknown_004578c0* self = reinterpret_cast<Unknown_004578c0*>(r->ecx);
    if (index != -1) {
        r->eax = static_cast<uint32_t>(index);
        return;
    }
    const uint32_t args[1] = {transform};
    if (self->Single1f8 != 0) {
        gp4::Regs c = *r;
        c.ecx = reinterpret_cast<uint32_t>(self->Entries1b4 + self->Current1fc * 0x34);
        gp4::call_regs_stdcall(0x0045b070, c, args);
        self->Dirty294 = 1;
        r->eax = c.eax;
        r->edx = c.edx;
        return;
    }
    uint32_t i = 0;
    if (self->Count1b0 != 0) {
        do {
            if (*reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(self->Keys1c4) + i * 0xc) == -1) {
                gp4::Regs c = *r;
                c.edx = transform;
                c.ecx = reinterpret_cast<uint32_t>(self->Entries1b4 + i * 0x34);
                gp4::call_regs_stdcall(0x0045b070, c, args);
                r->edx = c.edx;
            }
            i++;
        } while (i < self->Count1b0);
    }
    self->Dirty294 = 1;
    r->eax = self->Count1b0;
}
GP4_IMPL(0x004578c0, MeshSetTransform,
         "regs(ecx:ptr[0x2a0]:{0x1b0:u32[0..3], 0x1b4:ptr[0xd8]:{8*3/0x34:ptr[0x10]:{4:ptr[0x200]:bytes, 8:ptr[0x400]:bytes}, 0xc*3/0x34:i32[0..3]}, 0x1c4:ptr[0x40]:{0*3/0xc:i32{=-1,0}}, 0x1f8:u8{=0,1}, 0x1fc:i32[0..2]}, eax:u32, edx:u32, arg0:ptr[0x40]:bytes, arg1:i32{=-1,-1,-1,0,1}) -> (eax, edx); pop=8")
