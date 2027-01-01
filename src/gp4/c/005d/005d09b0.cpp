#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa374.h>
#include <gp4/types/Class_005fa6b0.h>

#pragma pack(push, 1)
struct Unknown_005d09b0 {
    uint32_t Result00;      // +0x00: receives the resolved control id when Value1c != 0
    uint32_t Value04;       // +0x04: control id argument
    uint8_t  Unknown08[8];
    uint32_t Kind10;        // +0x10: action kind (switch, 1..0x25)
    uint32_t Value14;       // +0x14: screen id argument
    uint32_t Value18;       // +0x18: element id / control id / sub-selector
    uint32_t Value1c;       // +0x1c: flag (write back Result00; selects the +0x60 call form)
    uint32_t Value20;       // +0x20: case-4 argument
    uint32_t Value24;       // +0x24: f32 argument bits
    uint32_t Value28;       // +0x28: case-10 argument
    uint32_t Value2c;       // +0x2c: inner selector 0..5
    uint32_t Value30;       // +0x30: inner argument
    uint32_t Value34;       // +0x34: argument
    uint32_t Value38;       // +0x38: inner selector 0..7
    uint32_t Value3c;       // +0x3c: inner argument
    uint32_t Value40;       // +0x40: inner argument
    uint32_t Value44;       // +0x44: inner argument
    uint8_t  Value48;       // +0x48: low byte of the composite +0x10 argument
    uint8_t  Unknown49[7];
    uint32_t Value50;       // +0x50: second element id
    uint8_t  Flag54;        // +0x54: when set, Value18 is resolved through the element getter
    uint8_t  Unknown55[3];
    uint8_t  Block58[4];    // +0x58: inline buffer handed to 0x005b4500
    uint32_t Value5c;       // +0x5c: volume-table argument
    uint8_t  Unknown60[0x3c];
};
#pragma pack(pop)

#define DAT_009ed5c4        GP4_GLOBAL(uint8_t, 0x009ed5c4)   // sound/mute flag
#define DAT_00b2ea18        GP4_ARRAY(uint8_t, 0x00b2ea18)    // object 0x005b7bf0 is invoked on
#define DAT_00b2f494        GP4_ARRAY(uint32_t, 0x00b2f494)   // per-slot dword table
#define DAT_00b30498        GP4_ARRAY(uint8_t, 0x00b30498)    // volume/menu object
#define DAT_00b304d4        GP4_ARRAY(uint8_t, 0x00b304d4)    // per-slot flag byte table
#define DAT_00b348f8        GP4_ARRAY(uint8_t, 0x00b348f8)    // node-list object 0x005bb130 runs on
#define g_apGuiScreenById   GP4_ARRAY(uint32_t, 0x00b35afc)   // gadget-holder table (ledger name)
#define g_apGuiControlById  GP4_ARRAY(uint32_t, 0x00b3d52c)   // UI gadget table (ledger name)
#define DAT_00b36aa0        GP4_ARRAY(uint8_t, 0x00b36aa0)    // table object 0x005bb230 runs on
#define DAT_00b36ab0        GP4_ARRAY(uint8_t, 0x00b36ab0)    // toggle object of cases 0x1e/0x1f
#define DAT_00b36ac0        GP4_ARRAY(uint8_t, 0x00b36ac0)    // language-string object
#define DAT_00b471c4        GP4_GLOBAL(uint8_t*, 0x00b471c4)  // element manager 0x005bcd00 indexes
#define DAT_00b4762c        GP4_GLOBAL(uint8_t, 0x00b4762c)   // selector byte for the +0x26c8/+0x26cc objects
#define DAT_00b4763c        GP4_GLOBAL(uint32_t, 0x00b4763c)  // object 0x005c25a0/0x005c25e0/0x005c25f0 run on
#define DAT_00b47644        GP4_GLOBAL(uint8_t*, 0x00b47644)  // the big UI object
#define DAT_00b47649        GP4_GLOBAL(uint8_t, 0x00b47649)   // flag byte

static uint32_t U32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }

// `mov edx,[ecx]; call [edx+slot]` on a GP4 object: ecx = the object, edx = its vtable, exactly as
// the original leaves them; the callee's register leftovers stay in r for the next call.
static void Vcall_005d09b0(gp4::Regs& r, uint32_t obj, uint32_t slot,
                           uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, int nargs) {
    uint32_t vt = *reinterpret_cast<const uint32_t*>(obj);
    r.ecx = obj;
    r.edx = vt;
    uint32_t target = *reinterpret_cast<const uint32_t*>(vt + slot);
    if (nargs == 1) {
        gp4_call_regs_stdcall1(target, &r, a0);
    } else if (nargs == 3) {
        gp4_call_regs_stdcall3(target, &r, a0, a1, a2);
    } else {
        gp4_call_regs_stdcall4(target, &r, a0, a1, a2, a3);
    }
}

// Dispatches a UI action record (+0x10 kind): resolves the control id (+0x18, or through the element
// getter at vtable slot +0x44 when +0x54 is set), runs the per-kind call sequence on the gadget,
// screen, element and volume tables, and echoes the resolved id into +0x00 when +0x1c is set.
// al returns the flag of kind 0x25; edx is what the last call left, which a caller passes on.
// `ret 8`.
// FUNCTION: GP4 0x005d09b0
void __cdecl FUN_005d09b0(gp4::Regs* r, int32_t /*arg0*/, int32_t arg1) {
    Unknown_005d09b0* self = reinterpret_cast<Unknown_005d09b0*>(r->ecx);
    uint32_t local38 = 0;
    uint8_t flag = 0;
    if (self->Flag54 == 0) {
        local38 = self->Value18;
        r->edx = self->Value18;
    } else {
        uint32_t a[1] = { self->Value18 };
        r->ecx = U32(DAT_00b471c4);
        gp4::call_regs_stdcall(0x005bcd00, *r, a);
        Vcall_005d09b0(*r, r->eax, 0x44, U32(&local38), 0, 0, 0, 1);
    }
    uint32_t kindm1 = self->Kind10 - 1;
    switch (self->Kind10) {
    case 1: {
        uint32_t a[3] = { self->Value14, 0, 0 };
        r->eax = self->Value14;
        r->ecx = U32(DAT_00b47644);
        gp4::call_regs_stdcall(0x005b6c00, *r, a);
        break;
    }
    case 2:
        r->eax = local38;
        if (local38 != 0) {
            uint32_t a[2] = { g_apGuiScreenById[self->Value14], 0 };
            r->edx = a[0];
            r->ecx = g_apGuiControlById[local38];
            gp4::call_regs_stdcall(0x005d8870, *r, a);
        }
        break;
    case 3:
        r->eax = local38;
        if (local38 != 0) {
            uint32_t ctrl = g_apGuiControlById[local38];
            if (self->Value1c == 0) {
                Vcall_005d09b0(*r, ctrl, 0x60, self->Value14, 0, static_cast<uint32_t>(arg1), 0, 4);
            } else {
                Vcall_005d09b0(*r, ctrl, 0x60, self->Value14, self->Value04, 0, 0, 4);
            }
        }
        break;
    case 4: {
        uint32_t l18 = 0, l14 = 0;
        r->ecx = self->Value20;
        if (self->Value20 == 1) {
            Class_005fa6b0* c = reinterpret_cast<Class_005fa6b0*>(g_apGuiControlById[self->Value04]);
            l18 = *reinterpret_cast<uint32_t*>(&c->field_84);
            l14 = *reinterpret_cast<uint32_t*>(&c->field_88);
        }
        uint32_t a[4] = { self->Value14, self->Value20, l18, l14 };
        r->ecx = U32(DAT_00b47644);
        r->eax = l18;
        r->edx = l14;
        gp4::call_regs_stdcall(0x005b6ee0, *r, a);
        break;
    }
    case 5:
    case 6:
        r->ecx = U32(DAT_00b47644);
        gp4::call_regs(0x005b6f80, *r);
        break;
    case 7:
        DAT_009ed5c4 = 1;
        r->eax = kindm1;
        r->ecx = DAT_00b4763c;
        if (r->ecx != 0) {
            uint32_t a[1] = { 2 };
            gp4::call_regs_stdcall(0x005c25a0, *r, a);
        }
        break;
    case 8:
        DAT_009ed5c4 = 0;
        r->eax = kindm1;
        r->ecx = DAT_00b4763c;
        if (r->ecx != 0) {
            uint32_t a[1] = { 1 };
            gp4::call_regs_stdcall(0x005c25a0, *r, a);
        }
        break;
    case 9:
        r->eax = local38;
        if (local38 != 0) {
            uint32_t a[1] = { self->Value24 };
            r->ecx = g_apGuiControlById[local38];
            r->st_out = 1;
            gp4::call_regs_stdcall(0x005d57b0, *r, a);
            float fv = gp4::x87::narrow_f32(gp4::x87::out_st(*r, 0));
            r->st_out = 0;
            GP4_WRITE_REGS_ARG(0, uint32_t, *reinterpret_cast<uint32_t*>(&fv));
            r->eax = local38;
            r->edx = *reinterpret_cast<uint32_t*>(&fv);
            uint32_t b[1] = { r->edx };
            r->ecx = g_apGuiControlById[local38];
            gp4::call_regs_stdcall(0x005d4c80, *r, b);
        }
        break;
    case 10:
        r->eax = local38;
        if (local38 != 0) {
            uint32_t a[2] = { self->Value28, self->Value04 };
            r->edx = self->Value28;
            r->ecx = g_apGuiControlById[local38];
            gp4::call_regs_stdcall(0x005d6970, *r, a);
        }
        break;
    case 0xb:
        r->ecx = local38;
        r->eax = kindm1;
        if (local38 == 0) {
            break;
        }
        r->eax = self->Value2c;
        switch (self->Value2c) {
        case 0:
            r->ecx = g_apGuiControlById[local38];
            gp4::call_regs(0x005d4400, *r);
            break;
        case 1:
            r->ecx = g_apGuiControlById[local38];
            gp4::call_regs(0x005d43f0, *r);
            r->ecx = g_apGuiControlById[local38];
            { uint32_t a[1] = { self->Value04 };
              gp4::call_regs_stdcall(0x005d42a0, *r, a); }
            break;
        case 2:
            r->ecx = g_apGuiControlById[local38];
            { uint32_t a[1] = { self->Value30 };
              r->edx = self->Value30;
              gp4::call_regs_stdcall(0x005d4440, *r, a); }
            break;
        case 3:
            r->ecx = g_apGuiControlById[local38];
            { uint32_t a[1] = { self->Value30 };
              gp4::call_regs_stdcall(0x005d4420, *r, a); }
            break;
        case 4:
            r->ecx = g_apGuiControlById[local38];
            { uint32_t a[1] = { self->Value30 };
              r->edx = self->Value30;
              gp4::call_regs_stdcall(0x005d4460, *r, a); }
            break;
        case 5:
            r->ecx = g_apGuiControlById[local38];
            gp4::call_regs(0x005d4410, *r);
            break;
        }
        break;
    case 0xc:
        r->eax = local38;
        if (local38 != 0) {
            uint32_t a[2] = { self->Value34, 0 };
            r->ecx = g_apGuiControlById[local38];
            gp4::call_regs_stdcall(0x005d4480, *r, a);
        }
        break;
    case 0xd:
        r->ecx = local38;
        r->eax = kindm1;
        if (local38 == 0) {
            break;
        }
        r->ecx = g_apGuiControlById[local38];
        r->eax = self->Value38;
        switch (self->Value38) {
        case 0: { uint32_t a[1] = { 1 };
                  gp4::call_regs_stdcall(0x005c61d0, *r, a); break; }
        case 1: gp4::call_regs(0x005c64f0, *r); break;
        case 2: { uint32_t a[3] = { 0, 0, self->Value3c };
                  gp4::call_regs_stdcall(0x005c5ce0, *r, a); break; }
        case 3: { uint32_t a[3] = { 0, 1, self->Value3c };
                  r->edx = self->Value3c;
                  gp4::call_regs_stdcall(0x005c5ce0, *r, a); break; }
        case 4: { uint32_t a[3] = { 1, 0, self->Value3c };
                  gp4::call_regs_stdcall(0x005c5ce0, *r, a); break; }
        case 5: { uint32_t a[3] = { 1, 1, self->Value3c };
                  r->edx = self->Value3c;
                  gp4::call_regs_stdcall(0x005c5ce0, *r, a); break; }
        case 6: { uint32_t a[2] = { 0, self->Value3c };
                  gp4::call_regs_stdcall(0x005c5fb0, *r, a); break; }
        case 7: { uint32_t a[2] = { 1, self->Value3c };
                  r->edx = self->Value3c;
                  gp4::call_regs_stdcall(0x005c5fb0, *r, a); break; }
        }
        break;
    case 0xe: {
        uint32_t a1[1] = { self->Value18 };
        r->ecx = U32(DAT_00b471c4);
        gp4::call_regs_stdcall(0x005bcd00, *r, a1);
        uint32_t el = r->eax;
        Class_005fa374* item = reinterpret_cast<Class_005fa374*>(el);
        r->ecx = U32(DAT_00b36aa0);
        uint32_t a2[1] = { item->field_08 };
        gp4::call_regs_stdcall(0x005bb230, *r, a2);
        DAT_00b304d4[self->Value18] = 1;
        DAT_00b2f494[self->Value18] = self->Value04;
        uint32_t sel = item->field_04;
        r->eax = sel - 1;
        switch (sel) {
        case 1:
        case 4:
        case 6:
            Vcall_005d09b0(*r, el, 0x18, self->Value40, 1, 0, 0, 3);
            break;
        case 2:
            Vcall_005d09b0(*r, el, 0x14, self->Value44, 1, 0, 0, 3);
            break;
        case 3:
            r->ecx = el;
            r->edx = self->Value40;
            { uint32_t a[2] = { self->Value40, 1 };
              gp4::call_regs_stdcall(0x005cb4d0, *r, a); }
            break;
        case 5:
            Vcall_005d09b0(*r, el, 0x10,
                (self->Value04 & 0xffffff00u) | self->Value48, static_cast<uint32_t>(arg1), 0, 0, 3);
            break;
        }
        r->ecx = U32(DAT_00b348f8);
        r->edx = self->Value18;
        uint32_t a3[2] = { self->Value18, 0 };
        gp4::call_regs_stdcall(0x005bb130, *r, a3);
        break;
    }
    case 0xf: {
        DAT_00b304d4[self->Value18] = 1;
        DAT_00b2f494[self->Value18] = self->Value04;
        r->edx = self->Value04;
        uint32_t a1[1] = { self->Value18 };
        r->ecx = U32(DAT_00b471c4);
        gp4::call_regs_stdcall(0x005bcd00, *r, a1);
        uint32_t el = r->eax;
        Class_005fa374* item = reinterpret_cast<Class_005fa374*>(el);
        r->ecx = U32(DAT_00b36aa0);
        uint32_t a2[1] = { item->field_08 };
        gp4::call_regs_stdcall(0x005bb230, *r, a2);
        uint32_t sel = item->field_04;
        if (sel == 1 || sel == 4) {
            Vcall_005d09b0(*r, el, 0x20, self->Value40, 0, 0, 0, 1);
        } else if (sel == 2) {
            Vcall_005d09b0(*r, el, 0x1c, self->Value44, 0, 0, 0, 1);
        } else {
            r->eax = sel - 4;
        }
        r->ecx = U32(DAT_00b348f8);
        uint32_t a3[2] = { self->Value18, 0 };
        gp4::call_regs_stdcall(0x005bb130, *r, a3);
        break;
    }
    case 0x14: {
        uint32_t a1[1] = { self->Value18 };
        r->ecx = U32(DAT_00b471c4);
        r->edx = self->Value18;
        gp4::call_regs_stdcall(0x005bcd00, *r, a1);
        uint32_t el = r->eax;
        Class_005fa374* item = reinterpret_cast<Class_005fa374*>(el);
        r->ecx = U32(DAT_00b36aa0);
        uint32_t a2[1] = { item->field_08 };
        gp4::call_regs_stdcall(0x005bb230, *r, a2);
        DAT_00b304d4[self->Value18] = 1;
        DAT_00b2f494[self->Value18] = self->Value04;
        r->edx = self->Value18;
        uint32_t sel = item->field_04;
        r->eax = sel - 1;
        uint32_t out = 0;
        switch (sel) {
        case 1:
        case 4:
        case 6: {
            uint32_t b1[1] = { self->Value50 };
            r->ecx = U32(DAT_00b471c4);
            gp4::call_regs_stdcall(0x005bcd00, *r, b1);
            Vcall_005d09b0(*r, r->eax, 0x44, U32(&out), 0, 0, 0, 1);
            r->eax = out;
            Vcall_005d09b0(*r, el, 0x18, out, 1, 0, 0, 3);
            break;
        }
        case 2: {
            uint32_t b1[1] = { self->Value50 };
            r->ecx = U32(DAT_00b471c4);
            gp4::call_regs_stdcall(0x005bcd00, *r, b1);
            Vcall_005d09b0(*r, r->eax, 0x40, U32(&out), 0, 0, 0, 1);
            r->eax = out;
            Vcall_005d09b0(*r, el, 0x14, out, 1, 0, 0, 3);
            break;
        }
        case 5: {
            uint32_t b1[1] = { self->Value50 };
            r->ecx = U32(DAT_00b471c4);
            gp4::call_regs_stdcall(0x005bcd00, *r, b1);
            Vcall_005d09b0(*r, r->eax, 0x3c, U32(&out), 0, 0, 0, 1);
            r->eax = out;
            Vcall_005d09b0(*r, el, 0x10, out, 1, 0, 0, 3);
            break;
        }
        case 3: {
            uint32_t b1[1] = { self->Value50 };
            r->ecx = U32(DAT_00b471c4);
            gp4::call_regs_stdcall(0x005bcd00, *r, b1);
            uint32_t el3 = r->eax;
            if (*reinterpret_cast<int32_t*>(el3 + 4) == 3) {
                uint32_t b2[1] = { self->Value50 };
                r->edx = self->Value50;
                r->ecx = U32(DAT_00b471c4);
                gp4::call_regs_stdcall(0x005bcd00, *r, b2);
                r->ecx = r->eax;
                gp4::call_regs(0x005cb4c0, *r);
                r->ecx = el;
                uint32_t a[2] = { r->eax, 1 };
                gp4::call_regs_stdcall(0x005cb550, *r, a);
            } else {
                r->ecx = el3;
                gp4::call_regs(0x005cbb50, *r);
                r->ecx = el;
                uint32_t a[2] = { r->eax, 1 };
                gp4::call_regs_stdcall(0x005cb4d0, *r, a);
            }
            break;
        }
        }
        r->ecx = U32(DAT_00b348f8);
        uint32_t a3[2] = { self->Value18, 0 };
        gp4::call_regs_stdcall(0x005bb130, *r, a3);
        break;
    }
    case 0x15:
        r->ecx = U32(DAT_00b47644);
        gp4::call_regs(0x005b6e80, *r);
        break;
    case 0x18:
        r->ecx = U32(DAT_00b47644);
        gp4::call_regs(0x005b6eb0, *r);
        break;
    case 0x19:
        r->ecx = g_apGuiControlById[local38];
        r->edx = GP4_FIELD(uint32_t, GP4_FIELD(uint32_t, r->ecx, 0x11c), 0x68);
        r->eax = g_apGuiScreenById[r->edx];
        if (r->eax != 0) {
            uint32_t a[2] = { r->eax, 0 };
            gp4::call_regs_stdcall(0x005d8870, *r, a);
        }
        break;
    case 0x1a:
        r->ecx = g_apGuiControlById[local38];
        r->edx = GP4_FIELD(uint32_t, r->ecx, 0x11c);
        r->eax = g_apGuiScreenById[GP4_FIELD(uint32_t, r->edx, 0x64)];
        if (r->eax != 0) {
            uint32_t a[2] = { r->eax, 0 };
            gp4::call_regs_stdcall(0x005d8870, *r, a);
        }
        break;
    case 0x1b: {
        uint32_t a[5] = { 1, 0, 0, 0, 0 };
        r->ecx = U32(DAT_00b2ea18);
        gp4::call_regs_stdcall(0x005b7bf0, *r, a);
        break;
    }
    case 0x1c:
        DAT_00b47649 = 1;
        r->eax = kindm1;
        break;
    case 0x1d: {
        uint32_t a1[1] = { self->Value18 };
        r->ecx = U32(DAT_00b471c4);
        r->edx = self->Value18;
        gp4::call_regs_stdcall(0x005bcd00, *r, a1);
        r->ecx = r->eax;
        gp4::call_regs(0x005cbb50, *r);
        uint32_t id = r->eax;
        uint32_t a2[1] = { id };
        r->ecx = U32(DAT_00b36ac0);
        gp4::call_regs_stdcall(0x005b8f60, *r, a2);
        uint32_t strp = r->eax;
        char buf[40];
        int i = 0;
        r->ecx = U32(DAT_00b36ac0);
        gp4::call_regs_stdcall(0x005b90c0, *r, a2);
        if (static_cast<int32_t>(r->eax) > 0) {
            do {
                buf[i] = *reinterpret_cast<const char*>(strp);
                strp += 2;
                i++;
                r->ecx = U32(DAT_00b36ac0);
                gp4::call_regs_stdcall(0x005b90c0, *r, a2);
            } while (i < static_cast<int32_t>(r->eax));
        }
        buf[i] = 0;
        uint32_t a3[1] = { U32(buf) };
        r->ecx = U32(DAT_00b47644);
        gp4::call_regs_stdcall(0x005b64b0, *r, a3);
        r->ecx = U32(DAT_00b47644);
        gp4::call_regs(0x005b6e70, *r);
        break;
    }
    case 0x1e: {
        uint32_t a[1] = { 1 };
        r->ecx = U32(DAT_00b36ab0);
        gp4::call_regs_stdcall(0x005bbaf0, *r, a);
        if ((r->eax & 0xff) == 0) {
            break;
        }
        r->ecx = U32(DAT_00b36ab0);
        gp4::call_regs(0x005ae9a0, *r);
        r->ecx = U32(DAT_00b471c4);
        gp4::call_regs(0x005bcf00, *r);
        r->ecx = U32(DAT_00b36ab0);
        gp4::call_regs(0x005bbb90, *r);
        break;
    }
    case 0x1f: {
        uint32_t a[1] = { 0 };
        r->ecx = U32(DAT_00b36ab0);
        gp4::call_regs_stdcall(0x005bbaf0, *r, a);
        if ((r->eax & 0xff) == 0) {
            break;
        }
        r->ecx = U32(DAT_00b36ab0);
        gp4::call_regs(0x005ae990, *r);
        r->ecx = U32(DAT_00b471c4);
        gp4::call_regs(0x005bcfc0, *r);
        r->ecx = U32(DAT_00b36ab0);
        gp4::call_regs(0x005bbb90, *r);
        break;
    }
    case 0x20: {
        uint32_t v = self->Value18;
        r->eax = v - 3;
        if (v == 3) {
            r->ecx = (r->ecx & 0xffff0000u) | (v & 0xffffu);
            uint32_t a[5] = { 3, r->ecx, U32(&self->Block58), 0, 0 };
            gp4::call_regs_cdecl(0x005b4500, *r, a);
            r->ecx = U32(DAT_00b30498);
            gp4::call_regs(0x005bc220, *r);
            r->edx = (r->edx & 0xffff0000u) | (v & 0xffffu);
            uint32_t c[5] = { 8, r->edx, r->eax, 0, 0 };
            gp4::call_regs_cdecl(0x005b4500, *r, c);
        } else if (v == 0xb) {
            r->ecx = U32(DAT_00b30498);
            gp4::call_regs(0x005bc280, *r);
        } else if (v == 0xd) {
            r->ecx = U32(DAT_00b30498);
            uint32_t a[3] = { self->Value5c, 0, 1 };
            r->edx = self->Value5c;
            gp4::call_regs_stdcall(0x005bc080, *r, a);
        } else {
            r->eax = v - 0xd;
        }
        break;
    }
    case 0x21:
        r->eax = local38;
        if (local38 != 0) {
            uint32_t a[2] = { self->Value34, 0 };
            r->ecx = g_apGuiControlById[local38];
            r->edx = self->Value34;
            gp4::call_regs_stdcall(0x005d26a0, *r, a);
        }
        break;
    case 0x22: {
        uint32_t obj = *reinterpret_cast<uint32_t*>(U32(DAT_00b47644) + 0x26c8);
        r->eax = obj;
        if (obj != 0) {
            uint32_t gid = *reinterpret_cast<uint32_t*>(obj + 0x54);
            uint32_t f5c = *reinterpret_cast<uint32_t*>(obj + 0x5c);
            r->eax = f5c;
            if (gid != 0) {
                Class_005fa6b0* ctrl =
                    reinterpret_cast<Class_005fa6b0*>(g_apGuiControlById[gid]);
                r->ecx = U32(ctrl);
                if (ctrl->field_30 == 3) {
                    if (f5c != 0xffffffffu) {
                        uint32_t a[2] = { 0, f5c };
                        gp4::call_regs_stdcall(0x005bfe00, *r, a);
                    }
                } else {
                    Vcall_005d09b0(*r, U32(ctrl), 0x4c, 0, 0, 0, 0, 1);
                    if ((r->eax & 0xff) == 0) {
                        r->ecx = U32(ctrl);
                        r->eax = GP4_FIELD(uint32_t, r->ecx, 0);
                        gp4_call_regs_stdcall1(GP4_FIELD(uint32_t, r->eax, 0x68), r, 0);
                    }
                    uint32_t b[5] = { 2, gid, 0, 0, 0 };
                    r->ecx = U32(DAT_00b2ea18);
                    gp4::call_regs_stdcall(0x005b7bf0, *r, b);
                }
            }
        }
        break;
    }
    case 0x23:
        r->eax = kindm1;
        r->ecx = DAT_00b4763c;
        if (r->ecx != 0) {
            gp4::call_regs(0x005c25f0, *r);
        }
        break;
    case 0x24:
        r->eax = kindm1;
        r->ecx = DAT_00b4763c;
        if (r->ecx != 0) {
            gp4::call_regs(0x005c25e0, *r);
        }
        break;
    case 0x25: {
        uint32_t a[1] = { self->Value18 };
        if (DAT_00b4762c == 0) {
            r->ecx = *reinterpret_cast<uint32_t*>(U32(DAT_00b47644) + 0x26c8);
        } else {
            r->edx = U32(DAT_00b47644);
            r->ecx = *reinterpret_cast<uint32_t*>(U32(DAT_00b47644) + 0x26cc);
        }
        gp4::call_regs_stdcall(0x005c2060, *r, a);
        flag = 1;
        break;
    }
    default:
        r->eax = kindm1;
        break;
    }
    r->eax = self->Value1c;
    if (self->Value1c != 0) {
        r->eax = local38;
        self->Result00 = local38;
    }
    r->eax = (r->eax & 0xffffff00u) | flag;
}
GP4_IMPL(0x005d09b0, FUN_005d09b0, "regs(ecx:ptr[0x100]:{4:i32[0..0xf], 0x10:i32{=1,2,3,4,5,7,8,9,10,10,11,11,11,11,11,11,11,13,13,13,13,13,13,13,13,13,13,13,13,14,14,14,14,14,14,14,15,15,15,15,20,20,20,20,20,20,20,20,21,16,24,25,26,27,28,30,30,30,31,31,31,32,32,32,32,33,33,34,34,34,34,34,35,36,37,37}, 0x14:i32{=0,1,2}, 0x18:u32{=1,2,2,3,3,11,3,11,13,4,4,5,6,6,7,8,9,10,0xb,12,13,13}, 0x1c:u32{=0,1}, 0x20:u32{=0,1,2}, 0x24:f32, 0x28:i32, 0x2c:u32{=1,2,3,5,5,8}, 0x30:i32, 0x34:ptr[0x10]:{0:u32{=0x656e6f4e}, 4*3/4:u32{=0}}, 0x38:u32{=0,1,2,3,4,5,6,7,9}, 0x3c:i32{=0,1,-1,2,4,-4,100,-2000,2000}, 0x40:i32{=0,1,2,3,4,5,6,7}, 0x44:i32, 0x48:u8, 0x50:u32{=1,2,3,4,5,6,7,8,9,10,11,12,0x38}, 0x54:u8{=0,0,0,0,0,0,0,1}, 0x5c:i32, 0xf0:u32{=0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}}, arg0:i32, arg1:i32) -> (eax, edx); pop=8; cases=400; wall=2400; corr={ecx+0x10:const_if_zero[ecx+0xf0,29], ecx+0x18:const_if_zero[ecx+0xf0,4], ecx+0x54:const_if_zero[ecx+0xf0,0,1], ecx+0x18:const_if_nonzero[ecx+0x54,7,1]}; globals=fuzz:i32+layout=d3ddev_00b2e808; comfail=off; files={MenuData.sav!:buf[0x40]:{0*16/4:u32{=0}}, *!:buf[0x2e]:{0:u16, 2:u16{=0x30}, 4:u16{=0x31}, 6:u16{=0x20}, 8*5/2:u16{=0x41,0x62}, 0x12:u16{=0x0d}, 0x14:u16{=0x0a}, 0x16:u16{=0x41}, 0x18:u16{=0x15}, 0x1a*2/2:u16{=0x41}, 0x1e:u16{=0x31,0x32,0x33}, 0x20:u16{=0x20,0x35}, 0x22:u16{=0x20}, 0x24*4/2:u16{=0x41}, 0x2c:u16{=0x15}}}; gfields={0x00b2e594:u32{=0x1a,0x15}, 0x00b2e810:ptr[0x20]:{4:ptr[0x48]:{0x04:ptr[0x08]:{0x04:ptr[0x44]:layout=vec_00450b20}, 0x2c:ptr[0x40]:{0*16/4:u32{=0,1}}, 0x38:u32{=0xffffffff,0,1,2,3}, 0x44:u32{=1,2,3,4}}}, 0x00b2e7c0:ptr[0x300]+0x80:{0x58:u8{=9,0x20}, 0x5c:i32[2..8], 0x60:i32[2..8], 0x68:ptr[0x80]:f32[-4..4], 0x7c:u8{=1}, 0x84:u8{=9,0x20}, 0x88:i32[2..8], 0x8c:i32[2..8], 0x94:ptr[0x80]:f32[-4..4], 0xa8:u8{=1}, 0xb0:u8{=9,0x20}, 0xb4:i32[2..8], 0xb8:i32[2..8], 0xc0:ptr[0x80]:f32[-4..4], 0xd4:u8{=1}, 0xdc:u8{=9,0x20}, 0xe0:i32[2..8], 0xe4:i32[2..8], 0xec:ptr[0x80]:f32[-4..4], 0x100:u8{=1}, 0x108:u8{=9,0x20}, 0x10c:i32[2..8], 0x110:i32[2..8], 0x118:ptr[0x80]:f32[-4..4], 0x12c:u8{=1}, 0x134:u8{=9,0x20}, 0x138:i32[2..8], 0x13c:i32[2..8], 0x144:ptr[0x80]:f32[-4..4], 0x158:u8{=1}}, 0x009ed5b8:i32[64..4096], 0x009ed5bc:i32[64..4096], 0x00b2ea1c:u32{=0}, 0x00b471c0:ptr[0x10]:{0:u8{=0x61}, 1:u8{=0}}, 0x00b3d52c*16/4:ptr[0x2000]:{0x124:ptr[0x200]:bytes, 0x2bc:ptr[0x40]:bytes, 0x2c0:ptr[0x40]:bytes, 0x39c:ptr[0x40]:bytes, 0x3a0:ptr[0x40]:bytes, 0x1f44:i32[0..5], 0x1f4c:i32[0..5], 0x1f50:i32{=1,2,3,4,5,0x38}, 0:u32{=0x005fa138}, 0x2c:i32{=0,1,2}, 0x30:i32{=0,3,4}, 0x3c:i32{=0,1}, 0x40:i32{=0,1}, 0x44:i32{=0,1}, 0x4c:i32{=0,1,5,6}, 0x84:i32, 0x88:i32, 0xfc:i32{=0,1,2}, 0xe8:i32{=0,1}, 0x170:u32{=0}, 0x174:u32{=0}, 0x5cc:u32{=0}, 0x11c:ptr[0x80]:{0x64:u32{=0,1,2,3}, 0x68:u32{=0,1,2,3}, 0x1c:i32{=0,1,2}, 0x20:i32{=0,1,2}}, 0x28c:u32{=0}, 0x290:u32{=0}, 0x3ac:u32{=0}, 0x3b0:u32{=0}, 0x3cc:u8{=1}, 0x388:u32{=0}, 0x38c:u32{=0}, 0x25c:u32{=0}, 0x260:u32{=0}, 0x8c:f32{=1.0,2.0,100.0,-3.0}, 0x90:f32{=1.0,2.0,100.0,-3.0}, 0x168:nptr[16]:com=IDirect3DVertexBuffer8, 0x178:i32{=0,1,2}, 0x17c:i32{=0,1,2}, 0x180:u32{0,0xff000000,0xffffffff}, 0x184:nptr[0x10]:f32, 0x188:f32{=0.25,0.5,1.0}, 0x18c:f32{=0.25,0.5,1.0}, 0x190:u32{=0,64,128,512}, 0x1a8:i32{=0,1,2,3}, 0x1bc:f32{=0.0,1.0,3.0,-7.0}, 0x1c0:f32{=0.0,1.0,3.0,-7.0}, 0x1c8:ptr[16]:com=IDirect3DVertexBuffer8, 0x1d4:i32{=0,1,2,3}, 0x1e8:f32{=0.0,1.0,3.0,-7.0}, 0x1ec:f32{=0.0,1.0,3.0,-7.0}, 0x1f4:ptr[16]:com=IDirect3DVertexBuffer8, 0x200:i32{=0,1,2,3}, 0x214:f32{=0.0,1.0,3.0,-7.0}, 0x218:f32{=0.0,1.0,3.0,-7.0}, 0x220:ptr[16]:com=IDirect3DVertexBuffer8, 0x22c:i32{=0,1,2,3}, 0x240:f32{=0.0,1.0,3.0,-7.0}, 0x244:f32{=0.0,1.0,3.0,-7.0}, 0x24c:ptr[16]:com=IDirect3DVertexBuffer8, 0x2ac:f32{=0.25,0.5,1.0,2.0}, 0x2b0:f32{=0.25,0.5,1.0,2.0}, 0x2b4:f32{=0.25,0.5,1.0,2.0}, 0x2b8:f32{=0.25,0.5,1.0,2.0}, 0x2c4:f32{=0.25,0.5,1.0,2.0}, 0x2c8:f32{=0.25,0.5,1.0,2.0}, 0x2cc:f32{=0.25,0.5,1.0,2.0}, 0x2d0:f32{=0.25,0.5,1.0,2.0}, 0x2d4:f32{=0.25,0.5,1.0,2.0}, 0x2d8:f32{=0.25,0.5,1.0,2.0}, 0x2dc:f32{=0.25,0.5,1.0,2.0}, 0x2e0:f32{=0.25,0.5,1.0,2.0}, 0x3c4:i32{=0,1,2}, 0x2e4*46/4:u32{=0}}, 0x00b35afc*3/4:ptr[0x54]:{0x14:u32{=0}, 0x48:i32[0..13], 0x18:u32{=0}, 0x20:i32{=0,1,2}, 0x28:i32{=0,1,2}, 0x2c:i32{=0,1,2}, 0x10:i32{=0,1}, 0x1c:nptr[0x600]:{0:u32{=0x005fa138}, 0x2c:i32{=0,1}, 0x30:i32{=0,3,4}, 0x4c:i32{=0,1,5,6}}, 0x4c:i32{=0,1,2}, 0x50:i32{=0,1,2}}, 0x00b35b08*2/4:u32{=0}, 0x00b471c4:ptr[0x100]:{0x10*3/4:ptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=3}, 8:i32[1..0x38], 0x18:i32[0..8], 0x1c:i32[0..8], 0x20:i32[-1..4], 0x24:ptr[0x40]:bytes}, 0x1c*2/4:ptr[0x40]:{0:u32{=0x005fa3e8}, 4:u32{=1}, 8:i32[1..0x38], 0x20:i32[-1..4], 0x24:i32[0..7], 0x28:ptr[0x20]:{0*8/4:u32{=0,1,2,3}}}, 0x24*2/4:ptr[0x40]:{0:u32{=0x005fa4d0}, 4:u32{=2}, 8:i32[1..0x38], 0x20:i32[-1..4], 0x24:i32[0..7], 0x28:ptr[0x20]:{0*8/4:u32{=0,1,2,3}}}, 0x2c*2/4:ptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=4}, 8:i32[1..0x38], 0x20:i32[-1..4], 0x24:i32[0..7], 0x28:ptr[0x20]:{0*8/4:u32{=0,1,2,3}}}, 0x34*2/4:ptr[0x40]:{0:u32{=0x005fa62c}, 4:u32{=5}, 8:i32[1..0x38], 0x20:i32[-1..4], 0x24:i32[0..7], 0x28:ptr[0x20]:{0*8/4:u32{=0,1,2,3}}}, 0x3c*2/4:ptr[0x40]:{0:u32{=0x005fa45c}, 4:u32{=6}, 8:i32[1..0x38], 0x20:i32[-1..4], 0x24:i32[0..7], 0x28:ptr[0x20]:{0*8/4:u32{=0,1,2,3}}}, 0x44*44/4:ptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=4}, 8:i32[1..0x38], 0x20:i32[-1..4], 0x24:i32[0..7], 0x28:ptr[0x20]:{0*8/4:u32{=0,1,2,3}}}}, 0x00b47644:ptr[0x2700]:{0x660:ptr[0x40]:{0:u32{=0x41}}, 0x648:u8{=0}, 8:nptr[0x100]:{0x18:nptr[0x20]:{0:ptr[0x40]:{0x1c:u32{=0x005ceea0}}, 0xc:nptr[0x20]:{0:ptr[0x40]:{0x1c:u32{=0x005ceea0}}, 0xc:u32{=0}}}, 0x20:u32}, 0x26c5:u8{=0,1}, 0x26c8:ptr[0x100]:{0x18:u32{=0}, 0x1c:u32{=0}, 0x54:u32{=0,1,2,3,0xb,0xd}, 0x5c:i32{=-1,0,1,2}}, 0x26cc:ptr[0x100]:{0x18:u32{=0}, 0x1c:u32{=0}}}, 0x00b4763c:nptr[0x100]:{0*4/4:nptr[16]:com=IDirect3DVertexBuffer8, 0x8:f32{=-1.0,0.5,1.0,10.0}, 0xc:f32{=-1.0,0.5,1.0,10.0}, 0x10:i32{=0,1}, 0x14:i32{=0,1,2,3}, 0x18:u32{=0,0xff000000,0xffffffff}, 0x1c:u32{=0}, 0x20:f32{=0.25,0.5,1.0}, 0x24:f32{=0.25,0.5,1.0}, 0x28:i32{=0,64,128,512}}, 0x00b4762c:u8{=0,1}, 0x00b36aa0:ptr[0x40]:{4:nptr[0x40]:bytes}, 0x00b36ab0:ptr[0x100]:{4:u32{=0,1,2,3,4,5,6,7,8}}, 0x00b36ac0:ptr[0x4100]:{0x4c*4/4:ptr[0x100]:{8:i32[0..8], 0:ptr[0x100]:{0x16:u16{=0x62,0}, 0x18:u16{=0}, 0:u16{=0x61}, 2:u16{=0x56}, 4:u16{=0x41}, 6:u16{=0x52}, 8:u16{=0x49}, 0xa:u16{=0x41}, 0xc:u16{=0x42}, 0xe:u16{=0x4c}, 0x10:u16{=0x45}, 0x12:u16{=0x3e}, 0x14:u16{=0x61}}}}, 0x00b36aa4:nptr[0x40]:{8:nptr[0x10]:{0:i32{=0,1,2}}, 0xc:nptr[0x40]:{0:i32{=0,1,2}}}, 0x00b348f8:ptr[0x100]:bytes, 0x00b2ea18:ptr[0x40]:bytes, 0x00b30498:ptr[0x100]:{0:f32, 4:f32, 0x10:f32, 0x14:f32, 0x20:i32{=0,10000}, 0x28:u8{=0,1}, 0x30:i32{=0,1,2,3}}, 0x00b308e0*4/4:nptr[0x20]:{0xc:i32[0..4]}, 0x009ed5b4:u32{=0,2,4}, 0x00b47670*8/4:u32{=0,1}, 0x00b4716c*6/4:i32{=0,1,2,3}, 0x00b3d314*6/4:i32{=0,1}, 0x00b36b0c*8/4:ptr[0x100]:{8:i32[0..8], 0:ptr[0x100]:{0x16:u16{=0x62,0}, 0x18:u16{=0}, 0:u16{=0x61}, 2:u16{=0x56}, 4:u16{=0x41}, 6:u16{=0x52}, 8:u16{=0x49}, 0xa:u16{=0x41}, 0xc:u16{=0x42}, 0xe:u16{=0x4c}, 0x10:u16{=0x45}, 0x12:u16{=0x3e}, 0x14:u16{=0x61}}}, 0x00b3ab10:i32[0..40], 0x00b2dce8:nptr[0x40]:{0:u32{=0}}, 0x00b2dce4:nptr[0x40]:{0:u32{=0}}}")
