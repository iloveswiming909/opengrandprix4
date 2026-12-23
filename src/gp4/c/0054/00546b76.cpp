#include <gp4/gp4.h>
#include <gp4/flags.h>

// The two arms of the jump table at 0x00546d48, kept apart so each call stays direct.
static __declspec(noinline) void CallTimeOrGap(gp4::Regs& c) { gp4::call_regs(0x00546df9, c); }
static __declspec(noinline) void CallSpeedOrDiff(gp4::Regs& c) { gp4::call_regs(0x00546e2b, c); }

// pushal/popal register routine: draws the race results list. When the byte [0x81e4fe] is 0xff it is only cleared.
// Otherwise the item at esi gives the rectangle (+4 x, kept in [0x831a83]; +6 y, +8, +0xa) that is queued (0x549db9)
// and latched as the clip rectangle (0x54cd42); the scroll list [esi + 0xe] gives the first row ([+0] >> 4; its low
// four bits are subtracted from y) and a row count ([+4] >> 4) + 1 clamped to [0x831a61] and to the rows left up to
// 0x16 (a negative rest only reaches the empty stub 0x54e232). Each row draws the position, driver name, team name
// and the time, gap, average speed, lap deficit or retirement text of the entry in the result order.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00546b76
void __cdecl ResultsScreen_DrawRaceResultsList(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    const uint8_t state = GP4_GLOBAL(uint8_t, 0x0081e4fe);
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(state, 0xffu));
    if (state == 0xffu) {
        GP4_GLOBAL(uint8_t, 0x0081e4fe) = 0u;
    } else {
        const uint32_t item = c.esi;
        c.ebx = GP4_FIELD(uint16_t, item, 4);
        c.eax = GP4_FIELD(uint16_t, item, 6);
        c.ebp = GP4_FIELD(uint16_t, item, 8);
        c.ecx = GP4_FIELD(uint16_t, item, 0xa);
        gp4::call_regs(0x00531b3d, c);
        gp4::call_regs(0x00549db9, c);
        gp4::call_regs(0x0054cd42, c);
        GP4_GLOBAL(uint32_t, 0x00831a83) = c.ebx;

        c.edi = GP4_FIELD(uint32_t, c.esi, 0xe);
        c.ecx = (GP4_FIELD(uint32_t, c.edi, 4) >> 4) + 1u;
        const uint32_t rowLimit = GP4_GLOBAL(uint32_t, 0x00831a61);
        if (c.ecx > rowLimit) {
            c.ecx = rowLimit;
        }
        const uint32_t top = GP4_FIELD(uint32_t, c.edi, 0);
        c.edx = top >> 4;
        GP4_GLOBAL(uint32_t, 0x00822280) = c.edx;
        c.ebx = top & 0xfu;
        c.eax -= c.ebx;
        gp4::call_regs(0x0054cbd1, c);

        c.eax = 0x16u - c.edx;
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(0x16u, c.edx));
        if (0x16 < static_cast<int32_t>(c.edx)) {
            gp4::Regs stub = c;   // pushfd, pushal ... popal, popfd around the empty stub
            stub.esi = 0x00546bedu;
            gp4::call_regs(0x0054e232, stub);
        }
        if (c.ecx > c.eax) {
            c.ecx = c.eax;
        }
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic32(c.ecx));

        for (uint32_t rows = c.ecx; rows != 0u; --rows) {
            c.ecx = rows;
            c.ebx = GP4_GLOBAL(uint32_t, 0x00822280) + 0x007c31dcu;
            c.eax = GP4_FIELD(uint8_t, c.ebx, 0) & 0x3fu;
            if (c.eax != 0u) {
                c.eax -= 1u;
                GP4_GLOBAL(uint32_t, 0x00822278) = c.eax;
                c.edx = 0x7fffu;
                const uint8_t kind = GP4_ARRAY(const uint8_t, 0x007c2a48)[c.eax];
                if (GP4_GLOBAL(uint8_t, 0x007ad630) != 0u) {
                    if ((kind & 0xc0u) != 0u) {
                        c.edx = 0x1f1fu;
                        GP4_GLOBAL(uint32_t, 0x00aa3580) = 0xffffu;
                        if ((kind & 0x40u) != 0u) {
                            c.edx = 0x7e00u;
                            GP4_GLOBAL(uint32_t, 0x00aa3580) = 0xffff00u;
                        }
                    }
                } else if ((kind & 0xc0u) != 0u) {
                    GP4_GLOBAL(uint32_t, 0x00aa3580) = 0xffffffu;
                }
                c.eax = c.edx;
                gp4::call_regs(0x0054cc96, c);
                c.ebx = GP4_GLOBAL(uint32_t, 0x00831a83);
                gp4::call_regs(0x0054cbca, c);
                c.eax = 7u;
                gp4::call_regs(0x0054cb71, c);

                {
                    const gp4::Regs saved = c;   // pushal ... popal around the position
                    c.eax = GP4_GLOBAL(uint32_t, 0x00822280) + 1u;
                    gp4::call_regs(0x00546795, c);
                    const uint32_t flags = c.eflags;
                    c = saved;
                    c.eflags = flags;
                }

                c.ebx = GP4_GLOBAL(uint32_t, 0x00831a83) + 0x3du;
                gp4::call_regs(0x0054cbca, c);
                c.eax = 1u;
                gp4::call_regs(0x0054cb71, c);
                c.esi = GP4_GLOBAL(uint32_t, 0x00822278) + 0xb90u;
                gp4::call_regs(0x0054d1a2, c);
                c.ebx = GP4_GLOBAL(uint32_t, 0x00831a83) + 0xefu;
                gp4::call_regs(0x0054cbca, c);
                c.eax = GP4_GLOBAL(uint32_t, 0x00822278);
                gp4::call_regs(0x005484eb, c);
                const uint32_t team = c.eax;
                c.esi = team + 0xba6u;
                gp4::call_regs(0x0054d1a2, c);
                c.esi = team;

                c.edi = 0x00823100u;
                c.esi = (GP4_GLOBAL(uint32_t, 0x00822278) << 2) + 0x007c3208u;
                c.eax = GP4_FIELD(uint32_t, c.esi, 0);
                const int32_t value = static_cast<int32_t>(c.eax);
                if (c.eax != 0x08000000u && value >= 0) {
                    uint32_t form = GP4_GLOBAL(uint8_t, 0x008222ed);
                    if (form >= 2u) {
                        form = 1u;
                    }
                    c.ebx = (form << 2) + 0x00546d48u;
                    if (form == 0u) {
                        CallTimeOrGap(c);
                    } else {
                        CallSpeedOrDiff(c);
                    }
                } else if (c.eax != 0x08000000u && value > -1000) {
                    c.ebx = 0u;
                    gp4::call_regs(0x0054dacb, c);
                    c.esi = 0x275u;
                    if (c.eax != 0xffffffffu) {
                        c.esi = 0x276u;
                    }
                    gp4::call_regs(0x0054d798, c);
                } else if (c.eax != 0x80000000u) {
                    c.eax = 0u - c.eax - 1000u;
                    if (c.eax > 9u) {
                        c.eax = 9u;
                    }
                    c.eax += 0x609u;
                    c.esi = c.eax;
                    gp4::call_regs(0x0054d798, c);
                } else {
                    c.esi = 0x27bu;
                    gp4::call_regs(0x0054d798, c);
                }
                GP4_FIELD(uint8_t, c.edi, 0) = 0u;
                c.esi = 0x00823100u;
                c.ebx = GP4_GLOBAL(uint32_t, 0x00831a83) + 0x22fu;
                gp4::call_regs(0x0054d708, c);
                gp4::call_regs(0x0054d211, c);
            }
            GP4_GLOBAL(uint32_t, 0x00822280) += 1u;
            c.ebx = 0u;
            c.eax = 0x10u;
            gp4::call_regs(0x0054cc0a, c);
            c.ecx = rows - 1u;
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::dec32(rows, c.eflags));
        }
    }

    gp4::call_regs(0x0054cd61, c);
    r->eflags = gp4::flags::merge(r->eflags, c.eflags);
}
GP4_IMPL(0x00546b76, ResultsScreen_DrawRaceResultsList, "regs(esi:ptr[0x18]:{4:u16, 6:u16, 8:u16, 0xa:u16, 0xe:ptr[0x10]:{0:u32[0..0x2f], 4:u32[0..0x1ff]}}) -> (cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=list_00549db9+script_all_00835846+textout_0054d211; gfields={0x0081e4fe:u8{=0xff,0,0,1}, 0x007c31dc*44/1:u8{=0,1,2,5,0x16,0x3f,0x40,0x41,0x96,0xd6}, 0x007c3208*63/4:u32{=0,1,1000,5000,360000000,0x08000000,0x7fffffff,0x80000000,0xffffffff,0xfffffffe,0xfffffc19,0xfffffc18,0xfffffc17,0xfffffc14,0xfffffc0f,0xfffffbf0}, 0x007c2a48*64/1:u8{=0,0x40,0x80,0xc0,1,0x45,0x96}, 0x008222ed:u8{=0,1,2,5}, 0x007ad630:u8{=0,1}, 0x00831a61:u32{=0,1,2,3,5,22,30}, 0x00831a55:u32{=0,1,100,0x10000000,0xffffffff}, 0x00831a59:u32{=0,1,100,0x10000000,0xffffffff}, 0x00831a5d:u32{=0,1,3,100,1000}, 0x008222ec:u8{=0xff,0xff,0}, 0x00831a3d:u32{=0,100,5000,0x7fffffff,0x80000000}, 0x00831a45:u32{=0,100,5000,0x7fffffff,0x80000000}, 0x00831a49:u32{=0,100,5000,0x7fffffff,0x80000000}, 0x007ad8ac:u16{=0,1}, 0x00822248:i32, 0x00831a41:u32{=0,1,100,0x10000000,0xffffffff}, 0x0082974a:u8{=0,1,0xff}, 0x00aa2d48:u32}")
