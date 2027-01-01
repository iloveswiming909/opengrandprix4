#include <gp4/gp4.h>
#include <gp4/x87.h>


#pragma pack(push, 1)
// UI animation node (constructor 0x005c2ad0, ticked by 0x005c3aa0 walking the +0x10 list via +0xe8).
struct Anim_005c2b80 {
    uint32_t Mode00;        // 0x000 kind of animation: 1..0xb
    uint8_t  Unknown04[8];
    float    Start0c;       // 0x00c start time
    float    Duration10;    // 0x010 duration
    uint32_t End14;         // 0x014 mode1: target alpha byte
    uint32_t State18;       // 0x018 0 idle / 1 running / 2 done
    float    Progress1c;    // 0x01c last t
    uint8_t  Flag20;        // 0x020
    uint8_t  Unknown21[3];
    uint32_t Child24;       // 0x024 child index
    uint32_t Value28;       // 0x028
    uint32_t ColEnd2c;      // 0x02c
    uint32_t ColEnd30;      // 0x030
    uint32_t ColEnd34;      // 0x034
    uint32_t ColEnd38;      // 0x038
    uint32_t ColStart3c;    // 0x03c
    uint32_t ColStart40;    // 0x040
    uint32_t ColStart44;    // 0x044
    int32_t  ColDelta48;    // 0x048
    int32_t  ColDelta4c;    // 0x04c
    int32_t  ColDelta50;    // 0x050
    int32_t  ColDelta54;    // 0x054
    float    PosEnd58;      // 0x058
    float    PosEnd5c;      // 0x05c
    float    PosDelta60;    // 0x060
    float    PosDelta64;    // 0x064
    float    PosStart68;    // 0x068
    float    PosStart6c;    // 0x06c
    float    SizeEnd70;     // 0x070
    float    SizeEnd74;     // 0x074
    float    SizeDelta78;   // 0x078
    float    SizeDelta7c;   // 0x07c
    float    SizeStart80;   // 0x080
    float    SizeStart84;   // 0x084
    uint32_t Val88;         // 0x088
    uint32_t Val8c;         // 0x08c
    uint32_t Val90;         // 0x090
    int32_t  Delta94;       // 0x094
    uint32_t Val98;         // 0x098
    uint32_t Val9c;         // 0x09c
    uint32_t Vala0;         // 0x0a0
    uint32_t Vala4;         // 0x0a4
    int32_t  Deltaa8;       // 0x0a8
    uint32_t Axisac;        // 0x0ac scroll axis selector
    float    ScrollEndb0;   // 0x0b0
    float    ScrollStartb4; // 0x0b4
    float    ScrollDeltab8; // 0x0b8
    uint16_t SoundIdbc;     // 0x0bc
    uint8_t  Unknownbe[2];
    uint32_t SoundModec0;   // 0x0c0 3 = start / 0xd = volume-anim
    uint32_t SoundBuffc4;   // 0x0c4 (its address is passed to 0x005b4500)
    uint32_t SoundEndc8;    // 0x0c8
    uint32_t SoundStartcc;  // 0x0cc
    int32_t  SoundDeltad0;  // 0x0d0
    uint32_t SubTyped4;     // 0x0d4 {1,2,4,8}
    uint8_t  Unknownd8[4];
    uint32_t Valdc;         // 0x0dc
    float    Vale0;         // 0x0e0
    float    Deltae4;       // 0x0e4
    uint32_t Nexte8;        // 0x0e8 next node
};
#pragma pack(pop)

#define C0_005c2b80  0x0100u   // fnstsw mask bit for `test ah, 1`
#define C03_005c2b80 0x4100u   // fnstsw mask bits for `test ah, 0x41`

#define DAT_005fa0d0 GP4_GLOBAL(float, 0x005fa0d0)
#define DAT_005fa124 GP4_GLOBAL(float, 0x005fa124)
#define DAT_005fa1f8 GP4_GLOBAL(float, 0x005fa1f8)

// edx is a caller-read register carried through every callee: feed it in, take it back out.
static void CALL_005c2b80(gp4::Regs& c, uint32_t addr, uint32_t& edx) {
    c.edx = edx;
    gp4::call_regs(addr, c);
    edx = c.edx;
}
// callee-pops-N-args call at a runtime address (vtable slots and thiscall-style helpers).
static void VCALL_005c2b80(gp4::Regs& c, uint32_t addr, const uint32_t* args, uint32_t n, uint32_t& edx) {
    c.edx = edx;
    gp4_call_regs_stdcall(addr, &c, args, n);
    edx = c.edx;
}

// Runs the CRT float-to-int routine 0x005daabc on an extended value kept on the x87 stack.
static int32_t Ftol_005c2b80(const gp4::x87::Ext& value) {
    gp4::Regs f = {};
    f.st_in = 1;
    gp4::x87::set_in_st(f, 0, value);
    gp4::call_regs(0x005daabc, f);
    return static_cast<int32_t>(f.eax);
}

// FUNCTION: GP4 0x005c2b80
uint8_t __fastcall FUN_005c2b80(Anim_005c2b80* self, void* edx_, float t, uint8_t* view, uint32_t flag) {
    using namespace gp4::x87;
    gp4::Regs c = {};
    uint32_t edx_out = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(edx_));
    uint32_t cl = (self->Flag20 != 0) ? 1 : (flag & 0xff);
    // esi is `self` for the whole body; ebx stays the zeroed scratch register.
    c.esi = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));

    // Trigger gate: in window [Start, Start+Duration] with Duration inside [DAT_005fa1f8, DAT_005fa124],
    // or a forced (cl != 0) re-trigger.
    bool trig = false;
    if (!(fcom(ext_f32(t), ext_f32(self->Start0c)) & C0_005c2b80) &&
        !(fcom(ext_f32(self->Duration10), ext_f32(DAT_005fa1f8)) & C0_005c2b80) &&
         (fcom(ext_f32(self->Duration10), ext_f32(DAT_005fa124)) & C03_005c2b80)) {
        trig = true;
    }
    if (cl != 0) {
        trig = true;
    }

    if (trig) {
        // Dispatch A: retrigger / start.
        edx_out = self->State18;
        if (self->State18 == 2) {
            return static_cast<uint8_t>(2);
        }
        self->State18 = 2;
        if (cl != 0) {
            self->State18 = 0;
        }
        uint32_t mode = self->Mode00 - 1;
        if (mode > 0xa) {
            return static_cast<uint8_t>(mode);
        }
        const uint32_t* vtb = *reinterpret_cast<const uint32_t**>(view);
        c.ecx = reinterpret_cast<uintptr_t>(view);
        switch (mode) {
        case 0: {   // mode 1: set child colour
            uint32_t a[3] = {self->Child24, self->Value28, 0};
            c.eax = reinterpret_cast<uintptr_t>(vtb);
            VCALL_005c2b80(c, vtb[8], a, 3, edx_out = self->Child24);
            return static_cast<uint8_t>(c.eax);
        }
        case 1: {   // mode 2: set position
            uint32_t a[3] = {*reinterpret_cast<uint32_t*>(&self->PosEnd58), *reinterpret_cast<uint32_t*>(&self->PosEnd5c), 0};
            c.eax = reinterpret_cast<uintptr_t>(vtb);
            VCALL_005c2b80(c, vtb[1], a, 3, edx_out = *reinterpret_cast<uint32_t*>(&self->PosEnd58));
            return static_cast<uint8_t>(c.eax);
        }
        case 2: {   // mode 3: set size pair
            uint32_t a[3] = {self->Val98, self->Val88, 0};
            c.eax = reinterpret_cast<uintptr_t>(vtb);
            VCALL_005c2b80(c, vtb[9], a, 3, edx_out = self->Val98);
            return static_cast<uint8_t>(c.eax);
        }
        case 3:
        case 4: {   // modes 4,5
            uint32_t a[3] = {self->Val98, self->Val90, 0};
            c.eax = reinterpret_cast<uintptr_t>(vtb);
            VCALL_005c2b80(c, vtb[10], a, 3, edx_out = self->Val98);
            return static_cast<uint8_t>(c.eax);
        }
        case 5: {   // mode 6
            uint32_t a[3] = {*reinterpret_cast<uint32_t*>(&self->SizeEnd70), *reinterpret_cast<uint32_t*>(&self->SizeEnd74), 0};
            c.eax = reinterpret_cast<uintptr_t>(vtb);
            VCALL_005c2b80(c, vtb[3], a, 3, edx_out = *reinterpret_cast<uint32_t*>(&self->SizeEnd70));
            return static_cast<uint8_t>(c.eax);
        }
        case 6: {   // mode 7
            uint32_t a[2] = {self->Val9c, 0};
            c.eax = reinterpret_cast<uintptr_t>(vtb);
            VCALL_005c2b80(c, vtb[14], a, 2, edx_out = self->Val9c);
            return static_cast<uint8_t>(c.eax);
        }
        case 7: {   // mode 8
            uint32_t a[2] = {self->Vala0, 0};
            c.eax = reinterpret_cast<uintptr_t>(vtb);
            VCALL_005c2b80(c, vtb[15], a, 2, edx_out = self->Vala0);
            return static_cast<uint8_t>(c.eax);
        }
        case 8: {   // mode 9: scroll to end; arm 0x5c2cb1 leaves eax=Fb0
            uint32_t a[3] = {self->Axisac, *reinterpret_cast<uint32_t*>(&self->ScrollEndb0), 0};
            c.eax = *reinterpret_cast<uint32_t*>(&self->ScrollEndb0);
            VCALL_005c2b80(c, 0x005d8a70, a, 3, edx_out);
            return static_cast<uint8_t>(c.eax);
        }
        case 9: {   // mode 10: sound
            if (self->SoundModec0 == 3) {
                uint32_t cxv = (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) & 0xffff0000u) | self->SoundIdbc;
                uint32_t a5[5] = {3, cxv,
                    static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&self->SoundBuffc4)), 0, 0};
                c.ecx = cxv;
                c.eax = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&self->SoundBuffc4));
                c.edx = edx_out;
                gp4::call_regs_cdecl(0x005b4500, c, a5);
                edx_out = c.edx;
                // 0x005bc220 is 'ret' (pops nothing): the original's 'push ebx; push ebx' are dead
                // stack that become 0x005b4500's param_4/param_5, not real arguments -> regs call.
                c.ecx = 0x00b30498;
                CALL_005c2b80(c, 0x005bc220, edx_out);
                uint32_t dxv = (edx_out & 0xffff0000u) | self->SoundIdbc;
                uint32_t a3[5] = {8, dxv, c.eax, 0, 0};
                c.edx = dxv;
                gp4::call_regs_cdecl(0x005b4500, c, a3);
                edx_out = c.edx;
                return static_cast<uint8_t>(c.eax);
            }
            if (self->SoundModec0 == 0xd) {
                uint32_t a[3] = {self->SoundEndc8, 1, 1};
                c.ecx = 0x00b30498;
                c.eax = self->SoundModec0;
                VCALL_005c2b80(c, 0x005bbf70, a, 3, edx_out = self->SoundEndc8);
                return static_cast<uint8_t>(c.eax);
            }
            return static_cast<uint8_t>(self->SoundModec0);
        }
        default: {  // mode 0xb: sub-type dispatch, arm 0x5c2d2f (table 0x5c3408)
            uint32_t sub = self->SubTyped4 - 1;
            if (sub > 7) {
                return static_cast<uint8_t>(sub);
            }
            uint32_t fn;
            uint32_t dlive = edx_out;
            switch (sub) {
            case 0: fn = 0x005d2420; c.eax = self->Valdc; break;               // 0x5c2d46
            case 1: fn = 0x005d23c0; c.eax = sub; break;                      // 0x5c2d60
            case 3: fn = 0x005d2480; c.eax = sub; dlive = self->Valdc; break; // 0x5c2d7a
            case 7: fn = 0x005d24e0; c.eax = self->Valdc; break;              // 0x5c2d94
            default:
                return static_cast<uint8_t>(sub);
            }
            uint32_t a[3] = {1, self->Valdc, 0};
            VCALL_005c2b80(c, fn, a, 3, dlive);
            edx_out = dlive;
            return static_cast<uint8_t>(c.eax);
        }
        }
    }

    uint32_t eax_out = self->State18;
    if (self->State18 == 0) {
        // Setup path: only while t is inside [Start, Start+Duration]. The fnstsw that feeds each
        // gate also lands in ax: the gate-fail exits return the status word (0x0100 = C0), not 0.
        uint16_t sw = fcom(ext_f32(t), ext_f32(self->Start0c));
        if (sw & C0_005c2b80) {
            return static_cast<uint8_t>(sw);
        }
        sw = fcom(ext_f32(self->Duration10) + ext_f32(self->Start0c), ext_f32(t));
        if (sw & C0_005c2b80) {
            return static_cast<uint8_t>(sw);
        }
        self->State18 = 1;
        uint32_t mode = self->Mode00 - 1;
        if (mode > 0xa) {
            return static_cast<uint8_t>(mode);
        }
        const uint32_t* vtb = *reinterpret_cast<const uint32_t**>(view);
        c.ecx = reinterpret_cast<uintptr_t>(view);
        switch (mode) {
        case 0: {   // mode 1: latch the colour ramp from the view's child table
            const uint8_t* p = view + self->Child24 * 4 + 0x74;
            self->ColStart3c = p[2];
            self->ColStart40 = p[1];
            uint32_t w = *reinterpret_cast<const uint32_t*>(p);
            self->ColStart44 = w & 0xff;
            self->End14 = w >> 0x18;
            self->ColDelta48 = self->ColEnd2c - self->ColStart3c;
            self->ColDelta4c = self->ColEnd30 - self->ColStart40;
            self->ColDelta50 = self->ColEnd34 - self->ColStart44;
            self->ColDelta54 = self->ColEnd38 - self->End14;
            return static_cast<uint8_t>(self->ColEnd38 - self->End14);
        }
        case 1: {   // mode 2: latch the position ramp
            self->PosStart68 = GP4_FIELD(float, view, 0x84);
            self->PosStart6c = GP4_FIELD(float, view, 0x88);
            self->PosDelta60 = narrow_f32(ext_f32(self->PosEnd58) - ext_f32(self->PosStart68));
            self->PosDelta64 = narrow_f32(ext_f32(self->PosEnd5c) - ext_f32(self->PosStart6c));
            return static_cast<uint8_t>(reinterpret_cast<uintptr_t>(view));
        }
        case 4: {   // mode 5: measure via vt+0x2c
            uint32_t a[1] = {self->Val98};
            c.eax = reinterpret_cast<uintptr_t>(vtb);
            VCALL_005c2b80(c, vtb[11], a, 1, edx_out = self->Val98);
            self->Val8c = c.eax;
            self->Delta94 = self->Val90 - c.eax;
            return static_cast<uint8_t>(c.eax);
        }
        case 5: {   // mode 6: latch the second ramp
            self->SizeStart80 = GP4_FIELD(float, view, 0x8c);
            self->SizeStart84 = GP4_FIELD(float, view, 0x90);
            self->SizeDelta78 = narrow_f32(ext_f32(self->SizeEnd70) - ext_f32(self->SizeStart80));
            self->SizeDelta7c = narrow_f32(ext_f32(self->SizeEnd74) - ext_f32(self->SizeStart84));
            return static_cast<uint8_t>(reinterpret_cast<uintptr_t>(view));
        }
        case 7: {   // mode 8: measure via vt+0x40
            c.eax = reinterpret_cast<uintptr_t>(vtb);
            c.edx = reinterpret_cast<uintptr_t>(vtb);
            gp4_call_regs_stdcall(vtb[16], &c, nullptr, 0);
            edx_out = c.edx;
            self->Vala4 = c.eax;
            self->Deltaa8 = self->Vala0 - c.eax;
            return static_cast<uint8_t>(c.eax);
        }
        case 8: {   // mode 9: latch the scroll ramp
            if (self->Axisac == 0) {
                self->ScrollStartb4 = GP4_FIELD(float, view, 0x114);
                self->ScrollDeltab8 = narrow_f32(ext_f32(self->ScrollEndb0) - ext_f32(self->ScrollStartb4));
                return static_cast<uint8_t>(GP4_FIELD(uint32_t, view, 0x114));
            }
            self->ScrollStartb4 = GP4_FIELD(float, view, 0x110);
            self->ScrollDeltab8 = narrow_f32(ext_f32(self->ScrollEndb0) - ext_f32(self->ScrollStartb4));
            return static_cast<uint8_t>(mode);
        }
        case 9: {   // mode 10
            if (self->SoundModec0 == 0xd) {
                c.ecx = 0x00b30498;
                CALL_005c2b80(c, 0x005bc200, edx_out);
                self->SoundStartcc = c.eax;
                self->SoundDeltad0 = self->SoundEndc8 - c.eax;
                return static_cast<uint8_t>(c.eax);
            }
            return static_cast<uint8_t>(mode);
        }
        case 10: {  // mode 0xb: latch the sub-typed ramp
            uint32_t sub = self->SubTyped4 - 1;
            if (sub > 7) {
                self->Deltae4 = narrow_f32(ext_f32(*reinterpret_cast<const float*>(&self->Valdc)) - ext_f32(self->Vale0));
                return static_cast<uint8_t>(sub);
            }
            uint32_t e = sub, d = edx_out;
            switch (sub) {
            case 0:
                d = reinterpret_cast<uintptr_t>(view);
                e = GP4_FIELD(uint32_t, view, 0x3b4);
                self->Vale0 = GP4_FIELD(float, view, 0x3b4);
                break;
            case 1:
                d = GP4_FIELD(uint32_t, view, 0x3ac);
                self->Vale0 = GP4_FIELD(float, view, 0x3ac);
                break;
            case 3:
                e = reinterpret_cast<uintptr_t>(view);
                self->Vale0 = GP4_FIELD(float, view, 0x3b0);
                break;
            case 7:
                d = reinterpret_cast<uintptr_t>(view);
                e = GP4_FIELD(uint32_t, view, 0x3a4);
                self->Vale0 = GP4_FIELD(float, view, 0x3a4);
                break;
            default:
                break;
            }
            self->Deltae4 = narrow_f32(ext_f32(*reinterpret_cast<const float*>(&self->Valdc)) - ext_f32(self->Vale0));
            return static_cast<uint8_t>(e);
        }
        default:
            return static_cast<uint8_t>(mode);
        }
    }
    eax_out = self->State18 - 1;
    if (self->State18 != 1) {
        return static_cast<uint8_t>(eax_out);
    }
    // Running: t-local = clamped progress in [0, ~1].
    float f = narrow_f32((ext_f32(t) - ext_f32(self->Start0c)) / ext_f32(self->Duration10));
    self->Progress1c = f;
    if (!(fcom(ext_f32(f), ext_f32(DAT_005fa0d0)) & C0_005c2b80)) {
        // t >= DAT_005fa0d0: finished -> State18 = 0, dispatch B (final values).
        self->State18 = 0;
        uint32_t mode = self->Mode00 - 1;
        if (mode > 0xa) {
            return static_cast<uint8_t>(mode);
        }
        const uint32_t* vtb = *reinterpret_cast<const uint32_t**>(view);
        c.ecx = reinterpret_cast<uintptr_t>(view);
        switch (mode) {
        case 0: {   // mode 1: arm 0x5c2e00: eax=F24 edx=vtb
            uint32_t a[3] = {self->Child24, self->Value28, 0};
            c.eax = self->Child24;
            c.edx = reinterpret_cast<uintptr_t>(vtb);
            gp4_call_regs_stdcall(vtb[8], &c, a, 3);
            edx_out = c.edx;
            return static_cast<uint8_t>(c.eax);
        }
        case 1: {   // mode 2: arm 0x5c2e19: eax=F58 edx=vtb
            uint32_t a[3] = {*reinterpret_cast<uint32_t*>(&self->PosEnd58), *reinterpret_cast<uint32_t*>(&self->PosEnd5c), 0};
            c.eax = *reinterpret_cast<uint32_t*>(&self->PosEnd58);
            c.edx = reinterpret_cast<uintptr_t>(vtb);
            gp4_call_regs_stdcall(vtb[1], &c, a, 3);
            edx_out = c.edx;
            return static_cast<uint8_t>(c.eax);
        }
        case 2: {   // mode 3: arm 0x5c2e4b: vt+0x24 {F98,F88} eax=F98 edx=vtb
            uint32_t a[3] = {self->Val98, self->Val88, 0};
            c.eax = self->Val98;
            c.edx = reinterpret_cast<uintptr_t>(vtb);
            gp4_call_regs_stdcall(vtb[9], &c, a, 3);
            edx_out = c.edx;
            return static_cast<uint8_t>(c.eax);
        }
        case 3:
        case 4: {   // modes 4,5: arm 0x5c2e6a: vt+0x28 {F98,F90} eax=F98 edx=vtb
            uint32_t a[3] = {self->Val98, self->Val90, 0};
            c.eax = self->Val98;
            c.edx = reinterpret_cast<uintptr_t>(vtb);
            gp4_call_regs_stdcall(vtb[10], &c, a, 3);
            edx_out = c.edx;
            return static_cast<uint8_t>(c.eax);
        }
        case 5: {   // mode 6: arm 0x5c2e32: vt+0xc {F70,F74} eax=F70 edx=vtb
            uint32_t a[3] = {*reinterpret_cast<uint32_t*>(&self->SizeEnd70), *reinterpret_cast<uint32_t*>(&self->SizeEnd74), 0};
            c.eax = *reinterpret_cast<uint32_t*>(&self->SizeEnd70);
            c.edx = reinterpret_cast<uintptr_t>(vtb);
            gp4_call_regs_stdcall(vtb[3], &c, a, 3);
            edx_out = c.edx;
            return static_cast<uint8_t>(c.eax);
        }
        case 6: {   // mode 7: arm 0x5c2e89: vt+0x38 {F9c,0} eax=F9c edx=vtb
            uint32_t a[2] = {self->Val9c, 0};
            c.eax = self->Val9c;
            c.edx = reinterpret_cast<uintptr_t>(vtb);
            gp4_call_regs_stdcall(vtb[14], &c, a, 2);
            edx_out = c.edx;
            return static_cast<uint8_t>(c.eax);
        }
        case 7: {   // mode 8: arm 0x5c2ea1: vt+0x3c {Fa0,0} eax=Fa0 edx=vtb
            uint32_t a[2] = {self->Vala0, 0};
            c.eax = self->Vala0;
            c.edx = reinterpret_cast<uintptr_t>(vtb);
            gp4_call_regs_stdcall(vtb[15], &c, a, 2);
            edx_out = c.edx;
            return static_cast<uint8_t>(c.eax);
        }
        case 8: {   // mode 9: arm 0x5c2eb9: eax=mode edx=Fac
            uint32_t a[3] = {self->Axisac, *reinterpret_cast<uint32_t*>(&self->ScrollEndb0), 0};
            c.eax = mode;
            VCALL_005c2b80(c, 0x005d8a70, a, 3, edx_out = self->Axisac);
            return static_cast<uint8_t>(c.eax);
        }
        case 9: {   // mode 10: arm 0x5c2ed8: eax=Fc8, edx stays live
            if (self->SoundModec0 == 0xd) {
                uint32_t a[3] = {self->SoundEndc8, 1, 1};
                c.ecx = 0x00b30498;
                c.eax = self->SoundEndc8;
                VCALL_005c2b80(c, 0x005bbf70, a, 3, edx_out);
                return static_cast<uint8_t>(c.eax);
            }
            return static_cast<uint8_t>(mode);
        }
        default: {  // mode 0xb: arm 0x5c2f01 sub-dispatch (table 0x5c3454)
            uint32_t sub = self->SubTyped4 - 1;
            if (sub > 7) {
                return static_cast<uint8_t>(sub);
            }
            uint32_t fn;
            uint32_t dlive = edx_out;
            switch (sub) {
            case 0: fn = 0x005d2420; c.eax = sub; break;                      // 0x5c2f18
            case 1: fn = 0x005d23c0; c.eax = sub; dlive = self->Valdc; break; // 0x5c2f32
            case 3: fn = 0x005d2480; c.eax = self->Valdc; break;              // 0x5c2f4c
            case 7: fn = 0x005d24e0; c.eax = sub; break;                      // 0x5c2f66
            default:
                return static_cast<uint8_t>(sub);
            }
            uint32_t a[3] = {1, self->Valdc, 0};
            VCALL_005c2b80(c, fn, a, 3, dlive);
            edx_out = dlive;
            return static_cast<uint8_t>(c.eax);
        }
        }
    }
    // Interpolating path (dispatch C).
    {
        uint32_t mode = self->Mode00 - 1;
        const uint32_t* vtb = *reinterpret_cast<const uint32_t**>(view);
        c.ecx = reinterpret_cast<uintptr_t>(view);
        switch (mode) {
        case 0: {   // mode 1: packed ARGB lerp via four __ftol calls; eax=last ftol, edx=F24
            uint32_t packed = static_cast<uint32_t>(Ftol_005c2b80(ext_i32(self->ColDelta54) * ext_f32(f)));
            packed = (packed + self->End14) << 8;
            packed = (packed + static_cast<uint32_t>(Ftol_005c2b80(ext_i32(self->ColDelta48) * ext_f32(f))) + self->ColStart3c) << 8;
            packed = (packed + static_cast<uint32_t>(Ftol_005c2b80(ext_i32(self->ColDelta4c) * ext_f32(f))) + self->ColStart40) << 8;
            int32_t last = Ftol_005c2b80(ext_i32(self->ColDelta50) * ext_f32(f));
            packed = packed + static_cast<uint32_t>(last) + self->ColStart44;
            uint32_t a[3] = {self->Child24, packed, 0};
            c.eax = static_cast<uint32_t>(last);
            VCALL_005c2b80(c, vtb[8], a, 3, edx_out = self->Child24);
            return static_cast<uint8_t>(c.eax);
        }
        case 1: {
            float a1 = narrow_f32(ext_f32(f) * ext_f32(self->PosDelta60) + ext_f32(self->PosStart68));
            float a2 = narrow_f32(ext_f32(f) * ext_f32(self->PosDelta64) + ext_f32(self->PosStart6c));
            uint32_t a[3] = {*reinterpret_cast<uint32_t*>(&a1), *reinterpret_cast<uint32_t*>(&a2), 0};
            c.eax = reinterpret_cast<uintptr_t>(vtb);
            c.edx = edx_out;
            gp4_call_regs_stdcall(vtb[1], &c, a, 3);
            edx_out = c.edx;
            return static_cast<uint8_t>(c.eax);
        }
        case 4: {   // mode 5: eax=F98, edx live per 0x5c3060
            int32_t v = Ftol_005c2b80(ext_i32(self->Delta94) * ext_f32(f));
            uint32_t sum = static_cast<uint32_t>(v) + self->Val8c;
            uint32_t a[3] = {self->Val98, sum, 0};
            c.eax = self->Val98;
            VCALL_005c2b80(c, vtb[10], a, 3, edx_out);
            return static_cast<uint8_t>(c.eax);
        }
        case 5: {   // mode 6: eax=mode edx=vtb per 0x5c302d
            float a1 = narrow_f32(ext_f32(f) * ext_f32(self->SizeDelta78) + ext_f32(self->SizeStart80));
            float a2 = narrow_f32(ext_f32(f) * ext_f32(self->SizeDelta7c) + ext_f32(self->SizeStart84));
            uint32_t a[3] = {*reinterpret_cast<uint32_t*>(&a1), *reinterpret_cast<uint32_t*>(&a2), 0};
            c.eax = mode;
            c.edx = reinterpret_cast<uintptr_t>(vtb);
            gp4_call_regs_stdcall(vtb[3], &c, a, 3);
            edx_out = c.edx;
            return static_cast<uint8_t>(c.eax);
        }
        case 7: {   // mode 8: eax=sum, edx live per 0x5c3092
            int32_t v = Ftol_005c2b80(ext_i32(self->Deltaa8) * ext_f32(f));
            uint32_t sum = static_cast<uint32_t>(v) + self->Vala4;
            uint32_t a[2] = {sum, 0};
            c.eax = sum;
            VCALL_005c2b80(c, vtb[15], a, 2, edx_out);
            return static_cast<uint8_t>(c.eax);
        }
        case 8: {   // mode 9: eax=mode, edx live per 0x5c30bd
            float v = narrow_f32(ext_f32(f) * ext_f32(self->ScrollDeltab8) + ext_f32(self->ScrollStartb4));
            uint32_t a[3] = {self->Axisac, *reinterpret_cast<uint32_t*>(&v), 0};
            c.eax = mode;
            VCALL_005c2b80(c, 0x005d8a70, a, 3, edx_out);
            return static_cast<uint8_t>(c.eax);
        }
        case 9: {   // mode 10: eax=mode, edx=Fc8 per 0x5c30e9
            if (self->SoundModec0 == 0xd) {
                uint32_t a[3] = {self->SoundEndc8, 1, 1};
                c.ecx = 0x00b30498;
                c.eax = mode;
                VCALL_005c2b80(c, 0x005bbf70, a, 3, edx_out = self->SoundEndc8);
                return static_cast<uint8_t>(c.eax);
            }
            return static_cast<uint8_t>(mode);
        }
        case 10: {  // mode 0xb: arm 0x5c3112 (table 0x5c34a0)
            float fv = narrow_f32(ext_f32(f) * ext_f32(self->Deltae4) + ext_f32(self->Vale0));
            uint32_t fvb = *reinterpret_cast<uint32_t*>(&fv);
            uint32_t sub = self->SubTyped4 - 1;
            if (sub > 7) {
                return static_cast<uint8_t>(sub);
            }
            uint32_t fn;
            uint32_t dlive = edx_out;
            switch (sub) {
            case 0: fn = 0x005d2420; c.eax = fvb; break;               // 0x5c313f
            case 1: fn = 0x005d23c0; c.eax = sub; break;              // 0x5c3157
            case 3: fn = 0x005d2480; c.eax = sub; dlive = fvb; break; // 0x5c316f
            case 7: fn = 0x005d24e0; c.eax = fvb; break;              // 0x5c3187
            default:
                return static_cast<uint8_t>(sub);
            }
            uint32_t a[3] = {1, fvb, 0};
            VCALL_005c2b80(c, fn, a, 3, dlive);
            edx_out = dlive;
            return static_cast<uint8_t>(c.eax);
        }
        default:
            return static_cast<uint8_t>(mode);
        }
    }
}

GP4_IMPL(0x005c2b80, FUN_005c2b80, "thiscall(ptr[0x100]:{0:u32{=10,11,11,11,1,2,3,4,5,6,7,8,9,0,12}, 0xc:f32[0..8], 0x10:f32{=0.0,0.01,0.1,0.5,1.0,5.0,5.0,30.0,30.0,30.0}, 0x14:u32, 0x18:u32{=0,0,0,0,1,1,1,1,2,3}, 0x1c:f32, 0x20:u8{=0,0,0,0,1}, 0x24:u32{=0,1,2}, 0x28:u32, 0x2c*6/4:u32{=0,1,128,255,0x40}, 0x48*4/4:i32[-300..300], 0x58*6/4:f32[-100..100], 0x88*9/4:i32[-300..300], 0xac:u32{=0,1,2}, 0xb0*3/4:f32[-100..100], 0xbc:u16{=0,1,0x1234}, 0xc0:u32{=0xd,0xd,3,5,0}, 0xc8:i32[0..1000], 0xd4:u32{=1,1,2,2,4,4,8,8,7,9}, 0xdc:u32{=0,1,0x40000000}, 0xe0:f32[-100..100], 0xe4:f32[-100..100], 0xe8:u32{=0}}, f32[-2..24], ptr[0x3c0]:{0:ptr[0x44]:{4:u32{=0x005a8350}, 0xc:u32{=0x005a8350}, 0x20:u32{=0x005a8350}, 0x24:u32{=0x005a8350}, 0x28:u32{=0x005a8350}, 0x2c:u32{=0x005a82b0}, 0x38:u32{=0x005a82a0}, 0x3c:u32{=0x005a82a0}, 0x40:u32{=0x005cb680}}, 0x30:u8{=0,1}, 0x74*16/1:u8{=0,1,128,255}, 0x84*4/4:f32[-100..100], 0x110:i32[-50..50], 0x114:i32[-50..50], 0x1b0:u32[0..3], 0x1b4:ptr[0xd8]:{8*3/0x34:ptr[0x10]:{4:ptr[0x200]:bytes, 8:ptr[0x400]:bytes}, 0xc*3/0x34:i32[0..3]}, 0x1c4:ptr[0x40]:{0*3/0xc:i32{=-1,0}}, 0x1f8:u8{=0,1}, 0x1fc:i32[0..2], 0x3a4:f32[-100..100], 0x3ac:f32[-100..100], 0x3b0:f32[-100..100], 0x3b4:f32[-100..100]}, i32{=0,0,0,0,1,2}) -> u8; globals=layout=d3ddev_00b2e808; comfail=off; cases=1500; wall=1800; gfields={0x00b30498:ptr[0x100]:{0:f32[-100..100], 4:f32[0..500], 8:f32[-100..100], 0x10:f32[-100..100], 0x20:f32[-100..100], 0x24:f32[-100..100], 0x28:u8{=0,1}, 0x2c:u32{=0,1,4}, 0x30:u32{=0,1}, 0x34:u32{=0,1}}}")
