#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005f9eb8 {
    uint32_t Vptr00;
    uint8_t Unknown04[0xc];
    void** Child10;
    uint8_t Unknown14[0x28];
    uint8_t Flag3c;
    uint8_t Unknown3d[0x15f];
    uint32_t Buffer19c;
    uint8_t Unknown1a0[0xbc];
    uint32_t Buffer25c;
    uint32_t Buffer260;
};
#pragma pack(pop)

typedef void(__fastcall* DeleteFn)(void* self, void* edx, int flags);

// FUNCTION: GP4 0x005b2cd0
void __fastcall FUN_005b2cd0(Unknown_005f9eb8* self) {
    self->Vptr00 = 0x005f9eb8;
    self->Flag3c = 1;
    gp4::cdecl_<0x00446a60, int>(self->Buffer25c);
    gp4::cdecl_<0x00446a60, int>(self->Buffer260);
    gp4::cdecl_<0x00446a60, int>(self->Buffer19c);
    if (self->Child10 != nullptr) {
        ((DeleteFn)(*(void***)self->Child10)[0])(self->Child10, nullptr, 1);
    }
    self->Flag3c = 0;
    gp4::thiscall_<0x005a83c0, int>(self);
}
GP4_IMPL(0x005b2cd0, FUN_005b2cd0, "thiscall(ptr[0x280]:{0x10:nptr[0x10]:{0:ptr[0x40]:{0:u32{=0x0046b3c0}}}}) -> void")
