#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_abSeason_FinishPosByDriverAndRace GP4_ARRAY(const uint8_t, 0x007c2f2d)
#define g_bSeasonResults_DisplayMode GP4_GLOBAL(uint8_t, 0x008222ef)
#define g_szMenuDraw_NumberTextBuf GP4_ARRAY(char, 0x00823100)

// Writes a positive number (up to three digits) into the menu number text buffer.
static __forceinline void FormatNumber(int value) {
    char* out = g_szMenuDraw_NumberTextBuf;
    if (value > 99) {
        *out = (char)(value / 100) + '0';
        ++out;
    }
    if (value > 9) {
        *out = (char)(value / 10) + '0';
        ++out;
    }
    out[1] = '\0';
    *out = (char)(value % 10) + '0';
}

// Fills the season results table: for each of the 22 result entries the driver's name, the finishing
// position (or points, by display mode) of the 17 races, three blank cells and the championship points.
// The flags on return are those of the loop's final compare (equal).
// FUNCTION: GP4 0x004ffa10
void __cdecl FUN_004ffa10(gp4::Regs* r) {
    gp4::cdecl_<0x005b4650, void>(0x14de);
    gp4::cdecl_<0x005b4650, void>(0x16bb);
    gp4::cdecl_<0x005b4650, void>(0x1705);
    const uint8_t* finishes = g_abSeason_FinishPosByDriverAndRace;
    for (int entry = 0; entry < 22; ++entry, finishes += 17) {
        const int driver = (GP4_ARRAY(const uint8_t, 0x00831a69)[entry] & 0x3f) - 1;
        if (driver < 0) continue;
        gp4::cdecl_<0x005b4620, void>(0x14de, entry, 0, GP4_GLOBAL(uint32_t, 0x0066a658) + driver * 0x18);
        uint8_t mode = g_bSeasonResults_DisplayMode;
        int race;
        for (race = 0; race < 17; ++race) {
            int value = finishes[race];
            if (mode != 0 && value > 6) continue;
            if (mode == 2) value = GP4_ARRAY(const uint8_t, 0x007c3bb1)[value];
            if (value > 0) {
                FormatNumber(value);
                gp4::cdecl_<0x005b4620, void>(0x1705, entry, race, g_szMenuDraw_NumberTextBuf);
                mode = g_bSeasonResults_DisplayMode;
            }
        }
        g_szMenuDraw_NumberTextBuf[0] = '\0';
        gp4::cdecl_<0x005b4620, void>(0x1705, entry, race, g_szMenuDraw_NumberTextBuf);
        gp4::cdecl_<0x005b4620, void>(0x1705, entry, race + 1, g_szMenuDraw_NumberTextBuf);
        gp4::cdecl_<0x005b4620, void>(0x1705, entry, race + 2, g_szMenuDraw_NumberTextBuf);
        const int points = GP4_ARRAY(const uint16_t, 0x007a93fa)[entry];
        if (points > 0) {
            FormatNumber(points);
            gp4::cdecl_<0x005b4620, void>(0x16bb, entry, 0, g_szMenuDraw_NumberTextBuf);
        }
    }
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(0x007c30a3, 0x007c30a3));
}
GP4_IMPL(0x004ffa10, FUN_004ffa10, "regs() -> (cf, pf, af, zf, sf, of); gfields={0x00b2dd0c:nptr[0x100]:bytes, 0x00b428a4:ptr[0x400]:{0x30:i32{=0xf,0xf,1}, 0x3c4:i32{=0,4,12,19,20,24}, 0x3c8:ptr[0x80]:i32[0..0x38]}, 0x00b43018:ptr[0x400]:{0x30:i32{=0xf,0xf,1}, 0x3c4:i32{=0,4,12,19,20,24}, 0x3c8:ptr[0x80]:i32[0..0x38]}, 0x00b43140:ptr[0x400]:{0x30:i32{=0xf,0xf,1}, 0x3c4:i32{=0,4,12,19,20,24}, 0x3c8:ptr[0x80]:i32[0..0x38]}, 0x00b471c4:ptr[0x100]:{0x10*57/4:nptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=4,4,5}, 8:i32[0..40], 0x18:i32[0..5], 0x20:i32[-1..4], 0x28:nptr[0x40]:i32[0..31], 0x30:u8}}, 0x00b36b0c*0x80/4:nptr[0x10]:{0:u32{=0,0x12345678}}, 0x00b3aacc*0x10/4:nptr[0x10]:{0:u32{=0}}, 0x00b36ac8:i32{=0,1,2,3,5,40,0xffd,0xffe,0xfff}, 0x00b3ab10:i32{=0,1,2,3,5,40,0xffd,0xffe,0xfff}, 0x00b308e0*4/4:nptr[0x20]:{0x10:nptr[0x10]:{0:nptr[0x10]:{0:nptr[0x10]:{0:u32{=0}}}}},0x007c2f2d*374:u8{=0,1,6,7,9,10,26,99,100,255}, 0x008222ef:u8{=0,1,2}, 0x00831a69*22:u8{=0,1,2,22,64,65}, 0x007c3bb1*256:u8{=0,1,9,10,99,100,255}, 0x007a93fa*22/2:u16{=0,1,9,10,99,100,255,0xffff}}; maxinsn=400000")
