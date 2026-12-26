#include <gp4/gp4.h>
#include <gp4/types/Class_005f0f48.h>


// Constructor: stores the vtable pointer 0x005f0f48 at +0, clears +8, sets the byte at +0x131 and
// clears the pointer at +0x14c, calls the empty routine 0x005ae990. When `source` is non-null it
// clears the byte at +0x131, stores source at +0x14c, copies source's byte getter 0x005a9d80 into
// the byte at +0xe and sets source's byte (0x005a9d70) to 0. Returns this.
// FUNCTION: GP4 0x004d4f20
Class_005f0f48* __fastcall Class_005f0f48_Constructor(Class_005f0f48* self, void* /*edx*/, void* source) {
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->vtable)))) = 0x005f0f48;
    self->field_08 = 0;
    self->armed_131 = 1;
    self->target_14c = nullptr;
    gp4::cdecl_<0x005ae990, void>();
    if (source != nullptr) {
        self->armed_131 = 0;
        self->target_14c = source;
        uint8_t value = gp4::thiscall_<0x005a9d80, uint8_t>(source);
        self->code_0e = value;
        gp4::thiscall_<0x005a9d70, int>(source, 0);
    }
    return self;
}
GP4_IMPL(0x004d4f20, Class_005f0f48_Constructor, "thiscall(ptr[0x160]:bytes, nptr[0x78]:bytes) -> u32")
