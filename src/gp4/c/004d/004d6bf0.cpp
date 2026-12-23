#include <gp4/gp4.h>

struct Vtbl_Loader_4d6bf0 {
    virtual void Slot00();
    virtual int Load(void* context, const char* path);
};

struct Holder_4d6bf0 {
    uint32_t Unknown00;
    int Value04;
};

#pragma pack(push, 1)
struct Vtbl_Manager_4d6bf0 {
    void** Vtable;
    uint8_t Unknown04[4];
    Holder_4d6bf0* Holder08;
    uint8_t Unknown0c[4];
    Vtbl_Loader_4d6bf0* Mixer10;
};

struct Unknown_4d6bf0 : Vtbl_Loader_4d6bf0 {
    uint8_t Unknown04[0x230];
    int Flag234;
    Vtbl_Manager_4d6bf0* Manager238;
    uint8_t Unknown23c[0x10];
    int Sound24c;
};
#pragma pack(pop)

typedef void (__fastcall *Slot140_4d6bf0)(Vtbl_Manager_4d6bf0* self, void* edx);

// Reloads the menu sound bank and the menu mix when the object is active.
// FUNCTION: GP4 0x004d6bf0
void __fastcall FUN_004d6bf0(Unknown_4d6bf0* self, void* /*edx*/) {
    if (self->Flag234 != 0) {
        reinterpret_cast<Slot140_4d6bf0>(self->Manager238->Vtable[0x140 / 4])(self->Manager238, nullptr);
        gp4::thiscall_<0x004d7680, int>(self);
        int sound = self->Load(GP4_ARRAY(uint8_t, 0x009fb2d4), GP4_ARRAY(const char, 0x00660514));
        self->Sound24c = sound;
        self->Manager238->Holder08->Value04 = sound;
        if (self->Manager238 != nullptr) {
            self->Manager238->Mixer10->Load(GP4_ARRAY(uint8_t, 0x009fb2d4), GP4_ARRAY(const char, 0x00660500));
        }
    }
}
GP4_IMPL(0x004d6bf0, FUN_004d6bf0, "thiscall(ptr[0x274]:{0:ptr[0x10]:{4:u32{=0x005a82a0}}, 0x208:nptr[0x10]:{0:ptr[0x40]:{8:u32{=0x005cb680}}}, 0x20c*6/4:nptr[0x10]:{0:ptr[0x40]:{8:u32{=0x005cb680}}}, 0x224:nptr[0x10]:{0:ptr[0x40]:{8:u32{=0x005cb680}}}, 0x228:nptr[0x10]:{0:ptr[0x40]:{8:u32{=0x005cb680}}}, 0x22c:nptr[0x10]:{0:ptr[0x40]:{8:u32{=0x005cb680}}}, 0x234:u32{=0,1,7}, 0x238:ptr[0x20]:{0:ptr[0x148]:{0x1c:u32{=0x005a8270}, 0x140:u32{=0x005cb680}}, 8:ptr[0x10]:bytes, 0x10:ptr[0x10]:{0:ptr[0x10]:{4:u32{=0x005a82a0}}}}, 0x248:nptr[0x10]:{0:ptr[0x40]:{0:u32{=0x005a8270}}}, 0x250:nptr[0x10]:{0:ptr[0x40]:{0:u32{=0x005a8270}}}, 0x254:nptr[0x10]:{0:ptr[0x40]:{0:u32{=0x005a8270}}}, 0x26c:u8[0..6]}) -> void")
