#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005f0ed4 {
    uint32_t Vptr00;
    uint8_t Unknown04[8];
    uint32_t Vptr0c;
    uint8_t Unknown10[0x7c];
    void** Child8c;
};
#pragma pack(pop)

typedef void(__fastcall* DeleteFn)(void* self, void* edx, int flags);

// FUNCTION: GP4 0x004d2470
void __fastcall Class_005f0ed4_Destructor(Unknown_005f0ed4* self) {
    self->Vptr00 = 0x005f0ed4;
    self->Vptr0c = 0x005f0ecc;
    if (self->Child8c != nullptr) {
        ((DeleteFn)(*(void***)self->Child8c)[0])(self->Child8c, nullptr, 1);
    }
    gp4::thiscall_<0x004d4990, int>(self);
}
GP4_IMPL(0x004d2470, Class_005f0ed4_Destructor, "thiscall(ptr[0xa0]:{0x8c:nptr[0x40]:{0:ptr[0x40]:{0:u32{=0x0046b3c0}}}}) -> void")
