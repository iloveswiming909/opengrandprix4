#include <gp4/gp4.h>
#include <gp4/types/Class_005fa7d4.h>

// Sets slot `index` of the value table (+0x74, and the saved copy +0x54 when `save` is set). Index 0 forwards the
// value to the three embedded members (0x005ce020); index 2 calls slot 8 of the +0x1a8 member's vtable.
// FUNCTION: GP4 0x005d3da0
void __fastcall FUN_005d3da0(Class_005fa7d4* self, void* /*edx*/, int index, uint32_t value, uint8_t save) {
    uint32_t* p54 = &self->field_54[0];
    uint32_t* p74 = &self->field_74[0];
    if (save != 0) p54[index] = value;
    p74[index] = value;
    if (index == 0) {
        gp4::thiscall_<0x005ce020, int32_t>(&self->member_124, value);
        gp4::thiscall_<0x005ce020, int32_t>(&self->member_164, value);
        gp4::thiscall_<0x005ce020, int32_t>(&self->member_0e4, value);
    } else if (index == 2) {
        const uint32_t* vt = *reinterpret_cast<const uint32_t* const*>(&self->member_1a8);
        reinterpret_cast<void(__fastcall*)(void*, void*, int, uint32_t, int)>(vt[8])(&self->member_1a8, nullptr, 0, value, 0);
    }
}
GP4_IMPL(0x005d3da0, FUN_005d3da0, "thiscall(ptr[0x820]:{*bytes, 0xe4:u32{=0}, 0x124:u32{=0}, 0x164:u32{=0}, 0x1a8:u32{=0x005fa138}, 0x2a4:u32{=0}, 0x318:u32{=0}}, i32{=0,1,2,3,5}, u32[0..1000], u8{=0,1}) -> void; comfail=off")
