#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_dwBridgeVar_878 GP4_GLOBAL(uint32_t, 0x00a69878)
#define g_dwBridgeVar_880 GP4_GLOBAL(uint32_t, 0x00a69880)
#define g_dwBridgeVar_884 GP4_GLOBAL(uint32_t, 0x00a69884)
#define g_szMenuDraw_NumberTextBuf GP4_ARRAY(char, 0x00823100)

#pragma pack(push, 1)
struct Unknown_004feb50 {
    uint32_t used;
    uint32_t packedTime;
    uint8_t Unknown08[0x40];
};
#pragma pack(pop)

// For fewer than 16 records, formats the packed clock time of each used record (through the register
// bridge) into the number text buffer and hands it to FUN_005b4620 with id 0xda4, the record index and
// column 1. Callers read the flags of the last compare.
// FUNCTION: GP4 0x004feb50
void __cdecl FUN_004feb50(gp4::Regs* r, uint32_t count, Unknown_004feb50* records) {
    uint32_t flags;
    if (count >= 0x10) {
        flags = gp4::flags::sub32(count, 0x10);
    } else if (count == 0) {
        flags = gp4::flags::logic32(count);
    } else {
        gp4::Regs c = *r;
        uint32_t index = 0;
        do {
            if (records->used != 0) {
                g_dwBridgeVar_878 = 0x0052b0ea;
                g_dwBridgeVar_884 = records->packedTime;
                g_dwBridgeVar_880 = (uint32_t)(uintptr_t)g_szMenuDraw_NumberTextBuf;
                gp4::call_regs(0x0053d2f5, c);
                *reinterpret_cast<char*>(static_cast<uintptr_t>(g_dwBridgeVar_880)) = 0;
                const uint32_t args[4] = {0xda4, index, 1, (uint32_t)(uintptr_t)g_szMenuDraw_NumberTextBuf};
                gp4::call_regs_cdecl(0x005b4620, c, args);
            }
            ++index;
            ++records;
        } while (index < count);
        flags = gp4::flags::sub32(index, count);
    }
    r->eflags = gp4::flags::merge(r->eflags, flags);
}
GP4_IMPL(0x004feb50, FUN_004feb50, "regs(arg0:u32[0..18], arg1:ptr[0x480]:{0*16/0x48:u32{=0,1}, 4*16/0x48:u32{0x0c000000,0x0c3b3b63,0x0b0a0905,0,0x0d050509,0x17ffff00,0x0c636363,0x0c050009}}) -> (cf, pf, af, zf, sf, of); pop=8; globals=fuzz:i32+layout=script_all_00835846; gfields={0x00a6987c:u32, 0x00a69888:u32, 0x00a6988c:u32[0..8], 0x00a69890:u32, 0x00a69894:u32, 0x00829752:u8{=0,0,1}, 0x00b2dd0c:nptr[0x100]:bytes, 0x00b40bbc:ptr[0x400]:{0x30:i32{=0xf,0xf,1}, 0x3c4:i32[0..18], 0x3c8:ptr[0x80]:i32[0..0x38]}, 0x00b471c4:ptr[0x100]:{0x10*57/4:nptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=4,4,5}, 8:i32[0..40], 0x18:i32[0..5], 0x20:i32[-1..4], 0x28:ptr[0x40]:i32[0..31], 0x30:u8}}, 0x00b36b0c*0x80/4:nptr[0x10]:{0:u32{=0,0x12345678}}, 0x00b3aacc*0x10/4:nptr[0x10]:{0:u32{=0}}, 0x00b36ac8:i32{=0,1,2,3,5,40}, 0x00b3ab10:i32{=0,1,2,3,5,40}, 0x00b308e0*4/4:nptr[0x20]:{0x10:nptr[0x10]:{0:nptr[0x10]:{0:nptr[0x10]:{0:u32{=0}}}}}}")
