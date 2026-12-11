#include <gp4/gp4.h>
#include <gp4/types/Class_005fa9d4.h>

typedef void(__fastcall* Slot20)(void* self, void* /*edx*/, int32_t zero, int32_t value, int32_t flag);

// Stores the value into the per-index slot tables (+0x54 when the flag byte is set, always +0x74); index 0
// forwards (0, value, flag) to the +0x120 object's virtual +0x20, index 1 runs 0x005ce020 on the member at +0xe0.
// FUNCTION: GP4 0x005d7f60
void __fastcall FUN_005d7f60(Class_005fa9d4* self, void* /*edx*/, int32_t index, int32_t value, int32_t flag) {
    if (static_cast<uint8_t>(flag) != 0) {
        self->field_54[index] = static_cast<uint32_t>(value);
    }
    GP4_FIELD(uint32_t, self, 0x74 + index * 4) = static_cast<uint32_t>(value);
    if (index == 0) {
        const uint32_t* vt = *reinterpret_cast<const uint32_t* const*>(&self->member_120);
        reinterpret_cast<Slot20>(vt[0x20 / 4])(&self->member_120, nullptr, 0, value, flag);
    } else if (index == 1) {
        gp4::thiscall_<0x005ce020, int>(&self->member_0e0, value);
    }
}
GP4_IMPL(0x005d7f60, FUN_005d7f60, "thiscall(ptr[0x740]:{0x120:ptr[0x80]:{0x20:u32{=0x005a8350}}}, i32[0..4], i32, i32) -> void")
