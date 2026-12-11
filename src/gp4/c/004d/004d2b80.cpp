#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004d2b80 {
    uint32_t Vptr00;
    uint8_t Unknown04[8];
    uint32_t Vptr0c;
    uint8_t Unknown10[0x8c];
    uint32_t** Child9c;
    uint32_t** Childa0;
};
#pragma pack(pop)

typedef void(__fastcall* DeletingDtor)(void* self, void* edx, uint32_t flags);

// Destructor body: stamps the two vtable pointers, deletes the owned children at +0x9c and +0xa0
// through their vtable slot 0 (argument 1) and then runs the base destructor body 0x004d4990.
// FUNCTION: GP4 0x004d2b80
void __fastcall FUN_004d2b80(Unknown_004d2b80* self, void* /*edx*/) {
    self->Vptr00 = 0x005f0eec;
    self->Vptr0c = 0x005f0ee4;
    if (self->Child9c != nullptr) {
        reinterpret_cast<DeletingDtor>(**self->Child9c)(self->Child9c, nullptr, 1);
    }
    if (self->Childa0 != nullptr) {
        reinterpret_cast<DeletingDtor>(**self->Childa0)(self->Childa0, nullptr, 1);
    }
    gp4::thiscall_<0x004d4990, void>(self);
}
GP4_IMPL(0x004d2b80, FUN_004d2b80, "thiscall(ptr[0x200]:{0x9c:nptr[0x10]:{0:ptr[0x10]:{0:u32{=0x0046b3c0}}}, 0xa0:nptr[0x10]:{0:ptr[0x10]:{0:u32{=0x0046b3c0}}}}) -> void")
