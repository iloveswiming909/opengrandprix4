#include <gp4/gp4.h>
#include <gp4/types/Class_005fa544.h>


// Destructor: sets the vtable pointer 0x005fa544, frees the block at +0x24 when set (0x00446a60), then runs the
// base destructor 0x005cad80.
// FUNCTION: GP4 0x005cb460
void __fastcall Class_005fa544_Destructor(Class_005fa544* self, void* /*edx*/) {
    (*reinterpret_cast<const uint32_t**>(const_cast<void*>(static_cast<const void*>(&self->vtable)))) = GP4_ARRAY(const uint32_t, 0x005fa544);
    if ((*reinterpret_cast<void**>(const_cast<void*>(static_cast<const void*>(&self->field_24)))) != nullptr) {
        gp4::cdecl_<0x00446a60, int32_t>((*reinterpret_cast<void**>(const_cast<void*>(static_cast<const void*>(&self->field_24)))));
    }
    gp4::thiscall_<0x005cad80, void>(self);
}
GP4_IMPL(0x005cb460, Class_005fa544_Destructor, "thiscall(ptr[0x40]:{0x24:nptr[0x40]:bytes}) -> void")
