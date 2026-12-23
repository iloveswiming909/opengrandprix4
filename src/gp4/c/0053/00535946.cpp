#include <gp4/gp4.h>
#include <gp4/flags.h>

// Checks that the two savegames loaded over the link belong together: each side builds the 14-byte
// compare record at 0x00822300 and transfers it over the link, first one way (the joiner compares),
// then the other (the host compares). On a mismatch the "different link files" message box is shown.
// CF = 1 on a mismatch or a failed transfer. The result of the first compare is kept in the flags
// across the second transfer (pushfd/popfd).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00535946
void __cdecl Savegame_LinkedLoad_CompareBothPCs_CF(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;

    GP4_GLOBAL(uint8_t, 0x007a93b7) = 0;
    const uint8_t connected = GP4_GLOBAL(uint8_t, 0x007aafd3);
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(connected, 0xffu));
    if (connected >= 0xffu) {
        gp4::call_regs(0x005359c8, c);
        c.ebx = 0x00822300u;
        c.ecx = 0x0eu;
        c.eax &= 0xffffff00u;
        c.edx = (c.edx & 0xffffff00u) | 0x1au;
        gp4::call_regs(0x0054b10c, c);
        if ((c.eflags & gp4::CF) == 0u) {
            const uint8_t role = GP4_GLOBAL(uint8_t, 0x007aafdb);
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(role, 1u));
            if (role == 1u) {
                gp4::call_regs(0x00535a20, c);
            }
            uint32_t verdict = c.eflags;
            gp4::call_regs(0x005359c8, c);
            c.ebx = 0x00822300u;
            c.ecx = 0x0eu;
            c.eax = (c.eax & 0xffffff00u) | 1u;
            c.edx = (c.edx & 0xffffff00u) | 0x1au;
            gp4::call_regs(0x0054b10c, c);
            if ((c.eflags & gp4::CF) != 0u) {
                c.eflags = verdict | gp4::CF;
            } else {
                const uint8_t role2 = GP4_GLOBAL(uint8_t, 0x007aafdb);
                c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(role2, 0u));
                if (role2 == 0u) {
                    c.eflags = verdict;
                    gp4::call_regs(0x00535a20, c);
                    verdict = c.eflags;
                }
                c.eflags = verdict;
                if ((c.eflags & gp4::CF) != 0u) {
                    GP4_GLOBAL(int32_t, 0x0081ea40) += 1;
                    c.esi = 0x00829320u;
                    gp4::call_regs(0x0053c8c8, c);
                    const uint32_t count = GP4_GLOBAL(uint32_t, 0x0081ea40);
                    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::dec32(count, c.eflags));
                    GP4_GLOBAL(uint32_t, 0x0081ea40) = count - 1u;
                    c.eflags |= gp4::CF;
                }
            }
        }
    }

    *r = c;
}
GP4_IMPL(0x00535946, Savegame_LinkedLoad_CompareBothPCs_CF, "regs(ecx:u32) -> (cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=state_0054b978+mode_007aafd3+case_0054fd4d+anim_0052822a+slots_005388ed+cells_00527eae+slot8_005388ba+surfcopy_00549d55+frame_0082fd70+tab_00835846+list_00549db9+pool_00549db9+tbl_0054fbfb+pop_005328eb+save_005359c8+stamp_00535a20; gfields={0x00b2dd0c:ptr[0x2800]:{0x648:u8{=0}},0x00b35afc*4/4:ptr[0x60]:{0x10:i32{=0,1}, 0x50:u32{=0}, 0x4c:u32{=0}},0x009ed5b4:u32{=0},0x0083e69e:u32{=0},0x007a97ac:u32{=9},0x007a97b1:u8{=0x14,0x14,0x1a,0},0x00833291:u8{=9},0x0081ea40:u32{=0,0,0,1},0x008339ae:u8{=0,1,2,3},0x008293ec:u32{=0xffffffff,0,1},0x007aafd3:u8{=0xff,0xff,0xff,0},0x007aafd9:u8{=0xff},0x007aafdb:u8{=0,1},0x007ab1a0:u8{=0,0xff},0x00b1c8c8:u32{=1},0x007ab4b8:u32{=1},0x007aafd0:u8{=0},0x007a97b0:u8{=0},0x007aafda:u8{=0,0,0,1},0x007aafe0:u8{=0,0,0,0xff},0x00b1bb4c:u32{=0},0x00824570*4/4:u32,0x0083321d:u32{=0x0054ac83},0x00833239:u32{=0x0054ba6b,0x0054a5c9},0x00a562e9:u8{=0},0x00829324:u32{=0xffffffff,0,1},0x0082932c:u32[0..0x3ff],0x00829330:u32[0..0x3ff],0x00835846*0x400/4:ptr[64]:layout=msgtxt_00536920,0x00b2cefc:u32{=0,1},0x00b2cf04:u32{=0,0x1234}}; wall=1800")
