#include <gp4/gp4.h>
#include <gp4/types/Class_005fa958.h>

typedef void(__fastcall* Slot24_005d6e40)(Class_005fa958* self, void* edx, int32_t index, uint32_t value, int32_t flag);

// Pushes the four saved values at +0x1ee8..+0x1ef4 back through virtual slots +0x24 and +0x28 (index 0, then 1),
// then calls 0x005ced00 on the object.
// FUNCTION: GP4 0x005d6e40
void __fastcall FUN_005d6e40(Class_005fa958* self, void* /*edx*/) {
    ((Slot24_005d6e40)(*(void***)self)[9])(self, 0, 0, self->field_1ee8, 0);
    ((Slot24_005d6e40)(*(void***)self)[10])(self, 0, 0, self->field_1ef0, 0);
    ((Slot24_005d6e40)(*(void***)self)[9])(self, 0, 1, self->field_1eec, 0);
    ((Slot24_005d6e40)(*(void***)self)[10])(self, 0, 1, self->field_1ef4, 0);
    gp4::thiscall_<0x005ced00, void>(self);
}
GP4_IMPL(0x005d6e40, FUN_005d6e40, "thiscall(ptr[0x1f54]:{*bytes, 0:ptr[0x40]:{4:u32{=0x005a8350}, 0xc:u32{=0x005a8350}, 0x20:u32{=0x005a8350}, 0x24:u32{=0x005d60b0}, 0x28:u32{=0x005d6150}}}) -> void")
