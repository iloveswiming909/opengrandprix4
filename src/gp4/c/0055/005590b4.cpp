#include <gp4/gp4.h>

#define g_dwTrackBuild_ArrayEndPtr GP4_GLOBAL(uint32_t, 0x00866eb8)
#define g_dwTrackBuild_ArraySizeBytes GP4_GLOBAL(uint32_t, 0x00866ebc)
#define g_dwTrackBuild_ArrayStartPtr GP4_GLOBAL(uint32_t, 0x00866ec0)
#define g_awTrackTex_PerSegSlots GP4_ARRAY(uint8_t, 0x006f6dc4)  // 0x60 bytes per segment
#define g_dwTrackTex_PerSegSlotTableEnd GP4_GLOBAL(uint32_t, 0x009559e8)
#define g_dwTrackTex_PerSegSlotTableSize GP4_GLOBAL(uint32_t, 0x009559ec)
#define g_abTrackCmdE9_FeatureBitByType GP4_ARRAY(uint8_t, 0x00962fbe)
#define DAT_00962fa8 GP4_GLOBAL(uint32_t, 0x00962fa8)  // length in segments

#define SEGMENT_BYTES 0x160u

static __forceinline void SetFeatureBit(uint32_t segment, uint32_t bit) {
    uint32_t* flags = (uint32_t*)(segment + 0x30);
    for (int i = 0; i < 4; i++) flags[i] |= 1u << (bit & 31);
}

// Track command 0xe9: finds or adds the texture record, writes its number into slot ebp of each
// segment from ebx on for the command's length, and marks the first and the following segment
// with the command type's feature bit. The original stops at int3 on a slot past the table or a
// length of 0.
// FUNCTION: GP4 0x005590b4
void __cdecl TrackTex_E9_AssignRecordToSlotRange_EBX_EBP(gp4::Regs* r) {
    gp4::Regs s = *r;
    gp4::call_regs(0x0055906c, s);
    if (s.eflags & gp4::CF) gp4::call_regs(0x00559024, s);
    const uint16_t record = (uint16_t)s.eax;

    uint32_t segment = r->ebx;
    uint32_t slot = (uint32_t)g_awTrackTex_PerSegSlots +
                    (segment - g_dwTrackBuild_ArrayStartPtr) / SEGMENT_BYTES * 0x60 + r->ebp * 2;
    const uint32_t length = DAT_00962fa8;
    for (uint32_t i = 0; i < length; i++) {
        *(uint16_t*)slot = record;
        slot += 0x60;
        if (slot >= g_dwTrackTex_PerSegSlotTableEnd) slot -= g_dwTrackTex_PerSegSlotTableSize;
    }

    const uint32_t bit = g_abTrackCmdE9_FeatureBitByType[*(const uint16_t*)r->esi];
    SetFeatureBit(segment, bit);
    segment += DAT_00962fa8 * SEGMENT_BYTES;
    if (segment >= g_dwTrackBuild_ArrayEndPtr) segment -= g_dwTrackBuild_ArraySizeBytes;
    SetFeatureBit(segment, bit);
}
GP4_IMPL(0x005590b4, TrackTex_E9_AssignRecordToSlotRange_EBX_EBP,
    "regs(ebx:u32{=0x00894240,0x008943a0,0x00894500,0x00894660,0x008947c0,0x00895820}, ebp:u32[0..0x2f], esi:ptr[4]:{0:u16[0..11]}) -> (); "
    "globals=layout=keys_0055906c; gfields={0x009559f4:u32{=1,2,3,4,8,16,40,100,300}, 0x00866ec0:u32{=0x00894240}, "
    "0x00866eb8:u32{=0x00895980}, 0x00866ebc:u32{=0x1740}, 0x009559e8:u32{=0x006f71b4}, 0x009559ec:u32{=0x3f0}, "
    "0x00962fa8:u32[1..16], 0x00962fbe*12/1:u8[0..31], 0x006f6dc4*768/2:u16, 0x00894270*64/0x160:u32, 0x00894274*64/0x160:u32, "
    "0x00894278*64/0x160:u32, 0x0089427c*64/0x160:u32}")
