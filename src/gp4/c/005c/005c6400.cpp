#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005c6400 {
    uint8_t Unknown00[0x104];
    void* List104;
    uint8_t Unknown108[0x1dc];
    uint8_t Slots2e4[9 * 0xc];
};
#pragma pack(pop)

// Walks the singly linked list at +0x104 (next pointer at +0x3c), calling 0x005c47c0 and the empty routine 0x005ae990
// on every node and then freeing it with 0x00446a60; clears the head and calls 0x005c4d00 on the nine 0xc-byte slots
// starting at +0x2e4.
// FUNCTION: GP4 0x005c6400
void __fastcall FUN_005c6400(Unknown_005c6400* self, void* /*edx*/) {
    uint8_t* node = (uint8_t*)self->List104;
    while (node != nullptr) {
        gp4::thiscall_<0x005c47c0, void>(node);
        uint8_t* next = *(uint8_t**)(node + 0x3c);
        gp4::cdecl_<0x005ae990, void>();
        gp4::cdecl_<0x00446a60, int>(node);
        node = next;
    }
    self->List104 = nullptr;
    uint8_t* slot = self->Slots2e4;
    for (int i = 9; i != 0; --i) {
        gp4::thiscall_<0x005c4d00, void>(slot);
        slot += 0xc;
    }
}
#define P_ "nptr[0x40]:{0:ptr[0x40]:{0:u32{=0x0046b3c0}, 0x1c:u32{=0x005cb680}}}"
GP4_IMPL(0x005c6400, FUN_005c6400, "thiscall(ptr[0x400]:{0x104:nptr[0x80]:{0:nptr[0x80]:{8:u32{=0}}, 0x3c:nptr[0x80]:{0:nptr[0x80]:{8:u32{=0}}, 0x3c:u32{=0}}}, 0x2e4:" P_ ", 0x2e8:" P_ ", 0x2f0:" P_ ", 0x2f4:" P_ ", 0x2fc:" P_ ", 0x300:" P_ ", 0x308:" P_ ", 0x30c:" P_ ", 0x314:" P_ ", 0x318:" P_ ", 0x320:" P_ ", 0x324:" P_ ", 0x32c:" P_ ", 0x330:" P_ ", 0x338:" P_ ", 0x33c:" P_ ", 0x344:" P_ ", 0x348:" P_ "}) -> void; globals=layout=d3ddev_00b2e808; comfail=off")
