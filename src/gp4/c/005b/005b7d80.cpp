#include <gp4/gp4.h>
#include <gp4/types/ResourceCache.h>


// Clears +4, +8, +0x210 and the 0x80 dwords at +0xc; returns the object.
// FUNCTION: GP4 0x005b7d80
ResourceCache* __fastcall ResourceCache_Constructor(ResourceCache* self, void* /*edx*/) {
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->blocks)))) = 0;
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->records)))) = 0;
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->cursor)))) = 0;
    for (int i = 0; i < 0x80; i++) {
        self->unk_00c[i] = 0;
    }
    return self;
}
GP4_IMPL(0x005b7d80, ResourceCache_Constructor, "thiscall(ptr[0x220]:bytes) -> u32")
