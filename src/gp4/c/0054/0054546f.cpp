#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_nResults_RowIndex GP4_GLOBAL(uint32_t, 0x00822280)
#define g_abRace_ResultOrder_22 GP4_ARRAY(uint8_t, 0x007c31dc)
#define g_anRace_TimeAtLine GP4_ARRAY(int32_t, 0x007c3208)
#define g_abChamp_PointsByFinishPos GP4_ARRAY(uint8_t, 0x007c3bb2)

// Prints the driver race points page (text 0x363): for the first 10 places of the result order, each
// classified driver that scores points gets a row with the position, name and points.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054546f
void __cdecl ResultPrint_DriverRacePoints(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    gp4::call_regs(0x0054acd3, c);
    if (c.eflags & 1u) {
        const uint32_t orientation[1] = {1u};
        gp4::call_regs_stdcall(0x00544911, c, orientation);
        if (!(c.eflags & 1u)) {
            c.esi = 0x363;
            gp4::call_regs(0x00545efe, c);
            gp4::call_regs(0x00545afa, c);
            gp4::call_regs(0x00545b4e, c);
            uint32_t place = 0;
            g_nResults_RowIndex = 0;
            do {
                c.ebx = 0x007c31dc + place;
                c.esi = 0x007c3bb2 + place;
                const uint32_t driver = static_cast<uint32_t>(g_abRace_ResultOrder_22[place] & 0x3f) - 1u;
                c.eax = driver;
                if (driver < 0x16u) {
                    const int32_t time = g_anRace_TimeAtLine[driver];
                    c.edx = static_cast<uint32_t>(time);
                    if (c.edx != 0x80000000u && time > -1000 && g_abChamp_PointsByFinishPos[place] != 0) {
                        c.eax = g_nResults_RowIndex + 8;
                        const uint32_t position[2] = {0x13u, c.eax};
                        gp4::call_regs_stdcall(0x00546293, c, position);
                        c.eax = g_nResults_RowIndex + 1;
                        c.edi = 0x00823100;
                        gp4::call_regs(0x00546740, c);
                        c.esi = 0x00823100;
                        gp4::call_regs(0x005461e9, c);
                        const uint32_t nameColumn[1] = {0x16u};
                        gp4::call_regs_stdcall(0x005462cb, c, nameColumn);
                        c.eax = driver;
                        gp4::call_regs(0x00545ea5, c);
                        c.esi = 0x007c3bb2 + place;
                        const uint32_t pointsColumn[1] = {0x3cu};
                        gp4::call_regs_stdcall(0x005462cb, c, pointsColumn);
                        c.eax = g_abChamp_PointsByFinishPos[place];
                        c.ebx &= 0xffff00ffu;
                        c.edi = 0x00823100;
                        gp4::call_regs(0x0054642c, c);
                        c.esi = 0x00823100;
                        gp4::call_regs(0x005461e9, c);
                    }
                }
                ++place;
                g_nResults_RowIndex = g_nResults_RowIndex + 1;
            } while (g_nResults_RowIndex < 10u);

            c.esi = 0x007c3bb2 + place;
            uint32_t scoring = 0;
            while (g_abChamp_PointsByFinishPos[scoring] != 0) {
                ++scoring;
            }
            c.ebx = 0x007c3bb2 + scoring;
            c.ecx = scoring + 0xa;
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::add32(scoring, 0xau));
            gp4::call_regs(0x00544993, c);
            gp4::call_regs(0x0054ad3c, c);
        }
    }
    r->eax = c.eax;
    r->ecx = c.ecx;
    r->edx = c.edx;
}
GP4_IMPL(0x0054546f, ResultPrint_DriverRacePoints, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ecx, edx); globals=fuzz:i32+layout=script_all_00835846+cursor_00545f09+surf_0054654a; gfields={0x007c31dc*10:u8{=0,1,2,3,22,23,0x41}, 0x007c3208*22:u32{=0,0x80000000,0xfffffc18,0xfffffc19,60000,0xffffffff}, 0x007c3bb2*11:u8{=0,1,2,6,10}, 0x007c3bbd:u8{=0}}; model=0x544911+0x544993+0x545afa+0x545b4e+0x5461e9+0x54acd3+0x54ad3c")
