#include <gp4/gp4.h>

#pragma pack(push, 1)
// One entry of the option table at 0x0066a6b0 (same 12-byte layout 0x00503f70 uses): the setting id,
// the game variable it mirrors and how that variable is stored
// (Kind: 1/2/4/6/0xd dword, 3 narrow the text into 0x0082811f, 5/0xb byte, 0xc word).
struct Unknown_00503e40_Binding {
    uint32_t Id;
    uint8_t* Value;
    uint32_t Kind;
};
#pragma pack(pop)

// For each of the nine setting ids {0x5a..0x53, 0x2c7} it walks the option table looking for the
// entry whose id is 0x2c7; when found and the settings type of id 0x2c7 allows it, `text` is stored
// into the entry's game variable with the entry's kind (or narrowed into 0x0082811f for kind 3), then
// the id and `text` are pushed to 0x005b4af0. Returns the eax that last call leaves.
// FUNCTION: GP4 0x00503e40
int32_t __cdecl Options_SetBoundText(uint16_t* text) {
    const uint32_t ids[9] = {0x5a, 0x59, 0x58, 0x57, 0x56, 0x55, 0x54, 0x53, 0x2c7};
    gp4::Regs c = {};
    for (int i = 0; i < 9; ++i) {
        Unknown_00503e40_Binding* entry = &GP4_GLOBAL(Unknown_00503e40_Binding, 0x0066a6b0);
        while (entry->Id != 0) {
            if (entry->Id == 0x2c7) {
                if (entry->Id == 0 || entry == reinterpret_cast<Unknown_00503e40_Binding*>(0xffffffffu)) {
                    break;
                }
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
                        *reinterpret_cast<uint32_t*>(entry->Value) = reinterpret_cast<uint32_t>(text);
                        break;
                    case 3:
                        gp4::stdcall_<0x004fdca0, void>(text, GP4_ARRAY(char, 0x0082811f), 0x40);
                        break;
                    case 5:
                    case 0xb:
                        *entry->Value = (uint8_t)(uintptr_t)text;
                        break;
                    case 0xc:
                        *reinterpret_cast<uint16_t*>(entry->Value) = (uint16_t)(uintptr_t)text;
                        break;
                    default:
                        break;
                    }
                    break;
                case 3:
                    gp4::stdcall_<0x004fdca0, void>(text, GP4_ARRAY(char, 0x0082811f), 0x40);
                    break;
                default:
                    break;
                }
                break;
            }
            ++entry;
        }
        c.eax = ids[i];
        const uint32_t args[2] = {ids[i], reinterpret_cast<uint32_t>(text)};
        gp4::call_regs_cdecl(0x005b4af0, c, args);
    }
    return (int32_t)c.eax;
}
GP4_IMPL(0x00503e40, Options_SetBoundText, "cdecl(ptr[0x80]:u16{=0,0x0a,0x01,0x1f,0x20,0x41,0x61,0x7f,0x80,0xff,0x141,0xff00}) -> i32; gfields={0x0066a6b0:u32{=0x2c7,0x2c7,0x2c7,0x2c7,0x2c7,0x2c7,0x2c7,0,0x9999,0x9999}, 0x0066a6b4:ptr[8]:bytes, 0x0066a6b8:u32{=0,1,3,5,0xc,0xd,0xe}, 0x0066a6bc:u32{=0,0,0x2c7,0x9999}, 0x0066a6c0:ptr[8]:bytes, 0x0066a6c4:u32{=0,1,3,5,0xc,0xd,0xe}, 0x0066a6c8:u32{=0}, 0x00b2dd0c:nptr[0x100]:bytes, 0x00b471c4:ptr[0xb40]:{0xb2c:nptr[0x60]:{0:u32{=0x005fa5b8}, 4:u32{=0,1,2,3,4,5,6,7}, 8:i32[0..7], 0x18:i32[0..8], 0x20:i32[-1..4], 0x24:ptr[0x40]:bytes, 0x28:ptr[0x20]:u32{=0,1,2,3,4,5,6,7}}}}")
