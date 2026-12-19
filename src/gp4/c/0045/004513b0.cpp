#include <gp4/gp4.h>

#pragma pack(push, 1)
// Texture record of the renderer's texture manager: 0x4c bytes, a used flag then the file path.
struct TexRec_004513b0 {
    int32_t Used;
    const char* Path;
    uint8_t Unknown08[0x44];
};
struct TexMgr_004513b0 {
    uint8_t Unknown00[8];
    uint32_t Count08;
    uint8_t Unknown0c[0x18];
    TexRec_004513b0* Recs24;
};
#pragma pack(pop)

// Finds the texture record whose file name (after the last backslash) starts with `name` up to its
// extension (case-insensitive compare by 0x005eb150). Returns its index in eax, or -1.
// Written as a regs routine: callers read the leftover ecx (this when the table is empty, the count
// after a full scan, what the compare left on a match).
// FUNCTION: GP4 0x004513b0
void __cdecl FUN_004513b0(gp4::Regs* r, const char* name) {
    TexMgr_004513b0* self = reinterpret_cast<TexMgr_004513b0*>(r->ecx);
    uint32_t i = 0;
    if (self->Count08 != 0) {
        do {
            TexRec_004513b0* rec = &self->Recs24[i];
            if (rec->Used != 0 && rec->Path != 0) {
                const char* base = gp4::cdecl_<0x005db3d0, const char*>(rec->Path, 0x5c);
                if (base == 0) {
                    base = self->Recs24[i].Path;
                } else {
                    base = base + 1;
                }
                const char* dot = gp4::cdecl_<0x005db3d0, const char*>(name, 0x2e);
                int len;
                if (dot == 0) {
                    len = 0;
                    while (name[len] != 0) {
                        len++;
                    }
                } else {
                    len = (int)(dot - name);
                }
                gp4::Regs c = *r;
                const uint32_t args[3] = {reinterpret_cast<uint32_t>(base),
                                          reinterpret_cast<uint32_t>(name),
                                          static_cast<uint32_t>(len)};
                gp4::call_regs_cdecl(0x005eb150, c, args);
                if (c.eax == 0) {
                    r->eax = i;
                    r->ecx = c.ecx;
                    return;
                }
            }
            i++;
            r->ecx = self->Count08;
        } while (i < self->Count08);
    }
    r->eax = 0xffffffff;
}
GP4_IMPL(0x004513b0, FUN_004513b0, "regs(ecx:ptr[0x40]:{8:u32[0..8], 0x24:ptr[0x260]:{0*8/0x4c:u32{=0,1}, 4*8/0x4c:nptr[0x20]:u8{=0x41,0x42,0x5c,0x2e,0}}}, arg0:ptr[0x20]:u8{=0x41,0x42,0x5c,0x2e,0}) -> (eax, ecx); pop=4")
