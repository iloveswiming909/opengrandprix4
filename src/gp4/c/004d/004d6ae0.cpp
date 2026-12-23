#include <gp4/gp4.h>

struct Unknown_004d6ae0_Device;
typedef void(__fastcall* Unknown_004d6ae0_Slot)(Unknown_004d6ae0_Device* self, void* edx);

#pragma pack(push, 1)
struct Unknown_004d6ae0_Device {
    const Unknown_004d6ae0_Slot* Vtable00;
    uint8_t Unknown04[4];
    void* Member08;
};
struct Unknown_004d6ae0_List {
    uint8_t Unknown00[4];
    uint16_t Count04;
};
struct Unknown_004d6ae0_Flag {
    uint8_t Unknown00[0x98];
    uint8_t Flag98;
};
struct Unknown_004d6ae0_Parts {
    uint8_t Unknown00[0x68];
    Unknown_004d6ae0_Flag* Flag68;
    void* Child6c;
};
struct Unknown_004d6ae0 {
    uint8_t Unknown00[4];
    uint8_t Done04;
    uint8_t Unknown05[0x21f];
    Unknown_004d6ae0_Parts* Parts224;
    uint8_t Unknown228[0x10];
    Unknown_004d6ae0_Device* Device238;
    uint8_t Unknown23c[0xc];
    Unknown_004d6ae0_List* List248;
};
#pragma pack(pop)

// Runs 0x005a78a0 for each index below the list count on the device's member, clears the flag byte and runs
// 0x004ce290 on the parts' children, calls the device's virtual slot +0x140 and sets the byte at +4.
// FUNCTION: GP4 0x004d6ae0
void __fastcall FUN_004d6ae0(Unknown_004d6ae0* self) {
    if (self->List248 != nullptr) {
        for (int i = 0; static_cast<uint16_t>(i) < self->List248->Count04; ++i) {
            gp4::thiscall_<0x005a78a0, int>(self->Device238->Member08, i);
        }
    }
    if (self->Parts224 != nullptr) {
        Unknown_004d6ae0_Flag* flag = self->Parts224->Flag68;
        if (flag != nullptr) {
            flag->Flag98 = 0;
        }
        void* child = self->Parts224->Child6c;
        if (child != nullptr) {
            gp4::thiscall_<0x004ce290, void>(child);
        }
    }
    Unknown_004d6ae0_Device* device = self->Device238;
    if (device != nullptr) {
        device->Vtable00[0x50](device, nullptr);
    }
    self->Done04 = 1;
}
GP4_IMPL(0x004d6ae0, FUN_004d6ae0, "thiscall(ptr[0x250]:{0x224:nptr[0x80]:{0x68:nptr[0xa0]:bytes, 0x6c:nptr[0x3e0]:{0x58:nptr[0x80]:{0x74:nptr[0x240]:{0x238:ptr[0x100]:{0:ptr[0x100]:{0xd8:u32{=0x005a85e0}}, 0xb8:u32}}}, 0x3c8:u32, 0x3cc:u8{0,1,2}}}, 0x238:ptr[0x40]:{0:ptr[0x148]:{0x140:u32{=0x005cb680}}, 8:ptr[0x10]:{4:nptr[0x20]:{8:ptr[0x20]:{0:u32{=0x005f9a10}, 6:u16[0..3], 8:ptr[0x10]:{0*4/4:nptr[0xb0]:{0x1c:ptr[0x230]:{0:ptr[0x100]:{0x24:u32{=0x005a8310}}}, 0x3a:u8, 0x54:i16{=-1,0,1,2,0x7f,0x80,-2}, 0x57:u8{=0,1}}}, 0xc:ptr[8]:bytes}}}}, 0x248:nptr[0x10]:{4:u16{=0,1,2,3}}}) -> void")
