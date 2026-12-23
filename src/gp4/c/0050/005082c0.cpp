#include <gp4/gp4.h>

typedef int(__stdcall* EndPage_t)(void* hdc);
typedef int(__stdcall* EndDoc_t)(void* hdc);
typedef int(__stdcall* DeleteObject_t)(void* object);
typedef int(__stdcall* DeleteDC_t)(void* hdc);

#define g_hPrint_DC GP4_GLOBAL(void*, 0x00b1bfa4)

// Ends the GDI print job: EndPage, then EndDoc if the page ended, deletes the thirteen GDI objects
// and the printer device context; returns whether EndPage succeeded.
// FUNCTION: GP4 0x005082c0
int __cdecl FUN_005082c0() {
    int ended = 1;
    if (GP4_IAT(EndPage_t, 0x005f0058)(g_hPrint_DC) > 0) {
        GP4_IAT(EndDoc_t, 0x005f005c)(g_hPrint_DC);
    } else {
        ended = 0;
    }
    const DeleteObject_t deleteObject = GP4_IAT(DeleteObject_t, 0x005f00b0);
    deleteObject(GP4_GLOBAL(void*, 0x00b1bf38));
    deleteObject(GP4_GLOBAL(void*, 0x00b1bf6c));
    deleteObject(GP4_GLOBAL(void*, 0x00b1bf3c));
    deleteObject(GP4_GLOBAL(void*, 0x00b1bf7c));
    deleteObject(GP4_GLOBAL(void*, 0x00b1bf84));
    deleteObject(GP4_GLOBAL(void*, 0x00b1bf90));
    deleteObject(GP4_GLOBAL(void*, 0x00b1bf34));
    deleteObject(GP4_GLOBAL(void*, 0x00b1bf4c));
    deleteObject(GP4_GLOBAL(void*, 0x00b1bf70));
    deleteObject(GP4_GLOBAL(void*, 0x00b1bf18));
    deleteObject(GP4_GLOBAL(void*, 0x00b1bf30));
    deleteObject(GP4_GLOBAL(void*, 0x00b1bf28));
    deleteObject(GP4_GLOBAL(void*, 0x00b1bf68));
    GP4_IAT(DeleteDC_t, 0x005f00b8)(g_hPrint_DC);
    return ended;
}
GP4_IMPL(0x005082c0, FUN_005082c0, "cdecl() -> i32; globals=fuzz:i32; emu=skip:win32 EndPage+EndDoc+DeleteObject+DeleteDC")
