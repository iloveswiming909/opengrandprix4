#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_005aa160 {
    const void* Vptr00;
    uint8_t Unknown04[0x8];
    const void* Vptr0C;
    uint8_t Unknown10[0x4];
    void* SlotTable14;
    uint16_t Unknown18;
    uint8_t Unknown1A[0x2];
    void* Owner1C;
    uint32_t Unknown20[6];
    uint16_t Unknown38;
    uint8_t Unknown3A;
    uint8_t Unknown3B;
    uint32_t Unknown3C;
    uint8_t Unknown40[0x4];
    uint32_t Unknown44;
    uint32_t Unknown48;
    uint8_t Unknown4C;
    uint8_t Unknown4D[0x3];
    uint32_t Unknown50;
    uint16_t Unknown54;
    uint8_t Unknown56;
    uint8_t Unknown57;
    uint32_t Unknown58;
    uint8_t Unknown5C;
    uint8_t Unknown5D[0x3];
    uint32_t Unknown60;
    uint32_t Unknown64;
    uint32_t Unknown68;
    uint16_t Unknown6C;
    uint16_t Unknown6E;
    uint16_t Unknown70;
    uint8_t Unknown72;
    uint8_t Unknown73;
    uint16_t Unknown74;
    uint8_t Unknown76;
    uint8_t Unknown77;
    uint32_t Unknown78;
    uint8_t Unknown7C;
    uint8_t Unknown7D;
    uint16_t Unknown7E;
    uint32_t Unknown80;
    uint8_t Unknown84;
    uint8_t Unknown85[0x7];
    uint8_t Unknown8C;
    uint8_t Unknown8D;
    uint8_t Unknown8E;
    uint8_t Unknown8F;
    uint16_t Unknown90[6];
    uint32_t Unknown9C;
    uint16_t UnknownA0;
    uint16_t UnknownA2;
    uint32_t UnknownA4;
    uint32_t UnknownA8;
    uint32_t UnknownAC;
};
#pragma pack(pop)

typedef uint8_t(__fastcall* Unknown_005aa160_OwnerQuery)(void* self, void* edx);

static void* NewParameter(uint32_t id, const char* label) {
    void* mem = gp4::cdecl_<0x00446a40, void*>(0x24u);
    if (mem == nullptr) {
        return nullptr;
    }
    return reinterpret_cast<void*>(gp4::thiscall_<0x005ab4c0, uint32_t>(mem, id, label));
}

// Constructor: base init (0x005ab660), stamps the two vptrs, sets the default fields, asks the owner
// (slot +0xbc) for a byte, then builds a 5-entry slot table and registers five labelled parameters
// (A..E: enable, attenuation, frequency, loop, priority = the byte argument as a float).
// FUNCTION: GP4 0x005aa160
Unknown_005aa160* __fastcall Class_005f9c08_Constructor(Unknown_005aa160* self, void* /*edx*/, uint32_t id, uint32_t value,
                                          void** owner, uint32_t priority) {
    gp4::thiscall_<0x005ab660, uint32_t>(self, id, value);
    self->Vptr00 = GP4_ARRAY(const uint8_t, 0x005f9c08);
    self->Vptr0C = GP4_ARRAY(const uint8_t, 0x005f9c00);
    self->Owner1C = owner;
    self->Unknown3A = 0;
    self->Unknown3B = 0;
    self->Unknown3C = 0;
    self->Unknown48 = 0x15824;
    self->Unknown44 = 0x5609;
    self->Unknown4C = 1;
    self->Unknown50 = 0;
    self->UnknownA8 = 0;
    self->Unknown73 = 0;
    self->UnknownAC = 0;
    self->UnknownA4 = 0;
    self->Unknown38 = 0;
    for (int i = 0; i < 6; ++i) {
        self->Unknown20[i] = 0;
    }
    self->Unknown58 = 0x5622;
    self->Unknown60 = 0x5622;
    self->Unknown5C = 0x10;
    self->Unknown54 = 0xffff;
    self->Unknown56 = 0;
    self->Unknown57 = 0;
    self->Unknown6C = 10000;
    self->Unknown6E = 0;
    self->Unknown72 = 1;
    self->Unknown74 = 0;
    self->Unknown76 = 0;
    self->Unknown78 = 3;
    self->Unknown7C = 0;
    self->Unknown7D = 0;
    self->Unknown7E = 0;
    self->Unknown80 = 0;
    self->Unknown84 = 0;
    Unknown_005aa160_OwnerQuery query =
        reinterpret_cast<Unknown_005aa160_OwnerQuery>(static_cast<void**>(*owner)[0xbc / 4]);
    self->Unknown8E = query(owner, nullptr);
    self->Unknown8D = 0;
    for (int i = 0; i < 6; ++i) {
        self->Unknown90[i] = 10000;
    }
    self->Unknown70 = 0xffff;
    self->Unknown64 = 0x42c80000;
    self->Unknown68 = 0x4b189680;
    self->Unknown18 = 0;

    void* mem = gp4::cdecl_<0x00446a40, void*>(0x10u);
    self->SlotTable14 = mem != nullptr ? reinterpret_cast<void*>(gp4::thiscall_<0x005ac700, uint32_t>(mem, 5u)) : nullptr;

    void* param = NewParameter(10000, GP4_ARRAY(const char, 0x009eceb8));
    gp4::thiscall_<0x005ab5c0, uint32_t>(param, 0);
    gp4::thiscall_<0x005ac750, int32_t>(self->SlotTable14, param, 0);

    param = NewParameter(0x2711, GP4_ARRAY(const char, 0x009ecea0));
    gp4::thiscall_<0x005ab5e0, uint32_t>(param, 0.0f);
    gp4::thiscall_<0x005ac750, int32_t>(self->SlotTable14, param, 1);

    param = NewParameter(0x2712, GP4_ARRAY(const char, 0x009ece88));
    gp4::thiscall_<0x005ab5e0, uint32_t>(param, 0.0f);
    gp4::thiscall_<0x005ac750, int32_t>(self->SlotTable14, param, 2);

    param = NewParameter(0x2713, GP4_ARRAY(const char, 0x009ece74));
    gp4::thiscall_<0x005ab5c0, uint32_t>(param, 0);
    gp4::thiscall_<0x005ac750, int32_t>(self->SlotTable14, param, 3);

    param = NewParameter(0x2714, GP4_ARRAY(const char, 0x009ece5c));
    gp4::thiscall_<0x005ab5e0, uint32_t>(param, static_cast<float>(static_cast<int32_t>(priority & 0xff)));
    gp4::thiscall_<0x005ac750, int32_t>(self->SlotTable14, param, 4);

    self->Unknown9C = 0x3f800000;
    self->UnknownA0 = 0;
    self->UnknownA2 = 0;
    self->Unknown8C = 0xff;
    return self;
}
GP4_IMPL(0x005aa160, Class_005f9c08_Constructor, "thiscall(ptr[0xb8]:bytes, i32, i32, ptr[8]:{0:ptr[0xc8]:{0xbc:u32{=0x005cb680}}}, i32{=0,1,5,0x1ff}) -> u32")
