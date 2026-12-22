#include <gp4/gp4.h>
#include <gp4/types/Rec300_006380d8.h>
#include <gp4/x87.h>

using gp4::x87::Ext;


// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00416981
// angle = atan2([ebx+0x18], [ebx+0x40]); stores angle, sin, cos, then a clamped ratio of the
// vector length to a global via 0x00401ccc.
void __cdecl Wheel_CalcSlipVectorTerms_EBX(gp4::Regs* r) {
    Rec300_006380d8* body = reinterpret_cast<Rec300_006380d8*>(static_cast<uintptr_t>(r->ebx));

    const Ext a = gp4::x87::ext_i32(body->unk_018);
    const Ext b = gp4::x87::ext_i32(body->unk_040);
    const Ext angle = gp4::x87::fpatan(a, b);
    body->unk_278 = gp4::x87::narrow(angle);
    double sine;
    double cosine;
    gp4::x87::fsincos(gp4::x87::narrow(angle), &sine, &cosine);
    body->unk_288 = cosine;
    body->unk_280 = sine;

    const Ext length = gp4::x87::fsqrt(b * b + a * a);

    gp4::Regs call = *r;
    call.st_in = 3;
    call.st_out = 1;
    gp4::x87::set_in_st(call, 0, gp4::x87::ext(GP4_GLOBAL(double, 0x006f2a8c)));
    gp4::x87::set_in_st(call, 1, gp4::x87::ext_i32(GP4_GLOBAL(int32_t, 0x006034a4)));
    gp4::x87::set_in_st(call, 2, length);
    gp4::call_regs(0x00401ccc, call);
    body->unk_290 = gp4::x87::narrow(gp4::x87::out_st(call, 0));

    r->eflags = call.eflags;
}
GP4_IMPL(0x00416981, Wheel_CalcSlipVectorTerms_EBX, "regs(ebx:ptr[0x298]:bytes) -> (cf, pf, af, zf, sf, of); globals=fuzz:i32")
