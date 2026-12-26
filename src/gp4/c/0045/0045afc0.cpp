#include <gp4/gp4.h>
#include <gp4/types/Class_005f05bc.h>


// Stores its three stack arguments at +4, +8 and +0xc of the object, then runs the slot-reset routine
// 0x0045ad10 on it (`ret 12`).
// FUNCTION: GP4 0x0045afc0
void __fastcall Class_005f05bc_Init(Class_005f05bc* self, void* /*edx*/, int32_t first, void* second, int32_t third) {
    (*reinterpret_cast<int32_t*>(const_cast<void*>(static_cast<const void*>(&self->owner_04)))) = first;
    self->aux_08 = second;
    self->index_0c = third;
    gp4::thiscall_<0x0045ad10, void>(self);
}
GP4_IMPL(0x0045afc0, Class_005f05bc_Init, "thiscall(ptr[0x20]:bytes, i32, ptr[0x20]:{0:ptr[0x70]:bytes, 4:ptr[0x140]:bytes, 8:ptr[0x300]:bytes, 0xc:ptr[0x40]:bytes, 0x10:ptr[0x60]:bytes, 0x14:ptr[0xa0]:bytes, 0x18:ptr[0x2c0]:bytes}, i32[0..3]) -> void")
