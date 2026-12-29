#include <gp4/gp4.h>
#include <gp4/types/Class_005fa374.h>

#pragma pack(push, 1)
struct Unknown_005d13e0 {
    uint8_t Unknown00[0x60];
    int32_t State60;      // comparison selector 1..5
    int32_t ValueId64;    // control id compared
    int32_t IntValue68;   // reference value for kind-1/4 controls
    int32_t IntValue6c;   // reference value for kind-2 controls
    uint8_t ByteValue70;  // reference value for kind-5 controls
    uint8_t Unknown71[3];
    int32_t SourceId74;   // optional control id supplying the reference value (0 = none)
};
#pragma pack(pop)

#define DAT_00b471c4 GP4_GLOBAL(void*, 0x00b471c4)

typedef void(__fastcall* GetSlot_005d13e0)(Class_005fa374* self, void* edx, void* out);

static Class_005fa374* Control_005d13e0(int32_t id) {
    return gp4::thiscall_<0x005bcd00, Class_005fa374*>(DAT_00b471c4, id);
}

static void Get_005d13e0(Class_005fa374* ctl, int slotOffset, void* out) {
    GetSlot_005d13e0 fn = *(const GetSlot_005d13e0*)((const uint8_t*)ctl->vtable + slotOffset);
    fn(ctl, 0, out);
}

// Calls test slot `slotOffset` of the control (ecx = control, edx = its vtable, as the original
// loads them); the slot's eax is the result and its edx goes back to the caller.
static uint32_t Test_005d13e0(gp4::Regs* r, Class_005fa374* ctl, int slotOffset, uint32_t value) {
    gp4::Regs c = *r;
    c.ecx = (uint32_t)ctl;
    c.edx = (uint32_t)ctl->vtable;
    c.eax = (uint32_t)ctl;
    const uint32_t args[1] = {value};
    gp4::call_regs_stdcall(*(const uint32_t*)((const uint8_t*)ctl->vtable + slotOffset), c, args);
    r->edx = c.edx;
    return c.eax;
}

static uint32_t Compare_005d13e0(Unknown_005d13e0* self, gp4::Regs* r) {
    int32_t intValue = 0;
    int32_t intValue2 = 0;
    uint8_t byteValue = 0;
    int kind;
    switch (self->State60) {
    case 1:
        kind = (int)Control_005d13e0(self->ValueId64)->field_04;
        switch (kind) {
        case 1:
        case 4:
            if (self->SourceId74 == 0)
                return Test_005d13e0(r, Control_005d13e0(self->ValueId64), 0x50, self->IntValue68);
            goto src_int;
        case 2:
            if (self->SourceId74 == 0)
                return Test_005d13e0(r, Control_005d13e0(self->ValueId64), 0x4c, self->IntValue6c);
            goto src_int2;
        case 5:
            if (self->SourceId74 == 0)
                return Test_005d13e0(r, Control_005d13e0(self->ValueId64), 0x48,
                                     ((uint32_t)DAT_00b471c4 & 0xffffff00u) | self->ByteValue70);
            Get_005d13e0(Control_005d13e0(self->SourceId74), 0x3c, &byteValue);
            return Test_005d13e0(r, Control_005d13e0(self->ValueId64), 0x48, byteValue);
        }
        // no test for this kind: al = 0 over the switch index
        return (uint32_t)(kind - 1) & 0xffffff00u;
    case 2:
        r->edx = static_cast<uint32_t>(self->ValueId64);     // left for the caller when no test follows
        kind = (int)Control_005d13e0(self->ValueId64)->field_04;
        if (kind == 1) {
            if (self->SourceId74 == 0)
                return Test_005d13e0(r, Control_005d13e0(self->ValueId64), 0x58, self->IntValue68);
            goto src_int;
        }
        if (kind == 2) {
            if (self->SourceId74 == 0)
                return Test_005d13e0(r, Control_005d13e0(self->ValueId64), 0x54, self->IntValue6c);
            goto src_int2;
        }
        break;
    case 3:
        r->edx = static_cast<uint32_t>(self->ValueId64);     // left for the caller when no test follows
        kind = (int)Control_005d13e0(self->ValueId64)->field_04;
        if (kind == 1) {
            if (self->SourceId74 == 0)
                return Test_005d13e0(r, Control_005d13e0(self->ValueId64), 0x60, self->IntValue68);
            goto src_int;
        }
        if (kind == 2) {
            if (self->SourceId74 == 0)
                return Test_005d13e0(r, Control_005d13e0(self->ValueId64), 0x5c, self->IntValue6c);
            goto src_int2;
        }
        break;
    case 4:
        r->edx = static_cast<uint32_t>(self->ValueId64);     // left for the caller when no test follows
        kind = (int)Control_005d13e0(self->ValueId64)->field_04;
        if (kind == 1) {
            if (self->SourceId74 == 0)
                return Test_005d13e0(r, Control_005d13e0(self->ValueId64), 0x68, self->IntValue68);
            Get_005d13e0(Control_005d13e0(self->SourceId74), 0x44, &intValue);
            return Test_005d13e0(r, Control_005d13e0(self->ValueId64), 0x68, intValue);
        }
        if (kind == 2) {
            if (self->SourceId74 == 0)
                return Test_005d13e0(r, Control_005d13e0(self->ValueId64), 0x64, self->IntValue6c);
            Get_005d13e0(Control_005d13e0(self->SourceId74), 0x40, &intValue2);
            return Test_005d13e0(r, Control_005d13e0(self->ValueId64), 0x64, intValue2);
        }
        break;
    case 5:
        r->edx = static_cast<uint32_t>(self->ValueId64);     // left for the caller when no test follows
        kind = (int)Control_005d13e0(self->ValueId64)->field_04;
        if (kind == 1) {
            if (self->SourceId74 == 0)
                return Test_005d13e0(r, Control_005d13e0(self->ValueId64), 0x70, self->IntValue68);
            Get_005d13e0(Control_005d13e0(self->SourceId74), 0x44, &intValue);
            return Test_005d13e0(r, Control_005d13e0(self->ValueId64), 0x70, intValue);
        }
        if (kind == 2) {
            if (self->SourceId74 == 0)
                return Test_005d13e0(r, Control_005d13e0(self->ValueId64), 0x6c, self->IntValue6c);
            Get_005d13e0(Control_005d13e0(self->SourceId74), 0x40, &intValue2);
            return Test_005d13e0(r, Control_005d13e0(self->ValueId64), 0x6c, intValue2);
        }
        break;
    default:
        return (uint32_t)(self->State60 - 1) & 0xffffff00u;
    }
    // kinds other than 1 and 2: al = 0 over the kind minus 2
    return (uint32_t)(kind - 2) & 0xffffff00u;

src_int:
    // States 1-3 with a source control share the equality test (slot +0x50).
    Get_005d13e0(Control_005d13e0(self->SourceId74), 0x44, &intValue);
    return Test_005d13e0(r, Control_005d13e0(self->ValueId64), 0x50, intValue);
src_int2:
    // States 1-3 with a source control share the equality test (slot +0x4c).
    Get_005d13e0(Control_005d13e0(self->SourceId74), 0x40, &intValue2);
    return Test_005d13e0(r, Control_005d13e0(self->ValueId64), 0x4c, intValue2);
}

// Compares the value of control ValueId64 against a reference (a stored value, or the value of
// control SourceId74) with the test slot selected by State60 and the control's kind (+4).
// Returns the slot's result in al (false paths: al = 0); edx is the test slot's (entry edx on the
// false paths).
// FUNCTION: GP4 0x005d13e0
void __cdecl FUN_005d13e0(gp4::Regs* r) {
    r->eax = Compare_005d13e0(reinterpret_cast<Unknown_005d13e0*>(r->ecx), r);
}
GP4_IMPL(0x005d13e0, FUN_005d13e0, "regs(ecx:ptr[0x80]:{0x60:u32{=0,1,2,3,4,5,6}, 0x64:i32{=1,2}, 0x68:i32{=0,1,-1,2}, 0x6c:i32{=0,1,-1,2}, 0x70:u8{=0,1,2}, 0x74:i32{=0,0,1,2}}, edx:u32) -> (eax, edx); gfields={0x00b471c4:ptr[0x40]:{0x14:ptr[0x40]:{0:u32{=0x005fa374,0x005fa3e8,0x005fa45c,0x005fa4d0,0x005fa544,0x005fa5b8,0x005fa62c}, 4:u32{=1,2,4,5,1,2,3,0,6}, 0x18:i32{=0,1,-1,2}, 0x20:i32{=0,1,-1,2}, 0x24:i32{=0,1,-1,2}}, 0x18:ptr[0x40]:{0:u32{=0x005fa374,0x005fa3e8,0x005fa45c,0x005fa4d0,0x005fa544,0x005fa5b8,0x005fa62c}, 4:u32{=1,2,4,5,1,2,3,0,6}, 0x18:i32{=0,1,-1,2}, 0x20:i32{=0,1,-1,2}, 0x24:i32{=0,1,-1,2}}}}")
