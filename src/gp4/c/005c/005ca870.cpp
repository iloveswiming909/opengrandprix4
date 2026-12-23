#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa2f8.h>

namespace {

// Bits of a float as the original leaves them on the stack (fstp dword rounds to f32).
static uint32_t fbits(float f) { union { float f; uint32_t u; } c; c.f = f; return c.u; }

}  // namespace

// Moves the selection index at +0x3a0 by the argument (down for 1, up for 2, clamped to
// [0, +0x160)), notifies through 0x005b7bf0 on the object at 0x00b2ea18, runs 0x005c8f50 with
// that index on each of the +0x3c4 entries (0x28 bytes each) of the table at +0x3d8, then drives
// the member at +0x180 through 0x005d4c80 / 0x005d4de0 / 0x005d4fe0 and stores the
// quotient-scaled value at +0x178. Returns the bl flag in al; callers read eax and ecx.
// The early return leaves eax = ((index+1) & 0xffff0000) | (x87 status word high byte) | bl;
// only al is read by the caller (it masks eax with 0xff), the status-word bits above C0/C2/C3
// are approximated by the fcom mask.
// FUNCTION: GP4 0x005ca870
void __cdecl FUN_005ca870(gp4::Regs* r, int32_t arg) {
    using namespace gp4::x87;
    gp4::Regs c = *r;
    Class_005fa2f8* self = reinterpret_cast<Class_005fa2f8*>(c.ecx);
    void* member = &self->member_180;  // this + 0x180

    uint8_t bl = 1;  // 005ca878 mov bl, 1
    int32_t i = GP4_FIELD(int32_t, self, 0x3a0);  // 005ca87a mov edi, [esi+0x3a0]
    if (i == -1) {  // 005ca880-883
        const uint32_t uVar6 = static_cast<uint32_t>(self->field_28);  // 005ca885
        i = 0;  // 005ca888 xor edi, edi
        c.ecx = 0x00b2ea18;  // 005ca890 mov ecx, DAT_00b2ea18
        const uint32_t a[5] = {0xe, uVar6, 0, 0, 0};
        gp4::call_regs_stdcall(0x005b7bf0, c, a);  // 005ca895
    }
    c.eax = static_cast<uint32_t>(arg);  // 005ca89a mov eax, [esp+0x1c]
    if (arg == 1) {  // 005ca89e-8a1
        i = i - 1;  // 005ca8a3 dec edi
        if (i < 0) {  // 005ca8a4 jns not taken
            const uint32_t uVar6 = static_cast<uint32_t>(self->field_28);  // 005ca8a6
            i = 0;  // 005ca8a9 xor edi, edi
            GP4_FIELD(int32_t, self, 0x3a0) = 0;  // 005ca8ae
            bl = static_cast<uint8_t>(arg & 0xff);  // 005ca8b4 mov bl, al
            c.ecx = 0x00b2ea18;  // 005ca8f0
            const uint32_t a[5] = {0xe, uVar6, 0, 0, 0};
            gp4::call_regs_stdcall(0x005b7bf0, c, a);  // 005ca8f5
        } else {  // 005ca8b9
            const uint32_t uVar6 = static_cast<uint32_t>(self->field_28);  // 005ca8b9
            bl = 0;  // 005ca8c1 xor bl, bl
            c.ecx = 0x00b2ea18;  // 005ca8f0
            const uint32_t a[5] = {0xe, uVar6, 0, static_cast<uint32_t>(i), 0};
            gp4::call_regs_stdcall(0x005b7bf0, c, a);  // 005ca8f5
        }
    } else if (arg == 2) {  // 005ca8c6-8c9
        const int32_t bound = GP4_FIELD(int32_t, self, 0x160);  // 005ca8cb mov eax, [esi+0x160]
        c.eax = static_cast<uint32_t>(bound);
        i = i + 1;  // 005ca8d1 inc edi
        if (i < bound) {  // 005ca8d2-8d4 jl 005ca8e3
            bl = 0;  // 005ca8e3 xor bl, bl
        } else {
            i = bound - 1;  // 005ca8d6 lea edi, [eax-1]
            bl = 1;  // 005ca8d9 mov bl, 1
            GP4_FIELD(int32_t, self, 0x3a0) = i;  // 005ca8db
        }
        const uint32_t uVar6 = static_cast<uint32_t>(self->field_28);  // 005ca8e5 mov edx, [esi+0x28]
        c.ecx = 0x00b2ea18;  // 005ca8f0
        const uint32_t a[5] = {0xe, uVar6, 0, static_cast<uint32_t>(i), 0};
        gp4::call_regs_stdcall(0x005b7bf0, c, a);  // 005ca8f5
    }
    // 005ca8fa-005ca933: run 0x005c8f50 on each table entry
    int32_t count = self->field_3c4;  // 005ca8fa mov eax, [esi+0x3c4]
    c.eax = static_cast<uint32_t>(count);
    GP4_FIELD(int32_t, self, 0x3a0) = i;  // 005ca900
    int32_t n = 0;  // 005ca906 xor edi, edi
    if (count > 0) {  // 005ca908-90a jle
        uint32_t off = 0;  // 005ca90d xor ebp, ebp
        do {
            const int32_t arg_loop = GP4_FIELD(int32_t, self, 0x3a0);  // 005ca90f
            c.eax = static_cast<uint32_t>(arg_loop);
            uint8_t* table = GP4_FIELD(uint8_t*, self, 0x3d8);  // 005ca918 mov eax, [esi+0x3d8]
            c.eax = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(table));
            c.ecx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(table + off));  // 005ca915/91e
            const uint32_t a[1] = {static_cast<uint32_t>(arg_loop)};
            gp4::call_regs_stdcall(0x005c8f50, c, a);  // 005ca920
            count = self->field_3c4;  // 005ca925 mov eax, [esi+0x3c4]
            c.eax = static_cast<uint32_t>(count);
            n = n + 1;  // 005ca92b inc edi
            off = off + 0x28;  // 005ca92c add ebp, 0x28
        } while (n < count);  // 005ca92f-931 jl
    }
    // 005ca934-005ca95d: fVar2
    Ext st = ext_i32(GP4_FIELD(int32_t, self, 0x3c0));  // fild [esi+0x3c0]
    const int32_t iA = GP4_FIELD(int32_t, self, 0x3a0);  // 005ca93a mov eax, [esi+0x3a0]
    c.eax = static_cast<uint32_t>(iA);
    c.eax = c.eax + 1;  // 005ca944 inc eax ([esp+0xc] = iA, [esp+0x14] = iA+1)
    st = st / ext_i32(GP4_GLOBAL(int32_t, 0x009ed5bc));  // fidiv [0x9ed5bc]
    st = st + st;  // fadd st(0), st(0)
    st = ext_f32(self->field_90) - st;  // fsubr [esi+0x90]
    st = st / ext_f32(GP4_FIELD(float, self, 0x170));  // fdiv [esi+0x170]
    const float fVar2 = narrow_f32(st);  // fstp [esp+0x10]
    Ext p = ext_f32(GP4_FIELD(float, self, 0x3b4));  // fld [esi+0x3b4]
    p = p + p;  // fadd st(0), st(0)
    float pSlot = narrow_f32(p);  // fstp [esp+0x1c]
    // compare1: A = (iA+1)*[0x168] + [0x178], B = field_90 - pSlot (fcompp: C0 = B < A)
    Ext A = ext_i32(iA + 1);  // fild [esp+0x14]
    A = A * ext_f32(GP4_FIELD(float, self, 0x168));  // fmul [esi+0x168]
    A = A + ext_f32(GP4_FIELD(float, self, 0x178));  // fadd [esi+0x178]
    Ext B = ext_f32(self->field_90);  // fld [esi+0x90]
    B = B - ext_f32(pSlot);  // fsub [esp+0x1c]
    const uint16_t sw1 = fcom(B, A);  // 005ca987 fcompp; 005ca989 fnstsw ax
    c.eax = (c.eax & 0xffff0000u) | sw1;
    bool siteA = false;
    float argA = 0.0f;
    if ((sw1 & 0x0100u) != 0) {
        // C0 = 1: fall through 005ca990, positive argument
        const Ext argAExt = ext_f32(fVar2) * ext_f32(GP4_FIELD(float, self, 0x168));  // fld [esp+0x10]; fmul [esi+0x168]
        argA = narrow_f32(argAExt);  // fstp dword at the call
        siteA = true;
    } else {
        // 005ca9a2: D = iA*[0x168] + [0x178] + DAT_005fa124, compared with DAT_005fa0c4
        Ext D = ext_i32(iA);  // fild [esp+0xc]
        D = D * ext_f32(GP4_FIELD(float, self, 0x168));  // fmul [esi+0x168]
        D = D + ext_f32(GP4_FIELD(float, self, 0x178));  // fadd [esi+0x178]
        D = D + ext_f32(GP4_GLOBAL(float, 0x005fa124));  // fadd [0x5fa124]
        const uint16_t sw2 = fcom(D, ext_f32(GP4_GLOBAL(float, 0x005fa0c4)));  // fcomp [0x5fa0c4]
        c.eax = (c.eax & 0xffff0000u) | sw2;  // 005ca9be fnstsw ax
        if ((sw2 & 0x0100u) != 0) {
            // C0 = 1: 005ca9c5, negative argument
            const Ext argAExt = ext_f32(fVar2) * ext_f32(GP4_FIELD(float, self, 0x168));
            argA = narrow_f32(fchs(argAExt));  // fchs at 005ca9d5
            siteA = true;
        }
        // else: je 005caa0f skips site A entirely
    }
    if (siteA) {
        c.ecx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(member));  // mov ecx, edi
        const uint32_t a1[1] = {fbits(argA)};
        gp4::call_regs_stdcall(0x005d4c80, c, a1);  // 005ca9dd
        // site A tail: recompute 2*[0x3b4] into [esp+0x1c] (narrowed to f32)
        Ext p2 = ext_f32(GP4_FIELD(float, self, 0x3b4));  // fld [esi+0x3b4]
        p2 = p2 + p2;  // fadd st(0), st(0)
        pSlot = narrow_f32(p2);  // fstp [esp+0x1c] at 005ca9ec
        c.ecx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(member));  // mov ecx, edi
        c.st_out = 1;
        gp4::call_regs(0x005d4fe0, c);  // 005ca9f0, quotient left in st0
        const Ext q = out_st(c, 0);
        c.st_out = 0;
        Ext t = ext_f32(self->field_90) - ext_f32(pSlot);  // fld [esi+0x90]; fsub [esp+0x1c]
        t = ext_f32(GP4_FIELD(float, self, 0x170)) - t;  // fsubr [esi+0x170]
        t = q * t;  // fmulp st(1)
        t = fchs(t);  // fchs
        GP4_FIELD(float, self, 0x178) = narrow_f32(t);  // fstp [esi+0x178]
    }
    // 005caa0f: re-read the index ([esp+0xc] = ip, [esp+0x14] = ip+1)
    const int32_t ip = GP4_FIELD(int32_t, self, 0x3a0);  // mov eax, [esi+0x3a0]
    c.eax = static_cast<uint32_t>(ip);
    c.eax = c.eax + 1;  // inc eax
    // compare3: A2 = (ip+1)*[0x168] + [0x178], B2 = field_90 - pSlot
    Ext A2 = ext_i32(ip + 1);  // fild [esp+0x14]
    A2 = A2 * ext_f32(GP4_FIELD(float, self, 0x168));  // fmul [esi+0x168]
    A2 = A2 + ext_f32(GP4_FIELD(float, self, 0x178));  // fadd [esi+0x178]
    Ext B2 = ext_f32(self->field_90);  // fld [esi+0x90]
    B2 = B2 - ext_f32(pSlot);  // fsub [esp+0x1c]
    const uint16_t sw3 = fcom(B2, A2);  // 005caa38 fcompp; 005caa3a fnstsw ax
    c.eax = (c.eax & 0xffff0000u) | sw3;
    bool siteB = false;
    float argB = 0.0f;
    if ((sw3 & 0x0100u) != 0) {
        // C0 = 1: 005caa41, argument = (ext_i32(ip) * fVar2) * [0x168]
        Ext argBExt = ext_i32(ip);  // fild [esp+0xc]
        argBExt = argBExt * ext_f32(fVar2);  // fmul [esp+0x10]
        argBExt = argBExt * ext_f32(GP4_FIELD(float, self, 0x168));  // fmul [esi+0x168]
        argB = narrow_f32(argBExt);
        siteB = true;
    } else {
        // 005caa57: C3 = ip*[0x168] (+[0x178] for the compare), compared with DAT_005fa0c4
        Ext c3 = ext_i32(ip);  // fild [esp+0xc]
        c3 = c3 * ext_f32(GP4_FIELD(float, self, 0x168));  // fmul [esi+0x168]
        const Ext c3dup = c3;  // fld st(0)
        const Ext c3sum = c3 + ext_f32(GP4_FIELD(float, self, 0x178));  // fadd [esi+0x178]
        const uint16_t sw4 = fcom(c3sum, ext_f32(GP4_GLOBAL(float, 0x005fa0c4)));  // fcomp [0x5fa0c4]
        c.eax = (c.eax & 0xffff0000u) | sw4;  // 005caa6f fnstsw ax
        if ((sw4 & 0x0100u) == 0) {
            // je 005caabb: early return. The original's fnstsw at 005caa6f runs with one
            // value left on the x87 stack (the fld st(0) duplicate at 005caa61), so with an
            // empty entry stack TOP = 7 and the status word's high byte carries 0x3800 on
            // top of the compare's C-bits; the x87 helpers mask TOP out of the fcom mask,
            // so it is added back here. (Observed on the original: eax 0x00003801.)
            c.eax = (c.eax & 0xffff0000u) | (sw4 & 0x4500u) | 0x3800u;
            c.eax = (c.eax & ~0xffu) | bl;  // mov al, bl
            *r = c;
            return;
        }
        // C0 = 1: 005caa76, argument = c3dup * fVar2
        const Ext argBExt = c3dup * ext_f32(fVar2);  // fmul [esp+0x10]
        argB = narrow_f32(argBExt);
        siteB = true;
    }
    if (siteB) {
        c.ecx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(member));  // mov ecx, edi
        const uint32_t a1[1] = {fbits(argB)};
        gp4::call_regs_stdcall(0x005d4de0, c, a1);  // 005caa86
        c.ecx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(member));  // mov ecx, edi
        c.st_out = 1;
        gp4::call_regs(0x005d4fe0, c);  // 005caa8d, quotient left in st0
        const Ext q2 = out_st(c, 0);
        c.st_out = 0;
        c.eax = (c.eax & ~0xffu) | bl;  // 005caa9b mov al, bl
        // site B tail: 2*[0x3b4] kept at 80 bits (no f32 store here)
        Ext t = ext_f32(GP4_FIELD(float, self, 0x3b4));  // fld [esi+0x3b4]
        t = t + t;  // fadd st(0), st(0)
        t = ext_f32(self->field_90) - t;  // fsubr [esi+0x90]
        t = ext_f32(GP4_FIELD(float, self, 0x170)) - t;  // fsubr [esi+0x170]
        t = q2 * t;  // fmulp st(1)
        t = fchs(t);  // fchs
        GP4_FIELD(float, self, 0x178) = narrow_f32(t);  // fstp [esi+0x178]
    }
    *r = c;
}
GP4_IMPL(0x005ca870, FUN_005ca870, "regs(ecx:ptr[0x400]:{0x28:i32[-2..2], 0x90:f32{=0.25,1.0,4.0,-2.0,10.0,1073741824.0,0.1}, 0x160:i32[1..5], 0x168:f32{=0.25,1.0,4.0,-2.0,10.0,0.7,-0.5}, 0x170:f32{=0.25,1.0,4.0,-2.0,10.0,1073741824.0,0.7}, 0x178:f32{=0.25,1.0,-2.0,0.3,-1.0}, 0x180:u32{=0x005fa8cc}, 0x204:f32{=0.25,1.0,-2.0,0.5}, 0x208:f32{=0.25,1.0,-2.0,0.5}, 0x2e0:nptr[0x120]:{0x11c:u32{=0,1}}, 0x2e4:nptr[0x120]:{0x11c:u32{=0,1}}, 0x2f0:u32{=0,1}, 0x2f4:f32{=-1.0,0.5,2.0}, 0x318:i32{=0,1}, 0x31c:i32{=0,1}, 0x328:f32{=0.25,1.0,-2.0,0.5}, 0x32c:f32{=0.25,1.0,-2.0,0.5}, 0x334:f32{=-1.0,0.0,1.0}, 0x338:f32{=-2.0,0.5,3.0}, 0x33c:f32{=-1.0,0.0,2.0}, 0x359:u8{=0,1}, 0x3a0:i32[-1..4], 0x3b4:f32{=0.25,1.0,-2.0,9.313225746154785e-10,0.3}, 0x3c0:i32[-10..10], 0x3c4:i32[0..4], 0x3d8:ptr[0x100]:{0*5/0x28:ptr[0x1800]:{0*4/0x5e4:ptr[0x80]:{0x20:u32{=0x005a8350},0x38:u32{=0x005a82a0}}}, 8*5/0x28:i32[-1..3], 0x10*5/0x28:i32[0..4], 0x1c*5/0x28:ptr[0x20]:i32[0..3]}}, arg0:i32{=1,2,0,3}) -> (eax, ecx); pop=4")
