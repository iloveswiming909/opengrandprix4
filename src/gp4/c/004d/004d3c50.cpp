#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004d3c50 {
    uint32_t Vptr00;
    uint8_t Unknown04[8];
    uint32_t Vptr0c;
    uint8_t Unknown10[0x58];
    uint32_t** Child68;
    uint32_t** Child6c;
    uint32_t** Child70;
};
#pragma pack(pop)

typedef void(__fastcall* DeletingDtor)(void* self, void* edx, uint32_t flags);

// Destructor body: stamps the two vtable pointers, deletes the owned children at +0x68, +0x6c and
// +0x70 through their vtable slot 0 (argument 1) and then runs the base destructor body 0x004d4990.
// FUNCTION: GP4 0x004d3c50
void __fastcall FUN_004d3c50(Unknown_004d3c50* self, void* /*edx*/) {
    self->Vptr00 = 0x005f0f08;
    self->Vptr0c = 0x005f0f00;
    if (self->Child68 != nullptr) {
        reinterpret_cast<DeletingDtor>(**self->Child68)(self->Child68, nullptr, 1);
    }
    if (self->Child6c != nullptr) {
        reinterpret_cast<DeletingDtor>(**self->Child6c)(self->Child6c, nullptr, 1);
    }
    if (self->Child70 != nullptr) {
        reinterpret_cast<DeletingDtor>(**self->Child70)(self->Child70, nullptr, 1);
    }
    gp4::thiscall_<0x004d4990, void>(self);
}
GP4_IMPL(0x004d3c50, FUN_004d3c50, "thiscall(ptr[0x200]:{0x68:nptr[0x10]:{0:ptr[0x10]:{0:u32{=0x0046b3c0}}}, 0x6c:nptr[0x10]:{0:ptr[0x10]:{0:u32{=0x0046b3c0}}}, 0x70:nptr[0x10]:{0:ptr[0x10]:{0:u32{=0x0046b3c0}}}}) -> void")
