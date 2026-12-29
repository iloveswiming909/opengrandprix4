#include <gp4/gp4.h>

#define g_dwGP2001Menu_IsActive GP4_GLOBAL(int32_t, 0x00abc07c)

#pragma pack(push, 1)
struct MsgNode_005047a0 {
    MsgNode_005047a0* Next00;
    uint32_t Kind04;
    uint32_t Code08;
    uint32_t Field0c;
    uint32_t Field10;
    uint32_t Field14;
};
#pragma pack(pop)

// While the menu is active, selects the screen at table[index] via 0x005b4ac0, then pumps
// message lists from 0x005b4930: kind 0xd forwards (code, 1) to 0x005b4d80, and a kind 0xa
// message whose code is not in the table at 0x0066b95c (and not 0x159) ends the loop.
// FUNCTION: GP4 0x005047a0
void __stdcall FUN_005047a0(int32_t index) {
    if (g_dwGP2001Menu_IsActive == 0) {
        return;
    }
    uint32_t* table = GP4_ARRAY(uint32_t, 0x0066b95c);
    gp4::Regs r{};
    r.eax = static_cast<uint32_t>(index);
    r.ecx = table[index];
    const uint32_t args[2] = {table[index], 0};
    gp4::call_regs_cdecl(0x005b4ac0, r, args);
    for (;;) {
        MsgNode_005047a0* node = nullptr;
        do {
            node = reinterpret_cast<MsgNode_005047a0*>(gp4::cdecl_<0x005b4930, int32_t>());
        } while (node == nullptr);
        for (;;) {
            uint32_t first = table[0];
            if (node->Kind04 == 0xd) {
                gp4::cdecl_<0x005b4d80, void>(static_cast<int32_t>(node->Code08), 1);
            } else if (node->Kind04 == 0xa && node->Code08 != 0x159) {
                uint32_t i = 0;
                if (first != 0) {
                    uint32_t eax = first;
                    for (;;) {
                        if (eax == node->Code08) {
                            break;
                        }
                        eax = table[i + 1];
                        i++;
                        if (eax == 0) {
                            break;
                        }
                    }
                }
                if (table[i] == 0) {
                    return;
                }
            }
            node = node->Next00;
            if (node == nullptr) {
                break;
            }
        }
    }
}
GP4_IMPL(0x005047a0, FUN_005047a0,
         "stdcall(i32{=0,1,2,3}) -> void; gfields={0x00abc07c:u32{=0,1},0x0066b95c:u32{=0,1},0x0066b960:u32{=2},0x0066b964:u32{=3},0x0066b968:u32{=0},0x00b2dd0c:ptr[0x2800]:{0x648:u8{=0},0x2694:u8{=1},0x2696:u8{=0}},0x00b2dd04:nptr[0x18]:{0:nptr[0x18]:{0:u32{=0}}},0x00b2dd1c:ptr[0x18]:{4:u32{=10},8:u32{=0x9999}},0x00b47670:ptr[0x18]:{0:ptr[0x18]:{0:ptr[0x18]:{0:ptr[0x18]:{0:ptr[0x18]:{0:u32{=0},4:u32{=7},8:u32{=0x777}},4:u32{=13},8:u32{=5}},4:u32{=10},8:u32{=0x159}},4:u32{=10},8:u32{=2}},4:u32{=10},8:u32{=0x9999}},0x00b2dcf8:u8{=0},0x00b1d3dc:u32{=0},0x00b35afc*4/4:nptr[0x60]:{0x10:i32{=0,1},0x50:u32{=0},0x4c:u32{=0}},0x009ed5b4:u32{=0,2,4},0x00b3d52c*8/4:nptr[0x100]:{0:ptr[0x100]:{0x78:u32{=0x005ab250}}}}")
