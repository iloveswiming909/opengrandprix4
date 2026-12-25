#include <gp4/gp4.h>
#include <gp4/types/Class_005f0efc.h>


// Constructor: stores the vtable pointer 0x005f0efc, then for each of the 0x15 entries clears a dword
// (+8 array) and a 0x20-byte block (+0xb0 array) and sets one word in each of two word arrays
// (+0x5c and +0x86) to 0xffff. Returns the object.
// FUNCTION: GP4 0x004d3940
Class_005f0efc* __fastcall Class_005f0efc_Constructor(Class_005f0efc* self, void* /*edx*/) {
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->vtable)))) = 0x005f0efc;
    for (int i = 0; i < 0x15; i++) {
        for (int j = 0; j < 0x20; j++) {
            self->blocks_0b0[i][j] = 0;
        }
        self->words_008[i] = 0;
        self->marks_05c[i] = 0xffff;
        self->marks_086[i] = 0xffff;
    }
    return self;
}
GP4_IMPL(0x004d3940, Class_005f0efc_Constructor, "thiscall(ptr[0x360]:bytes) -> u32")
