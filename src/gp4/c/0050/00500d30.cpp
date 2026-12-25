#include <gp4/gp4.h>

#define g_nMenuEventCurrentScreenID GP4_GLOBAL(uint32_t, 0x0066a200)
#define DAT_00642bf0 GP4_GLOBAL(uint32_t, 0x00642bf0)
#define g_nGfx_CurrentResolutionMode GP4_GLOBAL(uint32_t, 0x007ad87c)
#define g_nGuiChoice_SelectedValue GP4_GLOBAL(uint32_t, 0x00abc084)

// Applies a menu control's edited value directly on the screens that keep their variable table
// in the menu bridge, with the resolution and car-setup special cases handled after the table store.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00500d30
void __cdecl MenuBridge_ApplyValueChangeDirect(int32_t controlId, void* value, int32_t guiControlId) {
    uint32_t table = 0;
    bool usesMainVarTable = false;
    const uint32_t screen = g_nMenuEventCurrentScreenID;
    if (screen == 0x1e || screen == 0x130 || screen == 0x107 || screen == 0x132) {
        table = 0x0066b338;
        usesMainVarTable = true;
    } else if (screen == 0x1d || screen == 0x106) {
        table = 0x0066b410;
    } else if (screen == 0x2b) {
        table = 0x0066b498;
    }

    if (table != 0) {
        const int32_t entry = gp4::stdcall_<0x00503b30, int32_t>(controlId, (int32_t)table);
        if (entry != 0 && entry != -1) {
            gp4::stdcall_<0x00503d50, int32_t>(entry, (int32_t)value);
            if (usesMainVarTable && gp4::cdecl_<0x005b4ce0, int32_t>(guiControlId) != 0xa) {
                gp4::cdecl_<0x005015e0, void>();
            }
        }
    }

    if (g_nMenuEventCurrentScreenID == 0x2b) {
        if (controlId == 0x20b) {
            const uint8_t enabled = *reinterpret_cast<uint8_t*>(DAT_00642bf0 + 0x32);
            gp4::cdecl_<0x005b4da0, void>(0x1495, enabled == 0 ? 0 : 1);
            return;
        }
    } else if (g_nMenuEventCurrentScreenID == 0x1d && controlId == 0x4b) {
        const uint32_t selected = *reinterpret_cast<uint32_t*>(value);
        const uint32_t previous = g_nGfx_CurrentResolutionMode;
        g_nGuiChoice_SelectedValue = selected;
        const int32_t switched = gp4::cdecl_<0x00500ec0, int32_t>((int32_t)selected);
        if ((switched & 0xff) == 0) {
            gp4::cdecl_<0x00500ec0, int32_t>((int32_t)previous);
        }
        return;
    }

    if (controlId == 0x276) {
        gp4::stdcall_<0x00503a20, void>((int32_t)*reinterpret_cast<uint8_t*>(value));
    }
}
GP4_IMPL(0x00500d30, MenuBridge_ApplyValueChangeDirect, "cdecl(i32{=0,1,2,3,0x4b,0x20b,0x276}, ptr[0x10]:{0:u32[0..3]}, i32{=0,1,2,3}) -> void; gfields={0x0066a200:u32{=0,0x1d,0x1e,0x2b,0x106,0x107,0x130,0x132}, 0x00642bf0:ptr[0x40]:{0x32:u8{=0,1}}, 0x007ad87c:u32[0..3], 0x00b2dd0c:u32{=0}, 0x007ab190:u8{=1}, 0x007ab195:u8{=0}, 0x00a562e9:u8{=0}, 0x00abc0b0:u32{=0}, 0x00a6fe68:u32{=0}, 0x00a4a2d4:u32{=1}, 0x0066b338:u32{=1,2,3}, 0x0066b33c:ptr[0x40]:bytes, 0x0066b340:u32{=1}, 0x0066b344:u32{=0}, 0x0066b410:u32{=1,2,3}, 0x0066b414:ptr[0x40]:bytes, 0x0066b418:u32{=1}, 0x0066b41c:u32{=0}, 0x0066b498:u32{=1,2,3}, 0x0066b49c:ptr[0x40]:bytes, 0x0066b4a0:u32{=1}, 0x0066b4a4:u32{=0}}; emu=skip:win32 GetPrivateProfileStringA")
