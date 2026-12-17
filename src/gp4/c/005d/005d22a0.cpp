#include <gp4/gp4.h>
#include <gp4/types/Class_005fa754.h>

// Calls virtual slot 25 (+0x64), then pushes the saved state to the view stack object 0x00b475c8
// (0x005ba080 with +0x3a4, +0x190..+0x198; 0x005b9ea0 with +0x84..+0x90 and 0,0,1), then runs
// 0x005d9cb0 on the member at +0xe0 and 0x005b9fe0 on the view object.
// FUNCTION: GP4 0x005d22a0
typedef void(__fastcall* Slot0Fn)(Class_005fa754*, void*);
void __fastcall FUN_005d22a0(Class_005fa754* self, void* /*edx*/) {
    ((Slot0Fn)((const uint32_t*)self->vtable)[25])(self, 0);
    gp4::thiscall_<0x005ba080, void>((void*)0x00b475c8, GP4_FIELD(uint32_t, self, 0x3a4), GP4_FIELD(uint32_t, self, 0x190),
                                     GP4_FIELD(uint32_t, self, 0x194), GP4_FIELD(uint32_t, self, 0x198));
    gp4::thiscall_<0x005b9ea0, int32_t>((void*)0x00b475c8, *(uint32_t*)&self->field_84, *(uint32_t*)&self->field_88,
                                        *(uint32_t*)&self->field_8c, *(uint32_t*)&self->field_90, 0, 0, 1);
    gp4::thiscall_<0x005d9cb0, int32_t>(&self->member_0e0);
    gp4::thiscall_<0x005b9fe0, int32_t>((void*)0x00b475c8);
}
GP4_IMPL(0x005d22a0, FUN_005d22a0, "thiscall(ptr[0x3b0]:{0:ptr[0x80]:{0x64:u32{=0x005cb680}}}) -> void; globals=layout=d3ddev_00b2e808+viewstack_00b475c8; comfail=off")
