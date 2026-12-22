#include <gp4/gp4.h>
#include <gp4/types/Class_005fa05c.h>

// Constructor (this = Class_005fa05c): stores vtable 0x005fa05c, allocates the 0x10-byte slot table (0x005b4480 with the capacity) into +0xc.
// FUNCTION: GP4 0x005b4200
int32_t __fastcall Class_005fa05c_Constructor(Class_005fa05c* self, void* /*edx*/, int32_t capacity) {
    self->vtable = (const void*)0x005fa05c;
    self->driver = 0;
    void* mem = gp4::cdecl_<0x00446a40, void*>(0x10);
    void* table = 0;
    if (mem != 0) {
        table = gp4::thiscall_<0x005b4480, void*>(mem, capacity);
    }
    self->table = table;
    self->field_008 = 0;
    return (int32_t)(intptr_t)self;
}
GP4_IMPL(0x005b4200, Class_005fa05c_Constructor, "thiscall(ptr[0x100]:bytes, i32[0..16]) -> i32; allocfail=1")
