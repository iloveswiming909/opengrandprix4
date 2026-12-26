#include <gp4/gp4.h>
#include <gp4/types/F1AudioDataTransfer.h>


// Constructor: runs the base constructor 0x004cad80, installs the vtable 0x005f0d78 and stores the
// argument (the listener object) at +0x17d4; returns this.
// FUNCTION: GP4 0x004cb7d0
F1AudioDataTransfer* __fastcall F1AudioDataTransfer_Constructor(F1AudioDataTransfer* self, void* /*edx*/, uint32_t listener) {
    gp4::thiscall_<0x004cad80, int>(self);
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->vtable)))) = 0x005f0d78;
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->receiver)))) = listener;
    return self;
}
GP4_IMPL(0x004cb7d0, F1AudioDataTransfer_Constructor, "thiscall(ptr[0x17e0]:bytes, u32) -> u32")
