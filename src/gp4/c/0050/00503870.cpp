#include <gp4/gp4.h>

#pragma pack(push, 1)
struct MenuVarEntry_00503870 { uint32_t Id; uint32_t Value; uint32_t Kind; };
#pragma pack(pop)

// On screens 0x10c and 0x111, finds the menu variable matching the item's address and pushes it to the GUI.
// FUNCTION: GP4 0x00503870
void __cdecl MenuBridge_PushItemVarToGui_Screens10C_111(gp4::Regs* r, uint8_t* item) {
    const uint32_t screen = GP4_GLOBAL(uint32_t, 0x0066a200);
    if (screen != 0x10c && screen != 0x111) return;
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;
    c.esi = reinterpret_cast<uint32_t>(item);
    const MenuVarEntry_00503870* entry = reinterpret_cast<const MenuVarEntry_00503870*>(0x0066a6b0);
    const uint32_t key = *reinterpret_cast<const uint32_t*>(item + 0xe);
    c.ecx = key;
    uint32_t found = 0;
    if (key != 0) {
        found = 0xffffffffu;
        uint32_t id = GP4_GLOBAL(uint32_t, 0x0066a6b0);
        c.edx = id;
        while (id != 0) {
            if (key == entry->Value) {
                if (entry->Id != 0) found = reinterpret_cast<uint32_t>(entry);
                break;
            }
            ++entry;
            id = entry->Id;
            c.edx = id;
        }
    }
    c.eax = found;
    const uint32_t binding[1] = {found};
    gp4::call_regs_stdcall(0x00503f70, c, binding);
    const uint32_t args[1] = {reinterpret_cast<uint32_t>(item)};
    gp4::call_regs_stdcall(0x00503780, c, args);
}
GP4_IMPL(0x00503870, MenuBridge_PushItemVarToGui_Screens10C_111, "regs(edx:u32, arg0:ptr[0x30]:{0xc:u8{=4,0x19}, 0xe:u32{=0x007ab600,0x007ab604,0x007ab608}, 0x22:u32, 0x26:u32}) -> (); pop=4; gfields={0x00abc100:ptr[0x400]:{0*64/12:u32{=0x19a}}, 0x00abc104:ptr[0x400]:{0*64/12:u32{=0x19a}}, 0x00b2dd0c:nptr[0x2800]:{0x648:u8{=0}}, 0x00b35afc*4/4:nptr[0x60]:{0x10:i32{=0,1}, 0x50:u32{=0}, 0x4c:u32{=0}}, 0x009ed5b4:u32{=0,2,4}, 0x00b471c4:ptr[0x100]:{0x10*57/4:ptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=1,2,3,5}, 0x20:i32[-1..4], 0x28:ptr[0x20]:u32{=0,1,2,3,4,5,6,7}}},0x0066a200:u32{=0x10c,0x111,0x10c,0x111,0}, 0x0066a6b0*3/12:u32{=0x34,0x35,0}, 0x0066a6b4*3/12:u32{=0x007ab600,0x007ab604}, 0x0066a6b8*3/12:u32{=0}, 0x0066a6d4:u32{=0}}")
