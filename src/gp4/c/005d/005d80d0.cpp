#include <gp4/gp4.h>
#include <gp4/types/Class_005fa9d4.h>

// Per-slot tables and the objects the callees run on, all indexed or invoked by field_738.
#define DAT_00b2ea18 GP4_ARRAY(uint8_t, 0x00b2ea18)   // object FUN_005b7bf0 is invoked on (ecx, unused by it)
#define DAT_00b2f494 GP4_ARRAY(uint32_t, 0x00b2f494)  // per-slot dword table
#define DAT_00b304d4 GP4_ARRAY(uint8_t, 0x00b304d4)   // per-slot flag byte table (read back by FUN_005bb130)
#define DAT_00b348f8 GP4_ARRAY(uint8_t, 0x00b348f8)   // node-list object FUN_005bb130 runs on
#define DAT_00b36aa0 GP4_ARRAY(uint8_t, 0x00b36aa0)   // table object FUN_005bb230 runs on
#define DAT_00b471c4 GP4_GLOBAL(uint8_t*, 0x00b471c4) // element manager; FUN_005bcd00 indexes its +0x10 table

static uint32_t U32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }

// Vtable call on an element object (vtable 0x005fa5b8): ecx = this, edx = the vtable base and
// eax = this, exactly as the original's `mov edx,[eax]; mov ecx,eax; call [edx+N]` leaves them;
// the callee pops its stack arguments and its register leftovers stay in r for the next call.
static void Vcall_005d80d0(gp4::Regs& r, const void* obj, uint32_t slot, const uint32_t* args, int nargs) {
    uint32_t vt = *reinterpret_cast<const uint32_t*>(obj);
    r.eax = r.ecx = U32(obj);
    r.edx = vt;
    if (nargs == 1) {
        gp4_call_regs_stdcall1(*reinterpret_cast<uint32_t*>(vt + slot), &r, args[0]);
    } else {
        gp4_call_regs_stdcall3(*reinterpret_cast<uint32_t*>(vt + slot), &r, args[0], args[1], args[2]);
    }
}

// FUNCTION: GP4 0x005d80d0
int32_t __fastcall MenuObject_CommitSlotValue(Class_005fa9d4* self, void* /*edx*/, int32_t /*arg*/) {
    gp4::Regs r = {};
    r.esi = U32(self);
    if (self->field_710 == 7) {
        if (self->field_738 == 0) {
            return 0;
        }
        r.eax = static_cast<uint32_t>(gp4::thiscall_<0x005bb230, int32_t>(DAT_00b36aa0, static_cast<int32_t>(self->field_738)));
        const uint8_t* item = gp4::thiscall_<0x005bcd00, const uint8_t*>(DAT_00b471c4, static_cast<int32_t>(self->field_738));
        uint32_t flag = 0;
        uint32_t outarg[1] = {U32(&flag)};
        Vcall_005d80d0(r, item, 0x3c, outarg, 1);
        DAT_00b2f494[self->field_738] = static_cast<uint32_t>(self->field_28);
        r.ebx = 1;
        DAT_00b304d4[self->field_738] = 1;
        item = gp4::thiscall_<0x005bcd00, const uint8_t*>(DAT_00b471c4, static_cast<int32_t>(self->field_738));
        if ((flag & 0xff) == 1) {
            const uint32_t a[3] = {0, 1, 0};
            Vcall_005d80d0(r, item, 0x10, a, 3);
            r.ecx = U32(DAT_00b2ea18);
            const uint32_t rec[5] = {5, static_cast<uint32_t>(self->field_28), 0, 0, 0};
            gp4::call_regs_stdcall(0x005b7bf0, r, rec);
            self->field_44 = 1;
        } else {
            const uint32_t a[3] = {1, 1, 0};
            Vcall_005d80d0(r, item, 0x10, a, 3);
            r.ecx = U32(DAT_00b2ea18);
            const uint32_t rec[5] = {4, static_cast<uint32_t>(self->field_28), 0, 0, 0};
            gp4::call_regs_stdcall(0x005b7bf0, r, rec);
            self->field_44 = 0;
        }
        r.ecx = U32(DAT_00b348f8);
        const uint32_t a2[2] = {self->field_738, 0};
        gp4::call_regs_stdcall(0x005bb130, r, a2);
        return static_cast<int32_t>(r.eax);
    }
    if (self->field_710 == 6) {
        if (self->field_738 == 0) {
            return 0;
        }
        r.eax = static_cast<uint32_t>(gp4::thiscall_<0x005bb230, int32_t>(DAT_00b36aa0, static_cast<int32_t>(self->field_738)));
        const uint8_t* item = gp4::thiscall_<0x005bcd00, const uint8_t*>(DAT_00b471c4, static_cast<int32_t>(self->field_738));
        uint32_t out = 0;
        uint32_t outarg[1] = {U32(&out)};
        Vcall_005d80d0(r, item, 0x44, outarg, 1);
        if (out == GP4_FIELD(uint32_t, self, 0x73c) && GP4_FIELD(uint8_t, self, 0x740) == 0) {
            r.ecx = U32(DAT_00b2ea18);
            const uint32_t rec[5] = {0, static_cast<uint32_t>(self->field_28), 0, 0, 0};
            gp4::call_regs_stdcall(0x005b7bf0, r, rec);
            return static_cast<int32_t>((r.eax & ~0xffu) | 1);
        }
        DAT_00b304d4[self->field_738] = 1;
        DAT_00b2f494[self->field_738] = static_cast<uint32_t>(self->field_28);
        r.ebx = 1;
        item = gp4::thiscall_<0x005bcd00, const uint8_t*>(DAT_00b471c4, static_cast<int32_t>(self->field_738));
        const uint32_t a[3] = {GP4_FIELD(uint32_t, self, 0x73c), 1, 0};
        Vcall_005d80d0(r, item, 0x18, a, 3);
        r.ecx = U32(DAT_00b348f8);
        const uint32_t a2[2] = {self->field_738, 0};
        gp4::call_regs_stdcall(0x005bb130, r, a2);
        r.ecx = U32(DAT_00b2ea18);
        const uint32_t rec[5] = {3, static_cast<uint32_t>(self->field_28), 0, 0, 0};
        gp4::call_regs_stdcall(0x005b7bf0, r, rec);
        return static_cast<int32_t>(r.eax & ~0xffu);
    }
    if (GP4_FIELD(uint8_t, self, 0x700) == 0) {  // pad byte: when clear, a type-2 record is pushed
        r.ecx = U32(DAT_00b2ea18);
        const uint32_t rec[5] = {2, static_cast<uint32_t>(self->field_28), 0, 0, 0};
        gp4::call_regs_stdcall(0x005b7bf0, r, rec);
        return static_cast<int32_t>(r.eax & ~0xffu);
    }
    return static_cast<int32_t>(self->field_710 & ~0xff);
}
GP4_IMPL(0x005d80d0, MenuObject_CommitSlotValue, "thiscall(ptr[0x744]:{*bytes, 0x28:i32, 0x44:u32, 0x700:u8{0,1}, 0x710:i32{=5,6,7}, 0x738:u32{=0,1,2,3,0x38}, 0x73c:i32{=-1,0,1,2,3,4}, 0x740:u8{0,1}}, i32) -> i32; globals=fuzz:i32; gfields={0x00b471c4:ptr[0x100]:{0x10*57/4:ptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=4,4,5}, 0x20:i32[-1..4], 0x28:ptr[0x20]:u32{0,1,2,3,4,5,6,7}}}, 0x00b36aa4:nptr[0x40]:bytes, 0x00b348f8*0x40/4:i32}")
