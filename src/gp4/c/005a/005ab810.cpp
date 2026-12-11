#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005f9c2c {
    uint32_t Vptr00;
    uint8_t Unknown04[8];
    uint32_t Vptr0c;
    uint8_t Unknown10[4];
    void** Table14;
    uint32_t Unknown18;
    void** Object1c;
};
#pragma pack(pop)

typedef void(__fastcall* DeleteFn)(void* self, void* edx, int flags);

static inline void CallSlot(void** obj, int byteOffset) {
    DeleteFn fn = *(DeleteFn*)((uint8_t*)(*(void***)obj) + byteOffset);
    fn(obj, nullptr, 1);
}

// FUNCTION: GP4 0x005ab810
void __fastcall FUN_005ab810(Unknown_005f9c2c* self) {
    self->Vptr00 = 0x005f9c2c;
    self->Vptr0c = 0x005f9c24;
    if (self->Object1c != nullptr) {
        CallSlot(self->Object1c, 0x2c);
    }
    if (self->Table14 != nullptr) {
        uint16_t count;
        gp4::thiscall_<0x005ac790, int>(self->Table14, &count);
        for (uint16_t i = 0; i < count; i++) {
            void** item;
            gp4::thiscall_<0x005ac770, int>(self->Table14, (int)i, &item);
            if (item != nullptr) {
                CallSlot(item, 0);
            }
        }
        if (self->Table14 != nullptr) {
            CallSlot(self->Table14, 0x2c);
        }
        self->Table14 = nullptr;
    }
    gp4::thiscall_<0x005b2280, void>(self);
}
GP4_IMPL(0x005ab810, FUN_005ab810, "thiscall(ptr[0x30]:{0x14:nptr[0x20]:{0:u32{=0x005f9c4c}, 4:u16[0..3], 6:u16[0..8], 8:ptr[0x40]:{0*4/4:nptr[0x10]:{0:ptr[0x40]:{0:u32{=0x0046b3c0}}}, 4:nptr[0x10]:{0:ptr[0x40]:{0:u32{=0x0046b3c0}}}, 8:nptr[0x10]:{0:ptr[0x40]:{0:u32{=0x0046b3c0}}}, 0xc:nptr[0x10]:{0:ptr[0x40]:{0:u32{=0x0046b3c0}}}, 0x10:nptr[0x10]:{0:ptr[0x40]:{0:u32{=0x0046b3c0}}}}, 0xc:ptr[0x20]:bytes}, 0x1c:nptr[0x10]:{0:ptr[0x40]:{0x2c:u32{=0x0046b3c0}}}}) -> void")
