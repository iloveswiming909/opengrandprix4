#include <gp4/gp4.h>

// Menu header hook of the file dialog: rescans the folder and marks all menu items for redraw.
// Name: provisional, from gp4-decomp (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x0052e497
void __cdecl FileDlg_MenuHeaderHook_Rescan() {
    gp4::cdecl_<0x0052e589, void>();
    GP4_GLOBAL(uint8_t, 0x0081e4fb) = 0xff;
}
GP4_IMPL(0x0052e497, FileDlg_MenuHeaderHook_Rescan, "cdecl() -> void; globals=fuzz:i32; gfields={0x00826b6c:ptr[0x4000]:bytes}")
