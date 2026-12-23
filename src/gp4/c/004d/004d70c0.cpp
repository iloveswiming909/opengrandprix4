#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Object_4d70c0 { void** Vtable00; uint8_t Unknown04[4]; void* Sound08; };
struct Flags_4d70c0 { uint8_t Unknown00[9]; uint8_t Flag09; uint8_t Flag0a; uint8_t Unknown0b[2]; uint8_t Flag0d; };
struct Unknown_4d70c0 {
    uint8_t Unknown00[0x10];
    uint16_t Ids10[6];
    uint8_t Unknown1c[0x1ec];
    Object_4d70c0* Ptr208;
    Object_4d70c0* Ptr20c[6];
    Object_4d70c0* Ptr224;
    Object_4d70c0* Ptr228;
    Object_4d70c0* Ptr22c;
    uint8_t Unknown230[8];
    Object_4d70c0* Device238;
    uint8_t Unknown23c[0x24];
    Flags_4d70c0* Flags260;
    uint8_t Unknown264[8];
    uint8_t Count26c;
};
#pragma pack(pop)

typedef void(__fastcall* Method0)(Object_4d70c0* self, void* edx);
typedef void(__fastcall* Method1)(Object_4d70c0* self, void* edx, float value);
typedef void(__fastcall* Method2)(Object_4d70c0* self, void* edx, int32_t first, int32_t second);

static __forceinline void Call0_4d70c0(Object_4d70c0* object, int offset) {
    reinterpret_cast<Method0>(object->Vtable00[offset / 4])(object, 0);
}

// FUNCTION: GP4 0x004d70c0
void __fastcall FUN_004d70c0(Unknown_4d70c0* self, void* /*edx*/) {
    void* sound = self->Device238->Sound08;
    int32_t id = 0x7f;
    uint16_t* slot = self->Ids10;
    do {
        *slot = static_cast<uint16_t>(id);
        gp4::thiscall_<0x005a7640, int32_t>(sound, id, 10000);
        gp4::thiscall_<0x005a75c0, int32_t>(sound, static_cast<uint32_t>(*slot), 0x41200000, 0x4b989680);
        gp4::thiscall_<0x005a7820, int32_t>(sound, id, 5);
        slot++;
        id++;
    } while (static_cast<uint16_t>(id - 0x7f) < 6);
    gp4::thiscall_<0x005a7820, int32_t>(sound, 0x95, 4);
    gp4::thiscall_<0x005a7820, int32_t>(sound, 0x96, 4);
    gp4::thiscall_<0x005a7820, int32_t>(sound, 0x97, 4);

    if (self->Flags260 != 0 && self->Device238 != 0) {
        Call0_4d70c0(self->Device238, 0xb4);
        if (self->Flags260->Flag0d != 0) {
            reinterpret_cast<Method2>(self->Device238->Vtable00[0xe4 / 4])(self->Device238, 0, 4, 2);
            Call0_4d70c0(self->Device238, 0x170);
            if (self->Flags260->Flag09 != 0) {
                Call0_4d70c0(self->Device238, 0xb8);
            }
        } else {
            Call0_4d70c0(self->Device238, 0x16c);
            reinterpret_cast<Method2>(self->Device238->Vtable00[0xe4 / 4])(self->Device238, 0, 1, 2);
        }
        if (self->Flags260->Flag0a != 0) {
            Call0_4d70c0(self->Device238, 0x168);
        } else {
            Call0_4d70c0(self->Device238, 0x164);
        }
    }

    if (self->Ptr208 != 0) {
        Call0_4d70c0(self->Ptr208, 4);
    }
    for (uint16_t i = 0; i < 6 - self->Count26c; i++) {
        if (self->Ptr20c[i] != 0) {
            Call0_4d70c0(self->Ptr20c[i], 4);
        }
    }
    if (self->Ptr224 != 0) {
        Call0_4d70c0(self->Ptr224, 4);
    }
    if (self->Ptr228 != 0) {
        Call0_4d70c0(self->Ptr228, 4);
    }
    if (self->Ptr22c != 0) {
        Call0_4d70c0(self->Ptr22c, 4);
    }
    reinterpret_cast<Method1>(self->Device238->Vtable00[0x154 / 4])(self->Device238, 0, 1.0f);
    gp4::thiscall_<0x004d80e0, int32_t>(self);
}
GP4_IMPL(0x004d70c0, FUN_004d70c0, "thiscall(ptr[0x280]:{0x208:nptr[8]:{0:ptr[8]:{4:u32{=0x005cb680}}}, 0x20c*6/4:nptr[8]:{0:ptr[8]:{4:u32{=0x005cb680}}}, 0x224:nptr[8]:{0:ptr[8]:{4:u32{=0x005cb680}}}, 0x228:nptr[8]:{0:ptr[8]:{4:u32{=0x005cb680}}}, 0x22c:nptr[8]:{0:ptr[8]:{4:u32{=0x005cb680}}}, 0x238:ptr[0x10]:{0:ptr[0x180]:{0xb4:u32{=0x005cb680}, 0xb8:u32{=0x005cb680}, 0xe4:u32{=0x005a82a0}, 0x154:u32{=0x0046b3c0}, 0x164:u32{=0x005cb680}, 0x168:u32{=0x005cb680}, 0x16c:u32{=0x005cb680}, 0x170:u32{=0x005cb680}}, 8:ptr[0x10]:{4:nptr[0x20]:{8:ptr[0x20]:{0:u32{=0x005f9a10}, 6:u16{=0,0x80,0x96,0x100}, 8:ptr[0x268]:{0x1fc*6/4:nptr[0x100]:{0x14:ptr[0x20]:{0:u32{=0x005f9c4c}, 6:u16{=8}, 8:ptr[0x40]:{0x10:nptr[0x100]:bytes}, 0xc:ptr[0x20]:bytes}, 0x1c:ptr[0x10]:{0:ptr[0x140]:{0x40:u32{=0x005a8350}, 0xd0:u32{=0x005bc6e0}, 0x134:u32{=0x005a9d40}}}, 0x54:u16, 0x56:u8{0,1}, 0x70:u16{=0,1,2,0xffff}}, 0x254*3/4:nptr[0x100]:{0x14:ptr[0x20]:{0:u32{=0x005f9c4c}, 6:u16{=8}, 8:ptr[0x40]:{0x10:nptr[0x100]:bytes}, 0xc:ptr[0x20]:bytes}}}, 0xc:ptr[0x200]:bytes}}}}, 0x244:ptr[0x18]:{0x14:u32{=0}}, 0x260:nptr[0x10]:{9:u8{=0,1}, 0xa:u8{=0,1}, 0xd:u8{=0,1}}, 0x26c:u8[0..7]}) -> void")
