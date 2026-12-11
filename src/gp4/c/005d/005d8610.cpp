#include <gp4/gp4.h>
#include <gp4/types/Class_005faa50.h>

// Virtual slot 2 of Class_005faa50: calls slot 0x64 when the flag 0x00b4764a is clear, sets up the
// object at 0x00b475c8 from the rectangle at +0x84/+0x110 (0x005b9ea0), runs 0x005c1200 on the holder
// selected by field_0fc, then tail-jumps to 0x005b9fe0 on the same object.
// FUNCTION: GP4 0x005d8610
void __fastcall FUN_005d8610(Class_005faa50* self, void* /*edx*/) {
    if (GP4_ARRAY(uint8_t, 0x00b4764a)[0] == 0) {
        typedef void(__fastcall * Slot)(Class_005faa50*, void*);
        reinterpret_cast<Slot>(reinterpret_cast<const uint32_t*>(self->vtable)[0x64 / 4])(self, nullptr);
    }
    void* target = reinterpret_cast<void*>(0x00b475c8);
    gp4::thiscall_<0x005b9ea0, int32_t>(target, self->field_84, self->field_88, self->field_8c, self->field_90, self->field_110, self->field_114, 0);
    void* holder = GP4_ARRAY(void*, 0x00b35afc)[self->field_0fc];
    if (holder != nullptr) {
        gp4::thiscall_<0x005c1200, void>(holder);
    }
    gp4::thiscall_<0x005b9fe0, void>(target);
}
GP4_IMPL(0x005d8610, FUN_005d8610, "thiscall(ptr[0x120]:{0:ptr[0x100]:{0x64:u32{=0x005ccc10}}, 0xfc:u32[0..7]}) -> void; gfields={0x00b35afc*8/4:nptr[0x40]:{0x18:u32{=0}}, 0x00b4764a:u8{=0,1}}; globals=layout=d3ddev_00b2e808; comfail=off")
