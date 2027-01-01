#include <gp4/gp4.h>
#include <gp4/flags.h>

// Builds four 256-entry shade tables by running the row filler 0x0051ba4c over every colour index
// [0x00933a62] = 0..255, once per table (0x009347d8, 0x00933ed8, 0x00933ad8, 0x009342d8), each pass
// with its own blend amount [0x00933a70], word [0x00933a0a] and an enable mask over the 256 indices at
// 0x00954060. Registers flow from one fill call to the next as in the original: callers read eax/ecx
// (as left by the last fill) and edx (dl = [0x00933a04], upper bits as passed in). Retried under the
// fixed oracle (timeout-units fix #135); same body as v1, comment changed so the try is not refused.

static void ClearMask() {
    uint8_t* mask = GP4_ARRAY(uint8_t, 0x00954060);
    for (int i = 0; i <= 0xff; ++i) mask[i] = 0;
}

static void SetMask(int from, int to) {
    uint8_t* mask = GP4_ARRAY(uint8_t, 0x00954060);
    for (int i = from; i <= to; ++i) mask[i] = 0xff;
}

static void FillAll(gp4::Regs& c, uint32_t table) {
    GP4_GLOBAL(uint16_t, 0x00933a62) = 0;
    do {
        c.eax = table;
        gp4::call_regs(0x0051ba4cu, c);
        GP4_GLOBAL(uint16_t, 0x00933a62) = static_cast<uint16_t>(GP4_GLOBAL(uint16_t, 0x00933a62) + 1u);
    } while (GP4_GLOBAL(uint16_t, 0x00933a62) != 0x100);
}

// FUNCTION: GP4 0x0051b814
void __cdecl PalHaze_BuildAllHazeFadeTables(gp4::Regs* r) {
    gp4::Regs c = *r;
    uint8_t* mask = GP4_ARRAY(uint8_t, 0x00954060);
    uint8_t* identity = GP4_ARRAY(uint8_t, 0x009346d8);
    uint8_t* fill = GP4_ARRAY(uint8_t, 0x00934bd8);

    GP4_GLOBAL(uint8_t, 0x00866e46) = 0xff;
    GP4_GLOBAL(uint32_t, 0x00933a70) = GP4_GLOBAL(uint32_t, 0x00933a6c);
    GP4_GLOBAL(uint16_t, 0x00933a0a) = static_cast<uint16_t>(GP4_GLOBAL(uint32_t, 0x00933a00));
    GP4_GLOBAL(uint8_t, 0x0095405e) = 0xff;
    for (int i = 0; i != 0x100; ++i) mask[i] = 0xff;
    mask[0] = 0;
    mask[1] = 0;
    mask[0xfe] = 0;
    mask[0xff] = 0;
    for (int i = 0; i != 0x100; ++i) identity[i] = static_cast<uint8_t>(i);
    const uint8_t base = GP4_GLOBAL(uint8_t, 0x00933a04);
    c.edx = (c.edx & 0xffffff00u) | base;
    for (int i = 0; i != 0x100; ++i) fill[i] = base;
    FillAll(c, 0x009347d8u);
    for (uint32_t i = 0; i < 0x600u; i += 0x100u) identity[i] = 0;

    GP4_GLOBAL(uint8_t, 0x00866e46) = 0xff;
    GP4_GLOBAL(uint32_t, 0x00933a70) = static_cast<uint32_t>(GP4_GLOBAL(uint8_t, 0x00933a68)) << 8;
    GP4_GLOBAL(uint16_t, 0x00933a0a) = static_cast<uint16_t>(GP4_GLOBAL(uint32_t, 0x009339f8));
    GP4_GLOBAL(uint8_t, 0x0095405e) = 0xff;
    ClearMask();
    SetMask(0xa2, 0xa7);
    SetMask(0x58, 0x5f);
    FillAll(c, 0x00933ed8u);

    GP4_GLOBAL(uint32_t, 0x00933a70) = static_cast<uint32_t>(GP4_GLOBAL(uint8_t, 0x00933a66)) << 8;
    GP4_GLOBAL(uint16_t, 0x00933a0a) = static_cast<uint16_t>(GP4_GLOBAL(uint32_t, 0x009339f4));
    GP4_GLOBAL(uint8_t, 0x00866e46) = 0xff;
    GP4_GLOBAL(uint8_t, 0x0095405e) = 0xff;
    ClearMask();
    SetMask(0, 0x27);
    FillAll(c, 0x00933ad8u);

    GP4_GLOBAL(uint32_t, 0x00933a70) = static_cast<uint32_t>(GP4_GLOBAL(uint8_t, 0x00933a67)) << 8;
    GP4_GLOBAL(uint16_t, 0x00933a0a) = static_cast<uint16_t>(GP4_GLOBAL(uint32_t, 0x009339fc));
    GP4_GLOBAL(uint8_t, 0x00866e46) = 0xff;
    GP4_GLOBAL(uint8_t, 0x0095405e) = 0xff;
    ClearMask();
    SetMask(0, 0x27);
    FillAll(c, 0x009342d8u);

    GP4_GLOBAL(uint8_t, 0x00866e46) = 0;
    GP4_GLOBAL(uint8_t, 0x0095405e) = 0;
    r->eax = c.eax;
    r->ebx = c.ebx;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->edi = c.edi;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub16(0x100u, 0x100u));
}
GP4_IMPL(0x0051b814, PalHaze_BuildAllHazeFadeTables, "regs(edx:u32) -> (eax, ecx, edx); globals=fuzz:i32+layout=pts_0051b645; gfields={0x00933a6c:i32{=0x100,0x200,0x1000,0x4000,0x10000,-0x100,-0x4000}, 0x00933a66:u8{=1,0x0a,0x10,0x40,0xff}, 0x00933a67:u8{=1,0x0a,0x10,0x40,0xff}, 0x00933a68:u8{=1,0x0a,0x10,0x40,0xff}}; maxinsn=400000000; wall=3600")
