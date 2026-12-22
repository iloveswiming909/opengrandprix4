// twin_retry: gates 483def8a7749
#include <gp4/gp4.h>

// Hand-written routine (pushal/popal wrapper). Walks a linked list of 8-byte records at 0x00965a30:
// starts at the index in the word at ebx+0x98, ends after the index in the word at ebx+0x9a, following the
// word at +6 of each record. The word at +4 selects an entry of the word table at 0x009e1b20; unless that
// is 0xffff, the strip blender 0x0050e1cc runs with edx = 0x006975ec + entry, esi = the record, ecx = the
// index and edi unchanged. All registers are restored by popal.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0050e2da
void __cdecl TyreMarks_NearRow_PaintAllTrackDecalsOfSeg_EBX_EDI(gp4::Regs* r) {
    const uint8_t* self = reinterpret_cast<const uint8_t*>(r->ebx);
    uint32_t index = *reinterpret_cast<const uint16_t*>(self + 0x98);
    if (index == 0) {
        return;
    }
    for (;;) {
        uint8_t* record = &GP4_ARRAY(uint8_t, 0x00965a30)[index * 8];
        const uint32_t slot = *reinterpret_cast<uint16_t*>(record + 4);
        const uint32_t entry = GP4_ARRAY(uint16_t, 0x009e1b20)[slot];
        if (entry != 0xffff) {
            gp4::Regs c = *r;
            c.ecx = index;
            c.edx = entry + 0x006975ec;
            c.esi = reinterpret_cast<uint32_t>(record);
            gp4::call_regs(0x0050e1cc, c);
        }
        if ((uint16_t)index == *reinterpret_cast<const uint16_t*>(self + 0x9a)) {
            return;
        }
        index = *reinterpret_cast<uint16_t*>(record + 6);
    }
}
GP4_IMPL(0x0050e2da, TyreMarks_NearRow_PaintAllTrackDecalsOfSeg_EBX_EDI, "regs(ebx:ptr[0xa2]:{0x98:u32{=0,0x00030001,0x00020002,0x00010001}}, edi:ptr[0x100]:bytes) -> (); gfields={0x009e1b20:u32{=0xffffffff,0x0000ffff,0xffff0000,0,0}, 0x009e1b24:u32{=0xffffffff,0x0000ffff,0xffff0000,0,0}, 0x00965a3c:u32{=0x00020000,0x00020001,0x00020002,0x00020003}, 0x00965a44:u32{=0x00030000,0x00030001,0x00030002,0x00030003}, 0x00965a4c:u32{=0x00040000,0x00040001}}")
