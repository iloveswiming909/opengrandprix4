#include <gp4/gp4.h>

#define DAT_009ed5b4 GP4_GLOBAL(uint32_t, 0x009ed5b4)

#pragma pack(push, 1)
struct Gadget {
    uint32_t* vtbl;
    uint8_t Unknown04[0x2c];
    int32_t Type30;
    uint8_t Unknown34[4];
    int32_t Enabled38;
    uint8_t Unknown3c[0x10];
    int32_t State4c;
    uint32_t Flags50;
};
struct GadgetHolder {
    uint8_t Unknown00[9];
    uint8_t Flag09;
    uint8_t Unknown0a[0xa];
    Gadget* Previous14;
    uint8_t Unknown18[4];
    Gadget* Current1c;
};
#pragma pack(pop)

// Call a gadget's virtual slot (byte offset into the vtable) with live registers; the slot pops its arguments.
// The callers of the holder method read eax and edx, so the registers each slot leaves are kept.
static void CallSlot(gp4::Regs& c, Gadget* g, uint32_t slotOffset, bool loadEdx, uint32_t a, uint32_t b, uint32_t d, uint32_t e) {
    c.ecx = (uint32_t)(uintptr_t)g;
    if (loadEdx) c.edx = (uint32_t)(uintptr_t)g->vtbl;
    const uint32_t args[4] = {a, b, d, e};
    uint32_t fn = *(uint32_t*)((uint8_t*)g->vtbl + slotOffset);
    if (slotOffset == 0x60) {
        gp4::call_regs_stdcall(fn, c, args);
    } else {
        const uint32_t two[2] = {a, b};
        gp4::call_regs_stdcall(fn, c, two);
    }
}

// Makes `gadget` the holder's current gadget when it is enabled, not masked by the global flag bits, accepts the
// event (slot 0x54) and its state is not 0, 1, 10 or 11. The old current gadget gets slot 0x60(6) first; the new one
// gets slot 0x60(5) unless it declines slot 0x48 and is already current. Returns al = 1 when the gadget was taken.
// FUNCTION: GP4 0x005c1f20
void __cdecl GadgetHolder_TrySelect(gp4::Regs* r, Gadget* gadget, uint32_t a, uint32_t b) {
    GadgetHolder* self = (GadgetHolder*)r->ecx;
    uint32_t result = 0;
    uint32_t eax = (uint32_t)gadget->Enabled38;
    gp4::Regs c = {};
    c.edx = r->edx;
    if (gadget->Enabled38 != 0) {
        eax = DAT_009ed5b4;
        if ((DAT_009ed5b4 & gadget->Flags50) == 0) {
            CallSlot(c, gadget, 0x54, true, a, b, 0, 0);
            eax = c.eax;
            if ((uint8_t)c.eax != 0) {
                eax = (uint32_t)gadget->State4c;
                int st = gadget->State4c;
                if (st != 0 && st != 1 && st != 10 && st != 11) {
                    Gadget* cur = self->Current1c;
                    result = 1;
                    if (cur != nullptr && cur != gadget) {
                        self->Flag09 = 0;
                        eax = (uint32_t)cur->Type30;
                        if (cur->Type30 == 3) {
                            c.ecx = (uint32_t)(uintptr_t)cur;
                            gp4::call_regs(0x005bfba0, c);
                            eax = c.eax;
                        }
                        CallSlot(c, self->Current1c, 0x60, true, 6, 0, 0, 0);
                        eax = c.eax;
                    }
                    CallSlot(c, gadget, 0x48, false, a, b, 0, 0);
                    eax = c.eax;
                    if ((uint8_t)c.eax == 0 && self->Current1c != gadget) {
                        CallSlot(c, gadget, 0x60, gadget->Type30 == 4, 5, 0, 0, 0);
                        eax = c.eax;
                        if (gadget->Type30 == 4) {
                            self->Previous14 = gadget;
                            self->Current1c = gadget;
                            r->eax = (eax & 0xffffff00u) | 1;
                            r->edx = c.edx;
                            return;
                        }
                    }
                    self->Previous14 = gadget;
                    self->Current1c = gadget;
                }
            }
        }
        r->edx = c.edx;
    } else {
        r->edx = c.edx;
    }
    r->eax = (eax & 0xffffff00u) | result;
}
GP4_IMPL(0x005c1f20, GadgetHolder_TrySelect, "regs(ecx:ptr[0x40]:{0x1c:nptr[0x200]:layout=gadget_005ce930}, edx:u32, arg0:ptr[0x200]:{0*4/4:u32{=0x5fa138}, 0x30:u32{=0,3,4}, 0x38:u32{=0,1}, 0x4c:u32{=0,1,5,6,10,11}, 0x50:u32{=0,1}, 0x84:f32[-4..4], 0x88:f32[-4..4], 0x8c:f32[0..4], 0x90:f32[0..4]}, arg1:f32[-4..4], arg2:f32[-4..4]) -> (eax, edx); pop=12; gfields={0x009ed5b4:u32{=0,1}}")
