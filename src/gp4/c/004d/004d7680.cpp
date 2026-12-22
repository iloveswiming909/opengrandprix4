#include <gp4/gp4.h>

// Releases the members of a renderer-side object: each non-null held object
// is destroyed through its virtual slot +8; the three buffers at +0x248,
// +0x250, +0x254 are first handed to the manager at +0x238 (slot +0x1c),
// then deleted through their scalar deleting destructor (slot 0, flag 1)
// and cleared. Callers read eax: the original leaves the result of the last
// deleting destructor (which a ret-4 stub leaves as the object's vptr), or 0.

struct Vtbl_Simple {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
};

struct Vtbl_Manager {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0c();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1c(void* p);
};

struct Vtbl_Resource {
    virtual int DeletingDtor(int flags);
};

#pragma pack(push, 1)
struct Unknown_4d7680 {
    uint8_t Unknown00[0x208];
    Vtbl_Simple* Ptr208;
    Vtbl_Simple* Ptr20c[6];
    Vtbl_Simple* Ptr224;
    Vtbl_Simple* Ptr228;
    Vtbl_Simple* Ptr22c;
    uint8_t Unknown230[8];
    Vtbl_Manager* Ptr238;
    uint8_t Unknown23c[0xc];
    Vtbl_Resource* Ptr248;
    uint8_t Unknown24c[4];
    Vtbl_Resource* Ptr250;
    Vtbl_Resource* Ptr254;
    uint8_t Unknown258[0x14];
    uint8_t Count26c;
};
#pragma pack(pop)

// FUNCTION: GP4 0x004d7680
int __fastcall FUN_004d7680(Unknown_4d7680* self, void* /*edx*/) {
    if (self->Ptr208 != nullptr) {
        self->Ptr208->Slot08();
    }
    for (int i = 0; i < 6 - self->Count26c; ++i) {
        Vtbl_Simple* p = self->Ptr20c[i];
        if (p != nullptr) {
            p->Slot08();
        }
    }
    if (self->Ptr224 != nullptr) {
        self->Ptr224->Slot08();
    }
    if (self->Ptr228 != nullptr) {
        self->Ptr228->Slot08();
    }
    if (self->Ptr22c != nullptr) {
        self->Ptr22c->Slot08();
    }
    if (self->Ptr248 != nullptr) {
        self->Ptr238->Slot1c(self->Ptr248);
        if (self->Ptr248 != nullptr) {
            self->Ptr248->DeletingDtor(1);
        }
        self->Ptr248 = nullptr;
    }
    if (self->Ptr250 != nullptr) {
        self->Ptr238->Slot1c(self->Ptr250);
        if (self->Ptr250 != nullptr) {
            self->Ptr250->DeletingDtor(1);
        }
        self->Ptr250 = nullptr;
    }
    int result = 0;
    if (self->Ptr254 != nullptr) {
        self->Ptr238->Slot1c(self->Ptr254);
        if (self->Ptr254 != nullptr) {
            result = self->Ptr254->DeletingDtor(1);
        }
        self->Ptr254 = nullptr;
    }
    return result;
}
GP4_IMPL(0x004d7680, FUN_004d7680, "thiscall(ptr[0x274]:{0x208:nptr[0x10]:{0:ptr[0x40]:{8:u32{=0x005cb680}}}, 0x20c*6/4:nptr[0x10]:{0:ptr[0x40]:{8:u32{=0x005cb680}}}, 0x224:nptr[0x10]:{0:ptr[0x40]:{8:u32{=0x005cb680}}}, 0x228:nptr[0x10]:{0:ptr[0x40]:{8:u32{=0x005cb680}}}, 0x22c:nptr[0x10]:{0:ptr[0x40]:{8:u32{=0x005cb680}}}, 0x238:ptr[0x10]:{0:ptr[0x40]:{0x1c:u32{=0x005a8270}}}, 0x248:nptr[0x10]:{0:ptr[0x40]:{0:u32{=0x005a8270}}}, 0x250:nptr[0x10]:{0:ptr[0x40]:{0:u32{=0x005a8270}}}, 0x254:nptr[0x10]:{0:ptr[0x40]:{0:u32{=0x005a8270}}}, 0x26c:u8[0..6]}) -> i32")
