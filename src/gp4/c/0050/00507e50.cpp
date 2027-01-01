#include <gp4/gp4.h>

typedef uint32_t(__stdcall* CreateDCA_t)(const char* driver, const char* device, const char* port, const void* mode);
typedef int32_t(__stdcall* StartDocA_t)(uint32_t dc, const void* info);
typedef int32_t(__stdcall* StartPage_t)(uint32_t dc);
typedef int32_t(__stdcall* SetMapMode_t)(uint32_t dc, int32_t mode);

struct DocInfo {
    uint32_t size;
    const char* name;
    const char* output;
    const char* dataType;
    uint32_t type;
};
#define g_printer GP4_GLOBAL(uint32_t, 0x00b1bfa8)
#define g_deviceMode GP4_GLOBAL(uint8_t*, 0x00b1bfac)
#define g_printerDc GP4_GLOBAL(uint32_t, 0x00b1bfa4)
#define g_docInfo GP4_GLOBAL(DocInfo, 0x00b1bf50)
enum { kOrientation = 0x2c, kColour = 0x3c, kInColour = 2, kInOutBuffer = 10, kMapText = 1 };

// Opens the printer with the chosen orientation and starts a document with its first page. Returns 1 when that worked.
// FUNCTION: GP4 0x00507e50
int __stdcall FUN_00507e50(const char* document, const char* printer, int32_t orientation)
{
    if (gp4::stdcall_<0x005a4996, int>(printer, &g_printer, 0) == 0) return 0;  // OpenPrinterA
    uint8_t* mode = g_deviceMode;
    if (mode == 0) return 0;
    GP4_GLOBAL(uint8_t, 0x00831558) = GP4_FIELD(uint16_t, mode, kColour) == kInColour;  // g_bPrint_PrinterIsColour
    GP4_FIELD(uint16_t, mode, kOrientation) = static_cast<uint16_t>(orientation);
    mode = g_deviceMode;
    gp4::stdcall_<0x005a4990, int>(GP4_GLOBAL(uint32_t, 0x00b1c7f0), g_printer, printer, mode, mode, kInOutBuffer);  // DocumentPropertiesA
    gp4::stdcall_<0x005a498a, int>(g_printer);  // ClosePrinter
    const void* const chosen = g_deviceMode;
    g_docInfo.size = sizeof(DocInfo);
    g_docInfo.name = document;
    g_docInfo.output = 0;
    g_docInfo.dataType = 0;
    g_docInfo.type = 0;
    const uint32_t dc = GP4_IAT(CreateDCA_t, 0x005f0070)(0, printer, 0, chosen);
    g_printerDc = dc;
    if (dc == 0) return 0;
    if (GP4_IAT(StartDocA_t, 0x005f0074)(dc, &g_docInfo) <= 0) return 0;
    if (GP4_IAT(StartPage_t, 0x005f0078)(g_printerDc) <= 0) return 0;
    gp4::cdecl_<0x00507f50, void>(orientation);  // PrintGdi_MeasurePageCreateFontsAndPens
    GP4_IAT(SetMapMode_t, 0x005f0098)(g_printerDc, kMapText);
    return 1;
}
GP4_IMPL(0x00507e50, FUN_00507e50, "stdcall(u32{=0x00831000}, u32{=0x00831100}, u32{=1,2}) -> i32; gfields={0x00b1bfac:nptr[0x100]:{*bytes, 0x3c:u16{=1,2}}}; model=0x5a4996+0x5a4990+0x5a498a+0x507f50")
