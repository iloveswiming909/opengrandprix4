#include <gp4/gp4.h>
#include <gp4/types/Class_005f0f38.h>

typedef int32_t(__thiscall* BankGet_t)(void* bank, uint32_t index, void** out, uint8_t* extra);
typedef void(__thiscall* ChildCall_t)(void* child);

// Releases/updates every child of the bank at +0x54: after 0x005ae990, asks the bank (virtual slot 8) for
// child i and calls the child's virtual slot 0xc when one is returned. Returns 0.
// FUNCTION: GP4 0x004d4a60
int32_t __fastcall FUN_004d4a60(Class_005f0f38* self, void* /*edx*/) {
    gp4::cdecl_<0x005ae990, void>();
    void* bank = self->table_054;
    uint16_t i = 0;
    if (*(uint16_t*)((uint8_t*)bank + 4) != 0) {
        do {
            void* child = nullptr;
            uint8_t extra[2];
            (*(BankGet_t**)bank)[2](bank, i, &child, extra);
            if (child != nullptr) {
                (*(ChildCall_t**)child)[3](child);
            }
            bank = self->table_054;
            i++;
        } while (i < *(uint16_t*)((uint8_t*)bank + 4));
    }
    return 0;
}
GP4_IMPL(0x004d4a60, FUN_004d4a60, "thiscall(ptr[0x60]:{0x54:ptr[0x20]:{0:u32{=0x005f9c4c}, 4:u16[0..3], 6:u16[0..8], 8:ptr[0x40]:{0*8/4:nptr[0x100]:{0:ptr[0x20]:{0xc:u32{=0x005cb680}}}}, 0xc:ptr[0x20]:bytes}}) -> i32")
