#include <gp4/gp4.h>
#include <gp4/types/FontManager.h>


// Zeroes the four dwords at this+0..+0xc and returns this in eax.
// FUNCTION: GP4 0x005b9640
int32_t __fastcall FontManager_Constructor(FontManager* self, void* /*edx*/) {
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->fonts)))) = 0;
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->fontCursor)))) = 0;
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->entries)))) = 0;
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->entryCursor)))) = 0;
    return (int32_t)(uintptr_t)self;
}
GP4_IMPL(0x005b9640, FontManager_Constructor, "thiscall(ptr[0x100]:bytes) -> i32")
