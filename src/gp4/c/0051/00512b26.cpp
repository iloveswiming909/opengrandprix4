#include <gp4/gp4.h>
#include <gp4/flags.h>

enum { kCmdLeaveMenus = 3, kCmdBackToMenus = 4, kCmdEnterGame3D = 5, kCmdFileError = 0x3d };
static const uint32_t kLoadError = 0x007a93e6;  // g_bFileLoad_ErrorFlag
static const uint32_t kIsD3DMode = 0x007ad869;  // g_bGfx_D3DModeFlag_AlwaysFF

static __declspec(noinline) void RunCommand(gp4::Regs* r, uint32_t opcode)
{
    r->eax = (r->eax & 0xffff0000u) | opcode;
    gp4::call_regs(0x00531f9c, *r);  // DispatchCommand_ByOpcodeTable
}

static __declspec(noinline) void ClearTrackTextures(gp4::Regs* r)
{
    gp4::call_regs(0x00510fee, *r);  // TrackTex_ClearPerSegSlotTable
}

// The registers are kept (pushal/popal).
static __declspec(noinline) void InitGame3D(gp4::Regs* r)
{
    gp4::Regs saved = *r;
    gp4::call_regs(0x00495f00, saved);  // D3D_MenuToGameInit
    r->eflags = saved.eflags;
}

// Leaves the menus and loads the textures of the track. Returns false when a file is missing.
static bool LoadTextures(gp4::Regs* r)
{
    RunCommand(r, kCmdLeaveMenus);
    if (GP4_GLOBAL(uint8_t, kIsD3DMode) != 0) {
        RunCommand(r, kCmdEnterGame3D);
    }
    gp4::call_regs(0x00512b10, *r);  // GameFlow_EnterRace_RetStub
    GP4_GLOBAL(uint32_t, 0x00874fb8) = 0;
    if (GP4_GLOBAL(uint8_t, 0x007ad844) == 0xff) {
        GP4_GLOBAL(uint32_t, 0x00874fb8) = 1;
    }
    gp4::call_regs(0x0051d035, *r);  // Core_RemovedInitCall_RetStub
    ClearTrackTextures(r);
    GP4_GLOBAL(uint8_t, kLoadError) = 0;
    r->esi = GP4_GLOBAL(uint32_t, 0x006975e4);  // g_dwTrackData_AfterCamSectionPtr
    gp4::call_regs(0x0051ce57, *r);             // TexLoad_LoadBuiltinAndTrackJams_ESI_CF
    return GP4_GLOBAL(uint8_t, kLoadError) != 0xff;
}

// Changes from the menus to the 3D game. When a texture file is missing, goes back to the menus and asks whether to try
// again; returns CF set when the player gives up.
// FUNCTION: GP4 0x00512b26
void __cdecl GameFlow_EnterRaceFromMenus_CF(gp4::Regs* r)
{
    while (!LoadTextures(r)) {
        RunCommand(r, kCmdBackToMenus);
        RunCommand(r, kCmdFileError);
        const uint32_t answer = r->eax < 1 ? 0 : 1;
        // The original leaves the address of its jump table entry in eax.
        r->eax = 0x00512be4 + answer * 4;
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::add32(answer * 4, 0x00512be4u));
        if (answer != 0) {
            r->eflags |= gp4::flags::CF;
            return;
        }
    }
    InitGame3D(r);
    GP4_GLOBAL(uint8_t, 0x006975e8) = 0xff;
    if (GP4_GLOBAL(uint8_t, kIsD3DMode) == 0) {
        RunCommand(r, kCmdEnterGame3D);
    }
    gp4::call_regs(0x00510efb, *r);  // ScreenFade_FadeOutBlocking
    ClearTrackTextures(r);
    GP4_GLOBAL(uint8_t, 0x0088fdd7) = 0xff;  // g_bGameFlow_In3DRace
    r->eflags &= ~gp4::flags::CF;
}
GP4_IMPL(0x00512b26, GameFlow_EnterRaceFromMenus_CF, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x531fd8+0x53205f+0x51ce57+0x495f00+0x510efb+0x532065+0x532c0c; gfields={0x007ad869:u8{=0,0xff}, 0x007ad844:u8{=0,0xff}, 0x006975e4:u32}")
