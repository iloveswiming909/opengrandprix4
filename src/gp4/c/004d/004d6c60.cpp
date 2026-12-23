#include <gp4/gp4.h>

struct Vtbl_Manager_4d6c60 {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0c();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1c(void* p);
};

struct Vtbl_Resource_4d6c60 {
    virtual int DeletingDtor(int flags);
};

struct Vtbl_Self_4d6c60 {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0c();
};

#pragma pack(push, 1)
struct Unknown_4d6c60 : Vtbl_Self_4d6c60 {
    uint8_t Unknown04[0x234];
    Vtbl_Manager_4d6c60* Ptr238;
    uint8_t Unknown23c[0x10];
    Vtbl_Resource_4d6c60* Ptr24c;
};
#pragma pack(pop)

// FUNCTION: GP4 0x004d6c60
void __fastcall FUN_004d6c60(Unknown_4d6c60* self, void* /*edx*/) {
    if (self->Ptr24c != nullptr) {
        self->Ptr238->Slot1c(self->Ptr24c);
        if (self->Ptr24c != nullptr) {
            self->Ptr24c->DeletingDtor(1);
        }
        self->Ptr24c = nullptr;
    }
    gp4::thiscall_<0x004d7680, int>(self);
    self->Slot0c();
}
GP4_IMPL(0x004d6c60, FUN_004d6c60, "thiscall(ptr[0x274]:{0:ptr[0x40]:{0xc:u32{=0x005cb680}}, 0x208:nptr[0x10]:{0:ptr[0x40]:{8:u32{=0x005cb680}}}, 0x20c*6/4:nptr[0x10]:{0:ptr[0x40]:{8:u32{=0x005cb680}}}, 0x224:nptr[0x10]:{0:ptr[0x40]:{8:u32{=0x005cb680}}}, 0x228:nptr[0x10]:{0:ptr[0x40]:{8:u32{=0x005cb680}}}, 0x22c:nptr[0x10]:{0:ptr[0x40]:{8:u32{=0x005cb680}}}, 0x238:ptr[0x10]:{0:ptr[0x40]:{0x1c:u32{=0x005a8270}}}, 0x248:nptr[0x10]:{0:ptr[0x40]:{0:u32{=0x005a8270}}}, 0x24c:nptr[0x10]:{0:ptr[0x40]:{0:u32{=0x005a8270}}}, 0x250:nptr[0x10]:{0:ptr[0x40]:{0:u32{=0x005a8270}}}, 0x254:nptr[0x10]:{0:ptr[0x40]:{0:u32{=0x005a8270}}}, 0x26c:u8[0..6]}) -> void")
