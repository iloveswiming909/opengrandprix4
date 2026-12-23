#include <gp4/gp4.h>

#pragma pack(push, 1)
struct PrintLogFontA {
    int32_t lfHeight;
    int32_t lfWidth;
    int32_t lfEscapement;
    int32_t lfOrientation;
    int32_t lfWeight;
    uint8_t lfItalic;
    uint8_t lfUnderline;
    uint8_t lfStrikeOut;
    uint8_t lfCharSet;
    uint8_t lfOutPrecision;
    uint8_t lfClipPrecision;
    uint8_t lfQuality;
    uint8_t lfPitchAndFamily;
    char lfFaceName[32];
};

struct PrintTextMetricA {
    int32_t tmHeight;
    int32_t tmAscent;
    int32_t tmDescent;
    int32_t tmInternalLeading;
    int32_t tmExternalLeading;
    int32_t tmAveCharWidth;
    uint8_t Rest[0x20];
};

struct PrintDevMode {
    uint8_t Unknown00[0x3c];
    int16_t dmColor;
};
#pragma pack(pop)

typedef int(__stdcall* GetDeviceCaps_t)(void* hdc, int index);
typedef void*(__stdcall* CreateFontIndirectA_t)(const PrintLogFontA* font);
typedef int(__stdcall* GetTextMetricsA_t)(void* hdc, PrintTextMetricA* metrics);
typedef void*(__stdcall* CreatePen_t)(int style, int width, uint32_t color);
typedef void*(__stdcall* SelectObject_t)(void* hdc, void* object);

#define g_hPrintDC GP4_GLOBAL(void*, 0x00b1bfa4)
#define g_pPrintDevMode GP4_GLOBAL(PrintDevMode*, 0x00b1bfac)
#define g_nPrint_PageWidth GP4_GLOBAL(int, 0x00b1bf40)
#define g_nPrint_PageHeight GP4_GLOBAL(int, 0x00b1bf98)
#define g_nPrint_LinesPerPage GP4_GLOBAL(int, 0x00b1bf9c)
#define g_nPrint_LineHeight GP4_GLOBAL(int, 0x00b1bf80)
#define g_nPrint_CharWidth GP4_GLOBAL(int, 0x00b1bf1c)
#define g_hPrint_FontNormal GP4_GLOBAL(void*, 0x00b1bf24)
#define g_hPrint_FontItalic GP4_GLOBAL(void*, 0x00b1bf2c)
#define g_hPrint_FontLarge GP4_GLOBAL(void*, 0x00b1bf78)
#define g_hPrint_FontFixed GP4_GLOBAL(void*, 0x00b1bf20)
#define g_hPrint_FontFixedItalic GP4_GLOBAL(void*, 0x00b1bf48)
#define g_hPrint_FontVertical GP4_GLOBAL(void*, 0x00b1bf88)
#define g_hPrint_PenBlack GP4_GLOBAL(void*, 0x00b1bf38)
#define g_hPrint_PenDarkGrey GP4_GLOBAL(void*, 0x00b1bf6c)
#define g_hPrint_PenGrey GP4_GLOBAL(void*, 0x00b1bf3c)
#define g_hPrint_PenLightGrey GP4_GLOBAL(void*, 0x00b1bf7c)
#define g_hPrint_PenRed GP4_GLOBAL(void*, 0x00b1bf84)
#define g_hPrint_PenBlue GP4_GLOBAL(void*, 0x00b1bf90)
#define g_hPrint_PenOlive GP4_GLOBAL(void*, 0x00b1bf34)
#define g_hPrint_PenCyan GP4_GLOBAL(void*, 0x00b1bf4c)
#define g_hPrint_PenGreen GP4_GLOBAL(void*, 0x00b1bf70)
#define g_hPrint_PenMagenta GP4_GLOBAL(void*, 0x00b1bf18)
#define g_hPrint_PenPink GP4_GLOBAL(void*, 0x00b1bf30)
#define g_hPrint_PenLightBlue GP4_GLOBAL(void*, 0x00b1bf28)
#define g_hPrint_PenTan GP4_GLOBAL(void*, 0x00b1bf94)
#define g_hPrint_PenPale GP4_GLOBAL(void*, 0x00b1bf68)

// Measures the printer page (page size, line height, character width) and creates the fonts and
// pens used for printing; colour printers get wider solid pens, others get dashed styles.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00507f50
void __cdecl PrintGdi_MeasurePageCreateFontsAndPens(int mode) {
    const GetDeviceCaps_t getDeviceCaps = GP4_IAT(GetDeviceCaps_t, 0x005f0060);
    g_nPrint_PageWidth = getDeviceCaps(g_hPrintDC, 8);
    g_nPrint_PageHeight = getDeviceCaps(g_hPrintDC, 10);
    g_nPrint_LinesPerPage = (mode == 1) ? 0x40 : 0x30;
    g_nPrint_LineHeight = g_nPrint_PageHeight / g_nPrint_LinesPerPage;

    PrintLogFontA font = { -g_nPrint_LineHeight, 0, 0, 0, 400, 0, 0, 0, 0, 7, 0, 0, 2, "Arial" };
    const CreateFontIndirectA_t createFont = GP4_IAT(CreateFontIndirectA_t, 0x005f0064);
    g_hPrint_FontNormal = createFont(&font);

    font.lfPitchAndFamily = 2;
    font.lfHeight = -g_nPrint_LineHeight;
    font.lfItalic = 1;
    g_hPrint_FontItalic = createFont(&font);

    font.lfHeight = g_nPrint_LineHeight * -2;
    font.lfPitchAndFamily = 2;
    font.lfItalic = 0;
    g_hPrint_FontLarge = createFont(&font);

    font.lfPitchAndFamily = 1;
    font.lfHeight = -g_nPrint_LineHeight;
    font.lfItalic = 0;
    g_hPrint_FontFixed = createFont(&font);

    font.lfHeight = -g_nPrint_LineHeight;
    font.lfPitchAndFamily = 1;
    font.lfItalic = 1;
    g_hPrint_FontFixedItalic = createFont(&font);

    font.lfHeight = -g_nPrint_LineHeight;
    font.lfEscapement = 2700;
    font.lfPitchAndFamily = 2;
    font.lfItalic = 0;
    g_hPrint_FontVertical = createFont(&font);

    const SelectObject_t selectObject = GP4_IAT(SelectObject_t, 0x005f0088);
    selectObject(g_hPrintDC, g_hPrint_FontFixed);
    PrintTextMetricA metrics;
    GP4_IAT(GetTextMetricsA_t, 0x005f0068)(g_hPrintDC, &metrics);
    g_nPrint_CharWidth = metrics.tmAveCharWidth;

    const CreatePen_t createPen = GP4_IAT(CreatePen_t, 0x005f006c);
    if (g_pPrintDevMode->dmColor == 2) {
        g_hPrint_PenBlack = createPen(0, 2, 0);
        g_hPrint_PenDarkGrey = createPen(0, 2, 0x404040);
        g_hPrint_PenGrey = createPen(0, 2, 0x808080);
        g_hPrint_PenLightGrey = createPen(0, 2, 0xc0c0c0);
        g_hPrint_PenRed = createPen(0, 2, 0xff);
        g_hPrint_PenBlue = createPen(0, 2, 0xff0000);
        g_hPrint_PenOlive = createPen(0, 2, 0x7f7f);
        g_hPrint_PenCyan = createPen(0, 2, 0xffff00);
        g_hPrint_PenGreen = createPen(0, 2, 0xff00);
        g_hPrint_PenMagenta = createPen(0, 2, 0xff00ff);
        g_hPrint_PenPink = createPen(0, 2, 0x8080ff);
        g_hPrint_PenLightBlue = createPen(0, 2, 0xff8080);
        g_hPrint_PenTan = createPen(0, 2, 0x407f7f);
        g_hPrint_PenPale = createPen(0, 2, 0xffff80);
    } else {
        g_hPrint_PenBlack = createPen(0, 1, 0);
        g_hPrint_PenDarkGrey = createPen(0, 1, 0x404040);
        g_hPrint_PenGrey = createPen(0, 1, 0x808080);
        g_hPrint_PenLightGrey = createPen(0, 1, 0xc0c0c0);
        g_hPrint_PenRed = createPen(1, 1, 0xff);
        g_hPrint_PenBlue = createPen(2, 1, 0xff0000);
        g_hPrint_PenOlive = createPen(3, 1, 0xffff);
        g_hPrint_PenCyan = createPen(4, 1, 0xffff00);
        g_hPrint_PenGreen = createPen(0, 1, 0xff00);
        g_hPrint_PenMagenta = createPen(0, 1, 0xff00ff);
        g_hPrint_PenPink = createPen(1, 0, 0x8080ff);
        g_hPrint_PenLightBlue = createPen(2, 0, 0xff8080);
        g_hPrint_PenTan = createPen(3, 0, 0x80ffff);
        g_hPrint_PenPale = createPen(4, 0, 0xffff80);
    }
    selectObject(g_hPrintDC, g_hPrint_PenBlack);
}
GP4_IMPL(0x00507f50, PrintGdi_MeasurePageCreateFontsAndPens, "cdecl(i32{=0,1,2}) -> void; gfields={0x00b1bfa4:u32{=0x1234,0x5678}, 0x00b1bfac:ptr[0x44]:{0x3c:u16{=1,2}}}; emu=skip:win32 GetDeviceCaps")
