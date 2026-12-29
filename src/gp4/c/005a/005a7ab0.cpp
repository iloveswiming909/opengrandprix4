#include <gp4/gp4.h>
#include <gp4/types/SlotTable.h>


// Constructor: stores the vtable pointer 0x005f9a10 and the entry count (low word of the argument, +6),
// allocates count*4 bytes at +8 and count*2 bytes at +0xc with 0x00446a40, clears +4 and zeroes every
// entry of both arrays. Returns the object.
// Callers can read edx after the call, so edx is passed along and returned with eax as the original leaves it.
// FUNCTION: GP4 0x005a7ab0
uint64_t __fastcall SlotTable_Constructor(SlotTable* self, uint32_t edx, uint32_t count)  {
    self->capacity = static_cast<uint16_t>(count);
    self->vtable = GP4_ARRAY(const uint32_t, 0x005f9a10);
    self->values = gp4::cdecl_<0x00446a40, uint32_t*>((count & 0xffffu) << 2);
    const uint64_t tags = gp4::cdecl_<0x00446a40, uint64_t>(static_cast<uint32_t>(self->capacity) * 2);
    self->tags = reinterpret_cast<uint16_t*>(static_cast<uint32_t>(tags));
    edx = static_cast<uint32_t>(tags >> 32);
    uint16_t i = 0;
    self->count = 0;
    if (self->capacity != 0) {
        do {
            uint32_t entry = i;
            i++;
            self->values[entry] = 0;
            self->tags[entry] = 0;
            edx = reinterpret_cast<uint32_t>(self->tags);
        } while (i < self->capacity);
    }
    return (static_cast<uint64_t>(edx) << 32) | static_cast<uint32_t>(reinterpret_cast<uint32_t>(self));
}
GP4_IMPL(0x005a7ab0, SlotTable_Constructor, "thiscall(ptr[0x20]:bytes, u32[0..40]) -> u32")
