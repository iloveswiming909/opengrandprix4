#include <gp4/gp4.h>
#include <gp4/flags.h>

// Sets up the tables of the simulation and the graphics again after the graphics were started again. The original has no
// return here: it runs on into the next function, which builds the tyre mark colours a second time.
// FUNCTION: GP4 0x0052753b
void __cdecl Core_ReinitAfterGraphicsSwitch_FallsThrough(gp4::Regs* r)
{
    gp4::Regs regs = *r;
    gp4::call_regs(0x00527476, regs);  // Math_InitAngleConversionConsts
    gp4::call_regs(0x0051ddaa, regs);  // Joy_BuildFuncToButtonMap
    gp4::call_regs(0x0051d035, regs);  // Core_RemovedInitCall_RetStub
    gp4::call_regs(0x00551848, regs);  // TrackBuild_SetBufferPtrs_NoReader
    gp4::call_regs(0x00551a70, regs);  // CarColl_LoadCollisionMeshWithNeutralView
    gp4::call_regs(0x00408478, regs);  // Core_InitRandSeedAndCarPhysicsTables
    gp4::call_regs(0x0051fcc6, regs);  // Sim_ApplyTimeStepAndAnimSteps
    gp4::call_regs(0x00498220, regs);  // D3D_Init
    gp4::call_regs(0x0051b458, regs);  // Pal_BuildHsvPaletteFromRampRecords
    gp4::call_regs(0x0051b74c, regs);  // Pal_BuildRgbPaletteAndColourTables
    gp4::call_regs(0x00527592, regs);  // TyreMarkPal_BuildAllColourTables
    gp4::call_regs(0x0051ed84, regs);  // Math_BuildByteProductTable_256x256
    gp4::call_regs(0x0050b748, regs);  // Light_BuildPowerAndSpecularTables
    gp4::call_regs(0x0051bfb6, regs);  // TexId_ResetTablesAndTexBufAlloc
    gp4::call_regs(0x005279b3, regs);  // Entry_BuildSlotByCarIdTable_NoReader
    gp4::call_regs(0x00550aab, regs);  // TyreMarks_BuildShadeBlendTable_256x256
    gp4::call_regs(0x005279d8, regs);  // Shapes_ScaleBuiltinShapes0And8_x200
    r->eflags = regs.eflags;
    gp4::call_regs(0x00527592, *r);  // TyreMarkPal_BuildAllColourTables
}
GP4_IMPL(0x0052753b, Core_ReinitAfterGraphicsSwitch_FallsThrough, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x527476+0x51ddaa+0x551848+0x551a70+0x408478+0x51fcc6+0x498220+0x51b458+0x51b74c+0x527592+0x51ed84+0x50b748+0x51bfb6+0x5279b3+0x550aab+0x5279d8")
