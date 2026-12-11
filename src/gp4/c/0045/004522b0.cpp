#include <gp4/gp4.h>
#include <gp4/types/Class_005f0524.h>

// Constructor: runs the base constructor, constructs the member at +0x32c, then initialises recorder state.
// FUNCTION: GP4 0x004522b0
Class_005f0524* __fastcall FUN_004522b0(Class_005f0524* self, void* /*edx*/, int32_t a, int32_t b) {
    gp4::thiscall_<0x00454370, uint32_t>(self, a, b);
    gp4::thiscall_<0x0045c200, int32_t>(self->member_32c);
    self->last_index = -1;
    self->field_29c = -1;
    self->vtable = reinterpret_cast<const void*>(0x005f0524);
    self->record_points = 1;
    self->entries = nullptr;
    return self;
}
GP4_IMPL(0x004522b0, FUN_004522b0, "thiscall(ptr[0x400]:bytes, i32, i32) -> i32")
