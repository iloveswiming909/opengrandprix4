#include <gp4/gp4.h>

// Kept out of line: MSVC otherwise merges the two calls into one call with a selected address, hiding
// the callees from the shape audit.
static __declspec(noinline) void run_0052d927(gp4::Regs& c) { gp4::call_regs(0x0052d927, c); }
static __declspec(noinline) void run_0052d8fa(gp4::Regs& c) { gp4::call_regs(0x0052d8fa, c); }

// Begins redefining the drive keys, loads the menu background, runs the
// "Change Keys" menu; on OK commits the keys, otherwise restores them.
// The registers pass through to the callees (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x0052d897
void __cdecl DriveKeys_RunRedefineMenu(gp4::Regs* r) {
    gp4::call_regs(0x0052d8c1, *r);  // DriveKeys_BeginRedefine
    r->eax = 0x2f9;
    gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
    r->esi = 0x0084bc2a;
    gp4::call_regs(0x0053c8af, *r);  // Menu_RunMenuDef_ESI_RetEAX
    if (r->eax == 0) {
        run_0052d927(*r);  // DriveKeys_CommitToControlSet
    } else {
        run_0052d8fa(*r);  // DriveKeys_CancelRestoreFromSet
    }
}
GP4_IMPL(0x0052d897, DriveKeys_RunRedefineMenu, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846; model=0x53c8af")
