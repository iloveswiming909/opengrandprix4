#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005f0e6c {
    uint32_t Vptr00;
    uint8_t Unknown04[8];
    uint32_t Vptr0c;
    uint8_t Unknown10[0x270];
    void** Child280;
    void** Child284;
    void** Child288;
    void** Child28c;
    void** Child290;
    void** Child294;
    uint32_t Unknown298;
    void** Child29c;
};
#pragma pack(pop)

typedef void(__fastcall* DeleteFn)(void* self, void* edx, int flags);

static inline void DeleteChild(void** obj) {
    if (obj != nullptr) {
        ((DeleteFn)(*(void***)obj)[0])(obj, nullptr, 1);
    }
}

// FUNCTION: GP4 0x004ce7c0
void __fastcall FUN_004ce7c0(Unknown_005f0e6c* self) {
    self->Vptr00 = 0x005f0e6c;
    self->Vptr0c = 0x005f0e64;
    DeleteChild(self->Child280);
    DeleteChild(self->Child284);
    DeleteChild(self->Child288);
    DeleteChild(self->Child28c);
    DeleteChild(self->Child290);
    DeleteChild(self->Child294);
    DeleteChild(self->Child29c);
    gp4::thiscall_<0x004d4990, int>(self);
}
GP4_IMPL(0x004ce7c0, FUN_004ce7c0, "thiscall(ptr[0x2c0]:{0x280*6/4:nptr[0x40]:{0:ptr[0x40]:{0:u32{=0x0046b3c0}}}, 0x29c:nptr[0x40]:{0:ptr[0x40]:{0:u32{=0x0046b3c0}}}}) -> void")
