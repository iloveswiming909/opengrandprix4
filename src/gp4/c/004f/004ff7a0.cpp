#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004ff7a0 {
    uint8_t Unknown00[0x82];
    char Text82[0x18];
    char Text9A[0x0e];
    int32_t TimeA8;
    char TextAC[0x08];
    char TextB4[0x18];
    char TextCC[0x10];
    int32_t TimeDC;
    char TextE0[0x20];
};
struct Unknown_004ff7a0_len {
    uint8_t Unknown00[4];
    uint16_t Length04;
};
struct Locals_004ff7a0 {
    char Number[0x40];
    char Line[0x100];
};
#pragma pack(pop)

#define g_dwBridgeVar_878 GP4_GLOBAL(uint32_t, 0x00a69878)
#define g_dwBridgeVar_880 GP4_GLOBAL(char*, 0x00a69880)
#define g_dwBridgeVar_884 GP4_GLOBAL(uint32_t, 0x00a69884)
#define g_szMenuDraw_NumberTextBuf GP4_ARRAY(char, 0x00823100)
#define DAT_00836286 GP4_GLOBAL(uint32_t, 0x00836286)
#define DAT_00838236 GP4_ARRAY(uint32_t, 0x00838236)
#define DAT_00838346 GP4_ARRAY(uint32_t, 0x00838346)
#define DAT_0083841e GP4_GLOBAL(uint32_t, 0x0083841e)
#define DAT_00838422 GP4_GLOBAL(uint32_t, 0x00838422)
#define DAT_00838672 GP4_GLOBAL(uint32_t, 0x00838672)

static __declspec(noinline) void callColour(uint32_t a0) {
    gp4::Regs d{};
    const uint32_t args[3] = {a0, 0, 0xff00ffffu};
    gp4::call_regs_cdecl(0x005b4e30, d, args);
}

// Puts one text into the cell (column, row); returns the eax 0x005b4620 leaves.
static __declspec(noinline) uint32_t callPut(uint32_t eax, uint32_t a0, uint32_t column, uint32_t row, uint32_t text) {
    gp4::Regs out{};
    out.eax = eax;
    const uint32_t args[4] = {a0, column, row, text};
    gp4::call_regs_cdecl(0x005b4620, out, args);
    return out.eax;
}

static __declspec(noinline) void callBridge() {
    gp4::Regs e{};
    gp4::call_regs(0x0053d2f5, e);
}

#define ADDR32(p) ((uint32_t)(uintptr_t)(p))

// FUNCTION: GP4 0x004ff7a0
void __stdcall FUN_004ff7a0(uint32_t context, Unknown_004ff7a0* info, Unknown_004ff7a0_len* track, int32_t index) {
    Locals_004ff7a0 local;
    callColour(context);

    g_dwBridgeVar_878 = 0x0053afa7;
    g_dwBridgeVar_880 = g_szMenuDraw_NumberTextBuf;
    g_dwBridgeVar_884 = track->Length04;
    callBridge();
    *g_dwBridgeVar_880 = 0;
    gp4::stdcall_<0x004fdd40, void>(g_szMenuDraw_NumberTextBuf, local.Number, 0x100, 0);

    uint32_t r = gp4::cdecl_<0x005db088, int>(local.Line, GP4_ARRAY(const char, 0x0066a0f4),
                                              DAT_00838346[index], DAT_00838236[index]);
    callPut(r, context, 0, 0, ADDR32(local.Line));
    r = gp4::cdecl_<0x005db088, int>(local.Line, GP4_ARRAY(const char, 0x0066a0ec), local.Number);
    r = callPut(r, context, 0, 1, ADDR32(local.Line));
    callPut(r, context, 1, 0, DAT_00838422);

    uint32_t text = ADDR32(info->TextB4);
    if (info->TimeDC == 0) text = DAT_00838672;
    callPut(text, context, 1, 1, text);

    g_dwBridgeVar_878 = 0x0052ad47;
    g_dwBridgeVar_884 = info->TimeDC;
    callBridge();
    *g_dwBridgeVar_880 = 0;
    gp4::stdcall_<0x004fdd40, void>(g_szMenuDraw_NumberTextBuf, local.Number, 0x100, 0);
    callPut(ADDR32(local.Number), context, 1, 2, ADDR32(local.Number));

    text = ADDR32(info->TextCC);
    if (info->TimeDC == 0) text = DAT_00836286;
    r = gp4::cdecl_<0x005db088, int>(local.Line, GP4_ARRAY(const char, 0x0066a0ec), text);
    callPut(r, context, 2, 1, ADDR32(local.Line));
    r = callPut(ADDR32(info->TextE0), context, 2, 2, ADDR32(info->TextE0));
    callPut(r, context, 3, 0, DAT_0083841e);

    text = ADDR32(info->Text82);
    if (info->TimeA8 == 0) text = DAT_00838672;
    callPut(text, context, 3, 1, text);

    g_dwBridgeVar_878 = 0x0052ad47;
    g_dwBridgeVar_884 = info->TimeA8;
    callBridge();
    *g_dwBridgeVar_880 = 0;
    gp4::stdcall_<0x004fdd40, void>(g_szMenuDraw_NumberTextBuf, local.Number, 0x100, 0);
    callPut(ADDR32(local.Number), context, 3, 2, ADDR32(local.Number));

    text = ADDR32(info->Text9A);
    if (info->TimeA8 == 0) text = DAT_00836286;
    r = gp4::cdecl_<0x005db088, int>(local.Line, GP4_ARRAY(const char, 0x0066a0ec), text);
    callPut(r, context, 4, 1, ADDR32(local.Line));
    callPut(ADDR32(info->TextAC), context, 4, 2, ADDR32(info->TextAC));
}
GP4_IMPL(0x004ff7a0, FUN_004ff7a0, "stdcall(i32{=0x1544}, ptr[0x100]:{0x82*8/1:u8{=0,0x41,0x42}, 0x9a*8/1:u8{=0,0x43}, 0xa8:u32{=0,1000,3723004}, 0xac*7/1:u8{=0,0x44}, 0xb4*8/1:u8{=0,0x45}, 0xcc*8/1:u8{=0,0x46}, 0xdc:u32{=0,59999,3600000}, 0xe0*8/1:u8{=0,0x47}}, ptr[0x10]:{4:u16{=0,1,4321,7004}}, i32[0..3]) -> void; globals=layout=items_0054d7c0+script_0053afa7+script_0054d798+script_0052ad37; gfields={0x007ad8ac:u16{=0,1,0xffff}, 0x00838236*4/4:u32{=0x0066a0ec,0x0066a0f4}, 0x00838346*4/4:u32{=0x0066a0ec,0x0066a0f4}, 0x00836286:u32{=0x0066a0ec}, 0x0083841e:u32{=0x0066a0f4}, 0x00838422:u32{=0x0066a0ec}, 0x00838672:u32{=0x0066a0f4}, 0x00b2dd0c:nptr[0x58]:bytes, 0x00b42a3c:ptr[0x400]:{0x30:i32{=0xf,0xf,0xf,0}, 0x164:i32[0..6], 0x3c4:i32{=0,2,5,6,6,6}, 0x3c8:ptr[0x20]:i32[0..3], 0x3d4:ptr[0x40]:bytes}, 0x00b471c4:ptr[0x100]:{0x10*57/4:nptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=4,4,5}, 8:i32[0..40], 0x18:i32[0..5], 0x20:i32[-1..4], 0x28:ptr[0x40]:i32[0..31], 0x30:u8}}, 0x00b36b0c*0x80/4:nptr[0x10]:{0:u32{=0,0x12345678}}, 0x00b3aacc*0x10/4:nptr[0x10]:{0:u32{=0}}, 0x00b36ac8:i32{=0,1,2,3,5,40}, 0x00b3ab10:i32{=0,1,2,3,5,40}, 0x00b308e0*4/4:nptr[0x20]:{0x10:nptr[0x10]:{0:nptr[0x10]:{0:nptr[0x10]:{0:u32{=0}}}}}}")
