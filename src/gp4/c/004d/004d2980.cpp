#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004d2980 {
    uint32_t Vtbl00;
    uint8_t Unknown04[8];
    uint32_t Vtbl0c;
    uint8_t Unknown10[0x58];
    uint16_t Value68;
    uint16_t Value6a;
    uint16_t Value6c;
    uint16_t Value6e;
    uint16_t Value70;
    uint16_t Value72;
    uint16_t Value74;
    uint16_t Value76;
    uint16_t Value78;
    uint16_t Value7a;
    uint16_t Value7c;
    uint16_t Value7e;
    uint16_t Value80;
    uint16_t Value82;
    uint16_t Value84;
    uint16_t Value86;
    uint32_t Value88;
    uint32_t Value8c;
    uint32_t Value90;
    uint32_t Value94;
    uint32_t Value98;
    uint32_t Obj9c;
    uint32_t ObjA0;
};
#pragma pack(pop)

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
uint32_t __fastcall FUN_004d2980(Unknown_004d2980* self, void* /*edx*/, int a, int b, int c) {
    gp4::thiscall_<0x004d4800, int>(self, a, b, 0, 2, 0);
    self->Vtbl00 = 0x5f0eec;
    self->Vtbl0c = 0x5f0ee4;
    gp4::cdecl_<0x005ae990, void>();
    self->Obj9c = MakeChild(c);
    self->ObjA0 = MakeChild(c);
    if (self->Obj9c) CallSlot18(self->Obj9c);
    if (self->ObjA0) CallSlot18(self->ObjA0);
    gp4::thiscall_<0x005ab780, int>((void*)self->Obj9c, (int)self);
    gp4::thiscall_<0x005ab780, int>((void*)self->ObjA0, (int)self);
    self->Value68 = 0;
    self->Value6a = 0;
    self->Value88 = 0;
    self->Value8c = 0;
    self->Value90 = 0;
    self->Value94 = 0;
    self->Value6e = 10000;
    self->Value7c = 10000;
    self->Value6c = 3000;
    self->Value70 = 14000;
    self->Value78 = 0;
    self->Value74 = 0;
    self->Value76 = 0;
    self->Value7a = 3000;
    self->Value7e = 14000;
    self->Value86 = 0;
    self->Value82 = 0;
    self->Value84 = 0;
    uint32_t p;
    p = gp4::thiscall_<0x005ab750, uint32_t>((void*)self->Obj9c, 2);
    if (p) gp4::thiscall_<0x005ab5e0, uint32_t>((void*)p, 0);
    p = gp4::thiscall_<0x005ab750, uint32_t>((void*)self->ObjA0, 2);
    if (p) gp4::thiscall_<0x005ab5e0, uint32_t>((void*)p, 0);
    p = gp4::thiscall_<0x005ab750, uint32_t>((void*)self->Obj9c, 4);
    if (p) gp4::thiscall_<0x005ab5c0, uint32_t>((void*)p, 1);
    p = gp4::thiscall_<0x005ab750, uint32_t>((void*)self->ObjA0, 4);
    if (p) gp4::thiscall_<0x005ab5c0, uint32_t>((void*)p, 1);
    self->Value98 = 0x3f800000;
    return (uint32_t)self;
}
GP4_IMPL(0x004d2980, FUN_004d2980, "thiscall(ptr[0x100]:bytes, i32, i32, nptr[0x10]:bytes) -> i32")
// lead re-run: no allocfail, waivers cover the null-alloc paths
// lead: accepted at checkpoint 4 (waiver/allocfail rules)
