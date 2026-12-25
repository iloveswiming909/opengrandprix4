#include <gp4/gp4.h>
#include <gp4/types/Class_005f0eec.h>


typedef void(__fastcall* VSlot18)(void* self);

static inline void CallSlot18(uint32_t obj) {
    uint32_t vt = *(uint32_t*)obj;
    ((VSlot18)(*(uint32_t*)(vt + 0x18)))((void*)obj);
}

static inline uint32_t MakeChild(uint32_t arg) {
    uint32_t mem = (uint32_t)gp4::cdecl_<0x00446a40, int>(0x28);
    if (mem == 0) return 0;
    return gp4::thiscall_<0x005ab7b0, uint32_t>((void*)mem, 4, 0, 0, arg);
}

// FUNCTION: GP4 0x004d2980
uint32_t __fastcall Class_005f0eec_Constructor(Class_005f0eec* self, void* /*edx*/, int a, int b, int c) {
    gp4::thiscall_<0x004d4800, int>(self, a, b, 0, 2, 0);
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->vtable)))) = 0x5f0eec;
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->vtable_00c)))) = 0x5f0ee4;
    gp4::cdecl_<0x005ae990, void>();
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->held_09c)))) = MakeChild(c);
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->held_0a0)))) = MakeChild(c);
    if ((*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->held_09c))))) CallSlot18((*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->held_09c)))));
    if ((*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->held_0a0))))) CallSlot18((*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->held_0a0)))));
    gp4::thiscall_<0x005ab780, int>((void*)(*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->held_09c)))), (int)self);
    gp4::thiscall_<0x005ab780, int>((void*)(*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->held_0a0)))), (int)self);
    self->words_068[0] = 0;
    self->words_068[1] = 0;
    self->values_088[0] = 0;
    self->values_088[1] = 0;
    self->values_088[2] = 0;
    self->values_088[3] = 0;
    self->words_068[3] = 10000;
    self->words_074[4] = 10000;
    self->words_068[2] = 3000;
    self->words_068[4] = 14000;
    self->words_074[2] = 0;
    self->words_074[0] = 0;
    self->words_074[1] = 0;
    self->words_074[3] = 3000;
    self->words_074[5] = 14000;
    self->words_082[2] = 0;
    self->words_082[0] = 0;
    self->words_082[1] = 0;
    uint32_t p;
    p = gp4::thiscall_<0x005ab750, uint32_t>((void*)(*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->held_09c)))), 2);
    if (p) gp4::thiscall_<0x005ab5e0, uint32_t>((void*)p, 0);
    p = gp4::thiscall_<0x005ab750, uint32_t>((void*)(*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->held_0a0)))), 2);
    if (p) gp4::thiscall_<0x005ab5e0, uint32_t>((void*)p, 0);
    p = gp4::thiscall_<0x005ab750, uint32_t>((void*)(*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->held_09c)))), 4);
    if (p) gp4::thiscall_<0x005ab5c0, uint32_t>((void*)p, 1);
    p = gp4::thiscall_<0x005ab750, uint32_t>((void*)(*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->held_0a0)))), 4);
    if (p) gp4::thiscall_<0x005ab5c0, uint32_t>((void*)p, 1);
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->scale_098)))) = 0x3f800000;
    return (uint32_t)self;
}
GP4_IMPL(0x004d2980, Class_005f0eec_Constructor, "thiscall(ptr[0x100]:bytes, i32, i32, nptr[0x10]:bytes) -> i32")
// lead re-run: no allocfail, waivers cover the null-alloc paths
// lead: accepted at checkpoint 4 (waiver/allocfail rules)

// Lane A2 item-45 object-differs candidate: behavioural check only, not the mechanical object-identical batch.
