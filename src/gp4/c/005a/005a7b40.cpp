#include <gp4/gp4.h>
#include <gp4/types/SlotTable.h>


// Destructor body: stores the vtable pointer 0x005f9a10, then frees the two heap blocks at +8 and +0xc
// (0x00446a60 = HeapFree on the process heap).
// FUNCTION: GP4 0x005a7b40
void __fastcall SlotTable_Destructor(SlotTable* self, void* /*edx*/) {
    self->vtable = GP4_ARRAY(const uint32_t, 0x005f9a10);
    gp4::cdecl_<0x00446a60, int>((*reinterpret_cast<void**>(const_cast<void*>(static_cast<const void*>(&self->values)))));
    gp4::cdecl_<0x00446a60, int>((*reinterpret_cast<void**>(const_cast<void*>(static_cast<const void*>(&self->tags)))));
}
GP4_IMPL(0x005a7b40, SlotTable_Destructor, "thiscall(ptr[0x20]:{8:ptr[0x40]:bytes, 0xc:ptr[0x40]:bytes}) -> void")
