#include <gp4/gp4.h>
#include <gp4/types/Class_005fa958.h>

typedef void(__fastcall* Slot20Fn)(void* self, void* edx, int32_t a, uint32_t b, int32_t c);

// Calls slot 8 (vtable +0x20) of a Class_005fa138 member with (0, color, 0).
static void CallSlot20(Class_005fa138* member, uint32_t color) {
    reinterpret_cast<Slot20Fn>(reinterpret_cast<const uint32_t*>(member->vtable)[0x20 / 4])(member, nullptr, 0, color, 0);
}

// Stores a colour/value into slot `index` of the two tables at +0x54 (only when `setDefault`) and +0x74, then
// pushes it to the matching child: index 0 sets the five Class_005fa138 members (the four others get 0xff000000
// when the alpha byte of the value is nonzero, else 0); indices 2 and 3 run 0x005ce020 on the members at +0xe0 / +0x120.
// FUNCTION: GP4 0x005d6c90
void __fastcall FUN_005d6c90(Class_005fa958* self, void* /*edx*/, int32_t index, uint32_t value, char setDefault) {
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    if (setDefault != 0) {
        self->field_54[index] = value;
    }
    *reinterpret_cast<uint32_t*>(base + 0x74 + index * 4) = value;
    if (index == 0) {
        CallSlot20(&self->member_160[0], value);
        const uint32_t childColor = (value & 0xff000000) != 0 ? 0xff000000u : 0u;
        CallSlot20(&self->member_160[1], childColor);
        CallSlot20(&self->member_160[2], childColor);
        CallSlot20(&self->member_160[4], childColor);
        CallSlot20(&self->member_160[3], childColor);
    } else if (index == 2) {
        gp4::thiscall_<0x005ce020, int>(&self->member_0e0, value);
    } else if (index == 3) {
        gp4::thiscall_<0x005ce020, int>(&self->member_120, value);
    }
}
GP4_IMPL(0x005d6c90, FUN_005d6c90, "thiscall(ptr[0x2000]:{0x160:ptr[0x40]:{0x20:u32{=0x005a8350}}, 0x740:ptr[0x40]:{0x20:u32{=0x005a8350}}, 0xd20:ptr[0x40]:{0x20:u32{=0x005a8350}}, 0x1300:ptr[0x40]:{0x20:u32{=0x005a8350}}, 0x18e0:ptr[0x40]:{0x20:u32{=0x005a8350}}}, i32{=0,1,2,3,4}, u32{=0,0x01000000,0xff123456,0x00abcdef}, i8{=0,1}) -> void")
