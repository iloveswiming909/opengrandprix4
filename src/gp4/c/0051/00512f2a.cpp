#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_dwSaveBuf_MaxSize GP4_GLOBAL(uint32_t, 0x007a93d8)
#define g_dwSaveBuf_UsedSize GP4_GLOBAL(uint32_t, 0x007a93dc)
#define g_dwSaveBuf_BasePtr GP4_GLOBAL(uint32_t, 0x007a93e0)
#define g_wGameFlow_ResumeStageFromSave GP4_GLOBAL(uint16_t, 0x007c2e70)
#define g_wGameFlow_StageId GP4_GLOBAL(uint16_t, 0x0088f633)

// Packs the current state into the save buffer and sets the used size; writes no file.
// Stages 3 and 4 skip the race-state, block-630224 and replay blocks; a linked game appends the
// session id (bit 15 set when the link is lost). (after gp4-decomp's note, deoka31)
// FUNCTION: GP4 0x00512f2a
void __cdecl Savegame_PackStateToBuffer(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    gp4::call_regs(0x00513982, c);

    const uint16_t savedStage = g_wGameFlow_ResumeStageFromSave;
    g_wGameFlow_ResumeStageFromSave = g_wGameFlow_StageId;
    const uint16_t length = GP4_GLOBAL(uint16_t, 0x007ad88c);
    c.eax = (c.eax & 0xffff0000u) | length;
    GP4_GLOBAL(uint16_t, 0x007c2e7c) = length;
    c.edi = g_dwSaveBuf_BasePtr;
    gp4::call_regs(0x00512c7d, c);

    if (g_wGameFlow_ResumeStageFromSave != 3 && g_wGameFlow_ResumeStageFromSave != 4) {
        const uint8_t b = GP4_GLOBAL(uint8_t, 0x00868554);
        c.eax = (c.eax & 0xffffff00u) | b;
        GP4_GLOBAL(uint8_t, 0x0066d880) = b;
        GP4_GLOBAL(uint32_t, 0x0088f5f8) = c.edi;
        gp4::call_regs(0x00512c8d, c);
        gp4::call_regs(0x0040b0ac, c);
        c.edi = c.eax;
        gp4::call_regs(0x00512eac, c);
    }

    if (GP4_GLOBAL(uint8_t, 0x007aafd4) != 0) {
        uint16_t id = GP4_GLOBAL(uint16_t, 0x007aafd6);
        if (GP4_GLOBAL(uint8_t, 0x007aafd8) == 0xff) id |= 0x8000;
        c.eax = (c.eax & 0xffff0000u) | id;
        GP4_FIELD(uint16_t, c.edi, 0) = id;
        c.edi += 2u;
    }
    g_wGameFlow_ResumeStageFromSave = savedStage;
    gp4::call_regs(0x005139ed, c);

    c.edi -= g_dwSaveBuf_BasePtr;
    g_dwSaveBuf_UsedSize = c.edi;
    const uint32_t eflags = r->eflags;
    const uint32_t arith = gp4::flags::sub32(c.edi, g_dwSaveBuf_MaxSize);
    *r = c;
    r->eflags = gp4::flags::merge(eflags, arith);
}
GP4_IMPL(0x00512f2a, Savegame_PackStateToBuffer, "regs() -> (eax, ecx, edx, esi, edi, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=links_0066fef0+ptrs_0066d818+block_00512c7d+copy_00630224+walk_00512cc1+idx_00520b65+ring_00512d68+ring_00512e82+cache_0053832b+save_00512eac+rend_00a539c0; gfields={0x007a93e0:ptr[0x90000]:{0:u32[0..3]}, 0x0088f633:u16{=1,3,4}, 0x007aafd4:u8{=0,1}, 0x007aafd8:u8{=0,255}}; maxinsn=4000000; wall=1800")

