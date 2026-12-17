#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005c7960 {
    uint32_t Count00;
    uint32_t Array04;
    uint32_t Value08;
    uint32_t Value0c;
    uint32_t Value10;
};
#pragma pack(pop)

// Lazily allocates the 0x20-element array of 0x14-byte entries (count stored in front of it) and
// constructs the elements with the vector constructor iterator 0x005dbb2e.
// FUNCTION: GP4 0x005c7960
void __fastcall FUN_005c7960(Unknown_005c7960* self, void* /*edx*/) {
    if (self->Array04 == 0) {
        self->Count00 = 0x20;
        uint32_t* block = gp4::cdecl_<0x00446a40, uint32_t*>(0x284u);
        uint32_t array = 0;
        if (block != nullptr) {
            array = reinterpret_cast<uint32_t>(block + 1);
            *block = 0x20;
            gp4::stdcall_<0x005dbb2e, int32_t>(array, 0x14, 0x20, 0x0050a0a0, 0x005ae990);
        }
        self->Array04 = array;
        self->Value08 = 0;
        self->Value0c = 0;
        self->Value10 = 0;
    }
}
GP4_IMPL(0x005c7960, FUN_005c7960, "thiscall(ptr[0x100]:{4:u32{=0,0,1}}) -> void; allocfail=1")
