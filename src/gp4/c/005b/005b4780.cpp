#include <gp4/gp4.h>

#define DAT_009ed5b4 GP4_GLOBAL(uint32_t, 0x009ed5b4)
#define DAT_009ed5b8 GP4_GLOBAL(uint32_t, 0x009ed5b8)
#define DAT_009ed5bc GP4_GLOBAL(uint32_t, 0x009ed5bc)
#define DAT_00b2dcec GP4_GLOBAL(uint32_t, 0x00b2dcec)
#define DAT_00b2dcf0 GP4_GLOBAL(uint32_t, 0x00b2dcf0)
#define DAT_00b2dcf4 GP4_GLOBAL(uint32_t, 0x00b2dcf4)
#define DAT_00b2dcfc GP4_GLOBAL(uint32_t, 0x00b2dcfc)
#define DAT_00b2dd00 GP4_GLOBAL(uint32_t, 0x00b2dd00)
#define g_dwGuiManagerPtr GP4_GLOBAL(void*, 0x00b2dd0c)
#define DAT_00b2dd10 GP4_GLOBAL(uint32_t, 0x00b2dd10)
#define DAT_00b2dd14 GP4_GLOBAL(uint32_t, 0x00b2dd14)
#define DAT_00b2dd18 GP4_GLOBAL(uint32_t, 0x00b2dd18)

// Makes the manager of the menus and loads the first one; does nothing, with al = 0, when there is one already.
// FUNCTION: GP4 0x005b4780
void __cdecl GuiMgr_CreateAndLoadMenu(gp4::Regs* r) {
    if (g_dwGuiManagerPtr != nullptr) {
        r->eax = gp4::seh_head() & 0xffffff00u;
        r->ecx = gp4::seh_head();
        return;
    }

    const uint32_t d3dDevice = GP4_REGS_ARG(0, uint32_t);
    const uint32_t directInput = GP4_REGS_ARG(1, uint32_t);
    const uint32_t d3dEngine = GP4_REGS_ARG(2, uint32_t);
    const uint32_t menuPath = GP4_REGS_ARG(3, uint32_t);
    const uint32_t softwareMode = GP4_REGS_ARG(4, uint32_t);
    const uint32_t soundFirst = GP4_REGS_ARG(5, uint32_t);
    const uint32_t soundSecond = GP4_REGS_ARG(6, uint32_t);
    const uint32_t musicFirst = GP4_REGS_ARG(7, uint32_t);
    const uint32_t musicSecond = GP4_REGS_ARG(8, uint32_t);
    const uint32_t startupValue = GP4_REGS_ARG(10, uint32_t);
    const uint32_t menuId = GP4_REGS_ARG(11, uint32_t);
    const uint32_t language = GP4_REGS_ARG(13, uint32_t);
    const uint32_t cdPath = GP4_REGS_ARG(14, uint32_t);
    const uint32_t* const miscPtr = GP4_REGS_ARG(12, const uint32_t*);

    DAT_00b2dd10 = *miscPtr;
    DAT_009ed5b4 = startupValue;
    DAT_009ed5b8 = soundFirst;
    DAT_009ed5bc = soundSecond;
    DAT_00b2dd00 = musicFirst;
    DAT_00b2dcfc = musicSecond;

    gp4::thiscall_<0x005b5050, int32_t>(&DAT_00b2dcf0, d3dDevice, directInput, d3dEngine, softwareMode);

    void* manager = (void*)gp4::cdecl_<0x00446a40, int32_t>(0x2794);
    GP4_WRITE_REGS_ARG(12, void*, manager);  // the original keeps the new block in its argument
    if (manager != nullptr) {
        manager = (void*)gp4::thiscall_<0x005b57d0, int32_t>(manager, menuPath, language, cdPath);
    }
    g_dwGuiManagerPtr = manager;

    gp4::stdcall_<0x005b73b0, void>(soundFirst, soundSecond);
    gp4::thiscall_<0x005b7390, void>(g_dwGuiManagerPtr, musicFirst, musicSecond);
    gp4::thiscall_<0x005b5bc0, int32_t>(g_dwGuiManagerPtr, menuId, DAT_00b2dd18, DAT_00b2dcec, DAT_00b2dcf4);
    if (DAT_00b2dd14 != 0) {
        gp4::thiscall_<0x005b6ee0, int32_t>(g_dwGuiManagerPtr, DAT_00b2dd14, 0, 0, 0);
    }
    r->eax = 1;
    r->ecx = gp4::seh_head();
}
GP4_IMPL(0x005b4780, GuiMgr_CreateAndLoadMenu, "regs(arg0:u32, arg1:u32, arg2:u32, arg3:u32, arg4:u32, arg5:u32, arg6:u32, arg7:u32, arg8:u32, arg9:u32, arg10:u32, arg11:u32, arg12:ptr[4]:bytes, arg13:u32, arg14:u32) -> (eax, ecx); gfields={0x00b2dd0c:u32{=0,0,0,1}, 0x00b2dd14:u32{=0,1,0x1234}, 0x00b2dcf4:u32, 0x00b2dcec:u32, 0x00b2dd18:u32}; model=0x5b5050+0x446a40+0x5b57d0+0x5b73b0+0x5b7390+0x5b5bc0+0x5b6ee0")
