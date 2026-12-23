#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct RunTable_004b38d0 {
    uint32_t Unknown00;
    const uint16_t* Words04;
    uint16_t Index08[0x1000];
    float XBase2008;
    float XScale200c;
    float YBase2010;
    float YScale2014;
};
struct RunCursor_004b38d0 {
    float X00;
    uint8_t Unknown04[4];
    float Y08;
    float Inset0c;
    uint32_t Code10;
    uint32_t ColBegin14;
    uint32_t ColEnd18;
    uint32_t RowBegin1c;
    uint32_t RowEnd20;
    uint32_t Col24;
    uint32_t Row28;
    const uint16_t* Cursor2c;
    uint32_t Remaining30;
};
#pragma pack(pop)

#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)

using gp4::x87::Ext;
using gp4::x87::ext_f32;
using gp4::x87::fcom;

static __declspec(noinline) uint32_t Ftol_004b38d0(const Ext& value) {
    gp4::Regs r{};
    r.st_in = 1;
    gp4::x87::set_in_st(r, 0, value);
    gp4::call_regs(0x005daabc, r);
    return r.eax;
}

static __forceinline Ext LowerBound_004b38d0(const Ext& value) {
    const Ext bound = ext_f32(DAT_005f0420);
    if ((fcom(bound, value) & 0x4100) == 0) return bound;
    return value;
}

static __forceinline uint32_t CapUnsigned_004b38d0(uint32_t value, uint32_t cap) {
    return value < cap ? value : cap;
}

static __declspec(noinline) void Body_004b38d0(RunTable_004b38d0* table, RunCursor_004b38d0* cur,
    uint32_t* outEax, uint32_t* outEdx) {
    Ext xlo = ext_f32(cur->X00) - ext_f32(table->XBase2008);
    xlo = xlo - ext_f32(cur->Inset0c);
    xlo = LowerBound_004b38d0(xlo);
    xlo = xlo / ext_f32(table->XScale200c);
    cur->ColBegin14 = Ftol_004b38d0(xlo);

    Ext xhi = ext_f32(cur->X00) - ext_f32(table->XBase2008);
    xhi = xhi + ext_f32(cur->Inset0c);
    xhi = LowerBound_004b38d0(xhi);
    xhi = xhi / ext_f32(table->XScale200c);
    cur->ColEnd18 = Ftol_004b38d0(xhi) + 1u;

    Ext ylo = ext_f32(cur->Y08) - ext_f32(table->YBase2010);
    ylo = ylo - ext_f32(cur->Inset0c);
    ylo = LowerBound_004b38d0(ylo);
    ylo = ylo / ext_f32(table->YScale2014);
    cur->RowBegin1c = Ftol_004b38d0(ylo);

    Ext yhi = ext_f32(cur->Y08) - ext_f32(table->YBase2010);
    yhi = yhi + ext_f32(cur->Inset0c);
    yhi = LowerBound_004b38d0(yhi);
    yhi = yhi / ext_f32(table->YScale2014);
    cur->RowEnd20 = Ftol_004b38d0(yhi) + 1u;

    const uint32_t colBegin = CapUnsigned_004b38d0(cur->ColBegin14, 0x3f);
    const uint32_t colEnd = CapUnsigned_004b38d0(cur->ColEnd18, 0x40);
    const uint32_t rowBegin = CapUnsigned_004b38d0(cur->RowBegin1c, 0x3f);
    const uint32_t rowEnd = CapUnsigned_004b38d0(cur->RowEnd20, 0x40);
    cur->ColBegin14 = colBegin;
    cur->ColEnd18 = colEnd;
    cur->RowBegin1c = rowBegin;
    cur->RowEnd20 = rowEnd;
    cur->Col24 = colBegin - 1u;
    cur->Row28 = rowBegin;
    cur->Remaining30 = 0;

    gp4::Regs call{};
    call.eax = rowBegin;
    call.ecx = rowEnd;
    call.edx = cur->Col24;
    call.esi = reinterpret_cast<uint32_t>(cur);
    call.edi = reinterpret_cast<uint32_t>(table);
    const uint32_t args[2] = {reinterpret_cast<uint32_t>(table), reinterpret_cast<uint32_t>(cur)};
    gp4::call_regs_cdecl(0x004b3a10, call, args);
    *outEax = call.eax;
    *outEdx = call.edx;
}

// FUNCTION: GP4 0x004b38d0
void __cdecl FUN_004b38d0(gp4::Regs* r) {
    RunTable_004b38d0* const table = GP4_REGS_ARG(0, RunTable_004b38d0*);
    RunCursor_004b38d0* const cur = GP4_REGS_ARG(1, RunCursor_004b38d0*);
    uint32_t eax = 0;
    uint32_t edx = 0;
    Body_004b38d0(table, cur, &eax, &edx);
    r->eax = eax;
    r->edx = edx;
    GP4_WRITE_REGS_ARG(0, uint32_t, reinterpret_cast<uint32_t>(table));
    GP4_WRITE_REGS_ARG(1, uint32_t, reinterpret_cast<uint32_t>(cur));
}
GP4_IMPL(0x004b38d0, FUN_004b38d0, "regs(arg0:ptr[0x2018]:{4:ptr[0x40]:{0:u16{=0,1,2,3},2:u16{=0,1,2,3,0x4000,0x8000},4:u16{=0,1,2,3,0x4000,0x8000},6:u16{=0,1,2,3,0x4000,0x8000}},0x2008:f32{=0.0},0x200c:f32{=1.0},0x2010:f32{=0.0},0x2014:f32{=1.0}}, arg1:ptr[0x40]:{0:f32{=-20.0,10.0,40.0,80.0},8:f32{=-20.0,10.0,40.0,80.0},0xc:f32{=1.0,4.0}}) -> (eax, edx)")
