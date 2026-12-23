#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_dwBridgeVar_878 GP4_GLOBAL(uint32_t, 0x00a69878)
#define g_dwBridgeVar_884 GP4_GLOBAL(uint32_t, 0x00a69884)

#pragma pack(push, 1)
struct Unknown_004feae0 {
    uint32_t playerId;
    uint8_t Unknown04[0x44];
};
#pragma pack(pop)

// Resets the menu item 0xda4, then for fewer than 16 records looks the player id of each used record up
// (through the register bridge) and, when a slot is found, hands its text at +4 to FUN_005b4620 with the
// record index and column 0. Callers read the flags of the last compare.
// FUNCTION: GP4 0x004feae0
void __cdecl FUN_004feae0(gp4::Regs* r, uint32_t count, Unknown_004feae0* records) {
    gp4::Regs c = *r;
    const uint32_t resetArgs[1] = {0xda4};
    gp4::call_regs_cdecl(0x005b4650, c, resetArgs);

    uint32_t flags;
    if (count >= 0x10) {
        flags = gp4::flags::sub32(count, 0x10);
    } else if (count == 0) {
        flags = gp4::flags::logic32(count);
    } else {
        uint32_t index = 0;
        do {
            if (records->playerId != 0) {
                g_dwBridgeVar_878 = 0x00541d06;
                g_dwBridgeVar_884 = records->playerId;
                gp4::call_regs(0x0053d2f5, c);
                const uint32_t slot = g_dwBridgeVar_884;
                if (slot != 0) {
                    const uint32_t args[4] = {0xda4, index, 0, slot + 4};
                    c.eax = slot + 4;
                    gp4::call_regs_cdecl(0x005b4620, c, args);
                }
            }
            ++index;
            ++records;
        } while (index < count);
        flags = gp4::flags::sub32(index, count);
    }
    r->eflags = gp4::flags::merge(r->eflags, flags);
}
GP4_IMPL(0x004feae0, FUN_004feae0, "regs(arg0:u32[0..18], arg1:ptr[0x480]:{0*16/0x48:u32{=0,1,7,0x1f1f,5}}) -> (cf, pf, af, zf, sf, of); pop=8; globals=fuzz:i32+layout=slots_00541d5a+kind_00541cdb+slotsel_00540884+host_00b1bb40; gfields={0x00a6987c:u32, 0x00a69888:u32, 0x00a6988c:u32, 0x00a69890:u32, 0x00a69894:u32, 0x00b2dd0c:nptr[0x100]:bytes, 0x00b40bbc:ptr[0x400]:{0x30:i32{=0,1}, 0x3c4:i32{=0}}}")
