#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_dwGP2001Menu_IsActive GP4_GLOBAL(int32_t, 0x00abc07c)
#define DAT_00a5b458 GP4_GLOBAL(int32_t, 0x00a5b458)
#define DAT_00a5b45c GP4_GLOBAL(int32_t, 0x00a5b45c)
#define g_dwMenuBridge_CurControlMapPtr GP4_GLOBAL(uint32_t, 0x00aa2d38)
#define g_nMenuBridge_ExpectedScreenId GP4_GLOBAL(int32_t, 0x00aa2d3c)
#define g_nMenuEventCurrentScreenID GP4_GLOBAL(int32_t, 0x0066a200)
#define DAT_0066a204 GP4_GLOBAL(int32_t, 0x0066a204)
#define DAT_00abc060 GP4_GLOBAL(int32_t, 0x00abc060)
#define g_nMenuBridge_QueueWriteIdx GP4_GLOBAL(int32_t, 0x00abc068)
#define g_nMenuBridge_QueueReadIdx GP4_GLOBAL(int32_t, 0x00abc06c)
#define g_nMenuBridge_ScreenChangePending GP4_GLOBAL(int32_t, 0x00abc070)
#define g_nMenuBridge_ScreenChangeFromScreenId GP4_GLOBAL(int32_t, 0x00abc074)
#define DAT_00abc09c GP4_GLOBAL(uint8_t, 0x00abc09c)
#define DAT_00abc0a0 GP4_GLOBAL(int32_t, 0x00abc0a0)
#define DAT_00abc0a4 GP4_GLOBAL(int32_t, 0x00abc0a4)

typedef void(__stdcall* OutputDebugStringA_t)(const char*);

#pragma pack(push, 1)
struct GuiEvent {
    GuiEvent* Next;
    int32_t Type;
    int32_t Code;
    int32_t* Data;
};
#pragma pack(pop)

// Pumps window messages, then walks the GUI event list returned by 0x005b4930: menu key codes of
// type-10 events are dispatched, the current screen id is tracked against the expected one, and every
// event is handed to MenuBridge_HandleGuiEvent. Returns whether the bridge's event queue is non-empty
// (1 when the GP2001 menu is not active).
// FUNCTION: GP4 0x00500080
void __cdecl MenuBridge_PollGuiEvents(gp4::Regs* r) {
    gp4::cdecl_<0x005086b0, int32_t>();
    if (g_dwGP2001Menu_IsActive == 0) {
        r->eax = 1;
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(0)); // those of `cmp eax, ebx` (0, 0)
        return;
    }
    if (DAT_00a5b458 != 0) {
        gp4::cdecl_<0x00500ec0, int32_t>(-1);
        DAT_00a5b45c = 0;
    }
    if (g_dwMenuBridge_CurControlMapPtr == 0x006684e8) {
        gp4::cdecl_<0x00507840, int32_t>();
    }
    GuiEvent* event = reinterpret_cast<GuiEvent*>(gp4::cdecl_<0x005b4930, int32_t>());
    const OutputDebugStringA_t debugString = GP4_IAT(OutputDebugStringA_t, 0x005f0290);
    if (DAT_00a5b458 != 0) {
        debugString(GP4_ARRAY(const char, 0x0066a5a8));
        event->Type = 0;
        event->Next = 0;
        DAT_00a5b458 = 0;
    }
    int32_t* slots = GP4_ARRAY(int32_t, 0x00abbf60);
    for (int i = 0; i < 0x10; i++) {
        slots[i] = -1;
    }
    DAT_00abc060 = 0;
    while (event != 0) {
        if (event->Type == 0xa && event->Data != 0) {
            int32_t code = event->Code;
            if (code == 0x5f) {
                if (g_nMenuBridge_ScreenChangePending == 0) {
                    g_nMenuBridge_ScreenChangePending = 1;
                    g_nMenuBridge_ScreenChangeFromScreenId = g_nMenuEventCurrentScreenID;
                }
            } else if (code == 0x1d) {
                gp4::cdecl_<0x00501150, int32_t>();
            } else if (code == 0x2b) {
                gp4::cdecl_<0x005012f0, int32_t>();
            } else if (code == 0x1e) {
                gp4::cdecl_<0x005015e0, int32_t>();
            } else if (code == 0x1a) {
                gp4::cdecl_<0x00503070, int32_t>();
            } else if (code == 1 || code == 0x52) {
                if (DAT_00abc09c != 0) {
                    gp4::thiscall_<0x004ddbe0, int32_t>(GP4_GLOBAL(void*, 0x00a539c0));
                    gp4::cdecl_<0x004521d0, void>();
                    gp4::thiscall_<0x00451b20, void>(GP4_GLOBAL(void**, 0x00a4dc28)[1]);
                    gp4::thiscall_<0x00451bb0, void>(GP4_GLOBAL(void**, 0x00a4dc28)[1]);
                    gp4::thiscall_<0x00451c90, void>(GP4_GLOBAL(void**, 0x00a4dc28)[1]);
                    debugString(GP4_ARRAY(const char, 0x0066a578));
                    debugString(GP4_ARRAY(const char, 0x0066a548));
                    gp4::cdecl_<0x00495ee0, int32_t>();
                    DAT_00abc09c = 0;
                }
                gp4::cdecl_<0x005b4af0, int32_t>(0x2d5, 0);
            }
            debugString(GP4_ARRAY(const char, 0x0066a524));
            g_nMenuEventCurrentScreenID = event->Code;
            if (g_nMenuBridge_ScreenChangePending == 0 &&
                g_nMenuBridge_ExpectedScreenId != g_nMenuEventCurrentScreenID) {
                debugString(GP4_ARRAY(const char, 0x0066a4a0));
                g_nMenuBridge_QueueReadIdx = 0;
                g_nMenuBridge_QueueWriteIdx = 0;
                if (g_nMenuBridge_ScreenChangePending == 0) {
                    g_nMenuBridge_ScreenChangePending = 1;
                    g_nMenuBridge_ScreenChangeFromScreenId = g_nMenuEventCurrentScreenID;
                }
                gp4::cdecl_<0x005b4ac0, void>(g_nMenuBridge_ExpectedScreenId, 1);
            }
            if (g_nMenuBridge_ScreenChangePending != 0 &&
                g_nMenuBridge_ScreenChangeFromScreenId == g_nMenuEventCurrentScreenID) {
                g_nMenuBridge_ScreenChangePending = 0;
            }
            DAT_0066a204 = *event->Data;
            DAT_00abc0a0 = gp4::cdecl_<0x005b4e50, int32_t>(g_nMenuEventCurrentScreenID);
            DAT_00abc0a4 = gp4::cdecl_<0x005b4e70, int32_t>(g_nMenuEventCurrentScreenID);
        }
        gp4::stdcall_<0x005002d0, int32_t>(event);
        event = event->Next;
    }
    const uint32_t pending = g_nMenuBridge_QueueReadIdx != g_nMenuBridge_QueueWriteIdx;
    DAT_00a5b458 = 0;
    r->eax = pending;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(pending)); // those of `and eax, 0xff`
}
GP4_IMPL(0x00500080, MenuBridge_PollGuiEvents, "regs() -> (eax, cf, pf, af, zf, sf, of);globals=fuzz:i32; emu=skip:win32 GetPrivateProfileStringA; gfields={0x0066b410:u32{=0}, 0x0066b498:u32{=0}, 0x00abc07c:u32{=0,1,1,1}, 0x00a5b458:u32{=0}, 0x00aa2d38:u32{=0x006684e8,0x00668000}, 0x00b1b3e0:i32{=0,1,2}, 0x00a562e9:u8{=0}, 0x0066a200:i32{=1,2,3}, 0x00aa2d3c:i32{=1,2,3}, 0x00abc070:i32{=0,1}, 0x00abc074:i32{=1,2,3}, 0x00abc09c:u8{=0,1}, 0x00a539c0:ptr[0x100]:{4:ptr[0x100]:bytes}, 0x00a4dc28:ptr[0x20]:{4:ptr[0xbb0]:{8:u32{=0}, 0xb80:u32{=0}, 0xb84:u32{=0}, 0xba0:u32{=0}}, 8:ptr[0x10]:{0:ptr[0x10]:{4:u32{=0x005a82b0}, 8:u32{=0x005a82b0}}}}, 0x00b2dd0c:ptr[0x26d0]:{0x648:u8{=0}, 0x2694:u8{=1}, 0x2696:u8{=0}}, 0x00b2dd04:u32{=0}, 0x00b2dd1c:u32{=0}, 0x00b47670:ptr[0x18]:{0:nptr[0x18]:{0:u32{=0}, 4:u32{=0xa,0xa,0xa,0,1}, 8:u32{=0x5f,0x1d,0x2b,0x1e,0x1a,1,0x52,3}, 0xc:nptr[0x10]:bytes, 0x10:u32, 0x14:u32}, 4:u32{=0xa,0xa,0xa,0,1}, 8:u32{=0x5f,0x1d,0x2b,0x1e,0x1a,1,0x52,3}, 0xc:nptr[0x10]:bytes, 0x10:u32, 0x14:u32}, 0x00b2dcf8:u8{=0}, 0x00b1d3dc:u32{=0}, 0x00b35afc*96/4:ptr[0x100]:{0x10:i32{=0}, 0x4c:u32{=0}, 0x50:u32{=0}}, 0x009ed5b4:u32{=0,2,4}, 0x00b3de1c:ptr[0x400]:{0x30:u32{=0xb}}, 0x00b3ed28:ptr[0x40]:{0x30:u32{=0xb}}, 0x00b3d52c*8/4:nptr[0x400]:{0:ptr[0x100]:{0x78:u32{=0x005ab250}}, 0x30:u32{=0}}, 0x00b421ac:ptr[0x40]:{0x30:i32{=0,1}}, 0x00b471c4:ptr[0x100]:{0x10*57/4:ptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=4,5,5}, 0x20:i32[-1..4], 0x28:ptr[0x20]:u32{=0,1,2,3,4,5,6,7}}}}")
