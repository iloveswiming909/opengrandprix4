#include <gp4/gp4.h>

#pragma pack(push, 1)
// One menu-variable binding: the setting id, the game variable it mirrors and how that
// variable is stored (Kind: 1/2/4/6/0xd dword, 3 narrowed into 0x0082811f, 5/0xb byte, 0xc word).
struct Unknown_00503d50_Binding {
    uint32_t Id;
    uint8_t* Value;
    uint32_t Kind;
};
#pragma pack(pop)

// Stores *value into the binding's game variable when the setting type of entry->Id allows it:
// for types 1/2/4/5/6 the entry's kind picks a dword, byte or word store, or narrows *value as a
// wide string into 0x0082811f for kind 3; type 3 always narrows. Always returns 1.
// FUNCTION: GP4 0x00503d50
int32_t __stdcall MenuVarTbl_StoreValueToVar(Unknown_00503d50_Binding* entry, void* value) {
    const uint32_t type = gp4::cdecl_<0x005b4d60, uint32_t>((int32_t)entry->Id);
    switch (type) {
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
        switch (entry->Kind) {
        case 1:
        case 2:
        case 4:
        case 6:
        case 0xd:
            *reinterpret_cast<uint32_t*>(entry->Value) = *reinterpret_cast<uint32_t*>(value);
            break;
        case 3:
            gp4::stdcall_<0x004fdca0, void>(*reinterpret_cast<uint16_t**>(value), GP4_ARRAY(char, 0x0082811f), 0x40);
            break;
        case 5:
        case 0xb:
            *entry->Value = *reinterpret_cast<uint8_t*>(value);
            break;
        case 0xc:
            *reinterpret_cast<uint16_t*>(entry->Value) = *reinterpret_cast<uint16_t*>(value);
            break;
        }
        break;
    case 3:
        gp4::stdcall_<0x004fdca0, void>(*reinterpret_cast<uint16_t**>(value), GP4_ARRAY(char, 0x0082811f), 0x40);
        break;
    }
    return 1;
}
GP4_IMPL(0x00503d50, MenuVarTbl_StoreValueToVar, "stdcall(ptr[0x10]:{0:i32[0..7], 4:ptr[0x40]:bytes, 8:u32{=1,2,3,4,5,6,0xb,0xc,0xd}}, ptr[0x10]:{0:ptr[0x80]:u16{=0,0x0a,0x01,0x1f,0x20,0x41,0x61,0x7f,0x80,0xff,0x141,0xff00}}) -> i32; globals=fuzz:i32; gfields={0x00b2dd0c:nptr[0x40]:bytes, 0x00b471c4:ptr[0x100]:{0x10*8/4:nptr[0x40]:{4:u32{=0,1,2,3,4,5,6,7}}}}")
