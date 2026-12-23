#include <gp4/gp4.h>
#include <string.h>

#pragma pack(push, 1)
struct Guid {
    uint32_t Data[4];
};
// DPCOMPOUNDADDRESSELEMENT.
struct AddressElement {
    Guid DataType;
    uint32_t DataSize;
    const void* Data;
};
#pragma pack(pop)

typedef void*(__stdcall* GlobalAlloc_t)(uint32_t flags, uint32_t bytes);
typedef int32_t(__stdcall* CreateCompoundAddress_t)(void* self, const AddressElement* elements, uint32_t count,
                                                    void* address, uint32_t* size);

// Fills the DirectPlay compound address elements at 0x00ae6b00 for the selected connection type, asks the
// lobby object at 0x00b1bb48 (vtable slot +0x38) for the address size, allocates it and builds the address.
// FUNCTION: GP4 0x00507000
int __cdecl FUN_00507000() {
    AddressElement* const elements = GP4_ARRAY(AddressElement, 0x00ae6b00);
    uint32_t count = 0;

    elements[0].DataType = GP4_GLOBAL(Guid, 0x005f6320);
    elements[0].DataSize = 0x10;
    elements[0].Data = &GP4_ARRAY(Guid, 0x00b1b828)[GP4_GLOBAL(uint32_t, 0x007ab4b4)];

    uint32_t baudRates[4] = {9600, 19200, 38400, 57600};

    switch (GP4_GLOBAL(uint32_t, 0x007ab4b4)) {
    case 0:
        GP4_ARRAY(uint32_t, 0x0066d0a0)[0] = GP4_GLOBAL(uint32_t, 0x007ab4a8) + 1;
        GP4_ARRAY(uint32_t, 0x0066d0a0)[1] = baudRates[GP4_GLOBAL(uint32_t, 0x007ab4ac)];
        elements[1].DataType = GP4_GLOBAL(Guid, 0x005f62e0);
        elements[1].DataSize = 0x14;
        elements[1].Data = &GP4_ARRAY(uint32_t, 0x0066d0a0)[0];
        count = 2;
        break;
    case 1: {
        GP4_ARRAY(uint32_t, 0x0066d0a0)[0] = GP4_GLOBAL(uint32_t, 0x007ab4a8) + 1;
        GP4_ARRAY(uint32_t, 0x0066d0a0)[1] = baudRates[GP4_GLOBAL(uint32_t, 0x007ab4ac)];
        const char* modem = reinterpret_cast<const char*>(gp4::cdecl_<0x0054e56b, uint32_t>());
        elements[1].DataType = GP4_GLOBAL(Guid, 0x005f6300);
        elements[1].DataSize = strlen(modem);
        elements[1].Data = modem;
        elements[2].DataType = GP4_GLOBAL(Guid, 0x005f6310);
        if (GP4_GLOBAL(uint8_t, 0x007ab1a0)) {
            elements[2].DataSize = 0;
            elements[2].Data = nullptr;
        } else {
            elements[2].DataSize = strlen(GP4_ARRAY(const char, 0x007ab4cc));
            elements[2].Data = GP4_ARRAY(const char, 0x007ab4cc);
        }
        count = 3;
        break;
    }
    case 2:
        count = 1;
        break;
    case 3:
        if (GP4_GLOBAL(uint8_t, 0x007ab1a0)) {
            elements[1].DataType = GP4_GLOBAL(Guid, 0x005f62f0);
            elements[1].DataSize = strlen(GP4_ARRAY(const char, 0x007aafea));
            elements[1].Data = GP4_ARRAY(const char, 0x007aafea);
        } else {
            elements[1].DataType = GP4_GLOBAL(Guid, 0x005f62f0);
            elements[1].DataSize = 0;
            elements[1].Data = nullptr;
        }
        count = 2;
        break;
    }

    void* lobby = GP4_GLOBAL(void*, 0x00b1bb48);
    uint32_t size = 0;
    reinterpret_cast<CreateCompoundAddress_t>((*reinterpret_cast<void***>(lobby))[0x38 / 4])(lobby, elements, count,
                                                                                             nullptr, &size);
    void* address = GP4_IAT(GlobalAlloc_t, 0x005f0248)(0, size);
    GP4_GLOBAL(void*, 0x00b1bb58) = address;
    if (!address) {
        return 0;
    }
    lobby = GP4_GLOBAL(void*, 0x00b1bb48);
    return reinterpret_cast<CreateCompoundAddress_t>((*reinterpret_cast<void***>(lobby))[0x38 / 4])(
               lobby, elements, count, address, &size) == 0;
}
GP4_IMPL(0x00507000, FUN_00507000, "cdecl() -> i32; gfields={0x007ab4b4:u32{=0,1,2,3,4}, 0x007ab4ac:u32{=0,1,2,3}, 0x007ab4a8:u32[0..3], 0x007ab1a0:u8{=0,1}, 0x007ab4cc*8/1:u8{=0,0x31,0x2e}, 0x007ab4d4:u8{=0}, 0x007ab4b0:u32{=0,1}, 0x00838756*2/4:ptr[0x10]:{0*8/1:u8{=0,0x41}}, 0x00b1bb48:ptr[4]:{0:ptr[0x40]:{0x38:u32{=0x005b7bf0}}}, 0x00b47670:u32[0..0xff]}")
