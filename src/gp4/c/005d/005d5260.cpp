#include <gp4/gp4.h>
#include <gp4/types/Class_005fa8cc.h>


// Returns the dword at +0x18c when the argument is 0, else the dword at +0x194.
// FUNCTION: GP4 0x005d5260
int32_t __fastcall FUN_005d5260(Class_005fa8cc* self, void* /*edx*/, int32_t which) {
    if (which == 0) {
        return self->field_18c;
    }
    return self->field_194;
}
GP4_IMPL(0x005d5260, FUN_005d5260, "thiscall(ptr[0x1a0]:bytes, i32{=0,1,2}) -> i32")
