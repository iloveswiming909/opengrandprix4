#include <gp4/gp4.h>
#include <gp4/types/Class_005fa228.h>

// Re-applies the stored state through the vtable: slot 1 and slot 3 get the rectangle (+0x84/+0x88 and
// +0x8c/+0x90, flag 0), slot 8 is called for the four dwords at +0x74..+0x80 with index 0..3.
// FUNCTION: GP4 0x005ced00
typedef void(__fastcall* SlotFn)(Class_005fa228*, void*, uint32_t, uint32_t, uint32_t);
void __fastcall FUN_005ced00(Class_005fa228* self, void* /*edx*/) {
    const uint32_t* vt = (const uint32_t*)self->vtable;
    ((SlotFn)vt[1])(self, 0, *(uint32_t*)&self->field_84, *(uint32_t*)&self->field_88, 0);
    ((SlotFn)vt[3])(self, 0, *(uint32_t*)&self->field_8c, *(uint32_t*)&self->field_90, 0);
    ((SlotFn)vt[8])(self, 0, 0, self->field_74[0], 0);
    ((SlotFn)vt[8])(self, 0, 1, self->field_74[1], 0);
    ((SlotFn)vt[8])(self, 0, 2, self->field_74[2], 0);
    ((SlotFn)vt[8])(self, 0, 3, self->field_74[3], 0);
}
GP4_IMPL(0x005ced00, FUN_005ced00, "thiscall(ptr[0x100]:{0:ptr[0x40]:{4:u32{=0x005a8350}, 0xc:u32{=0x005a8350}, 0x20:u32{=0x005a8350}}, 0x74:i32, 0x78:i32, 0x7c:i32, 0x80:i32, 0x84:i32, 0x88:i32, 0x8c:i32, 0x90:i32}) -> void")
