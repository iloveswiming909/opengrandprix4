#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Link_005b6fc0 {
    uint8_t Unknown00[0xc];
    Link_005b6fc0* Next0c;
    uint8_t Unknown10[0x18];
    int32_t Value28;
    uint8_t Unknown2c[0x20];
    int32_t Value4c;
};
struct Head_005b6fc0 {
    uint8_t Unknown00[0x18];
    Link_005b6fc0* First18;
};
struct Unknown_005b6fc0 {
    uint8_t Unknown00[0x26c8];
    Head_005b6fc0* Head26c8;
};
#pragma pack(pop)

// Copies the +0x4c and +0x28 values of every node on the list reached through +0x26c8 -> +0x18 (next at +0xc)
// into the zero-terminated tables 0x00b473c8 / 0x00b471c8 and sets the byte flag 0x00b47608.
// eax is always 0 on return.
// FUNCTION: GP4 0x005b6fc0
int32_t __fastcall FUN_005b6fc0(Unknown_005b6fc0* self, void* /*edx*/) {
    int32_t n = 0;
    Head_005b6fc0* head = self->Head26c8;
    if (head != nullptr) {
        Link_005b6fc0* node = head->First18;
        if (node != nullptr) {
            do {
                GP4_ARRAY(int32_t, 0x00b473c8)[n] = node->Value4c;
                GP4_ARRAY(int32_t, 0x00b471c8)[n] = node->Value28;
                node = node->Next0c;
                n++;
            } while (node != nullptr);
        }
        GP4_ARRAY(int32_t, 0x00b473c8)[n] = 0;
        GP4_ARRAY(int32_t, 0x00b471c8)[n] = 0;
    }
    GP4_GLOBAL(uint8_t, 0x00b47608) = 1;
    return 0;
}
GP4_IMPL(0x005b6fc0, FUN_005b6fc0, "thiscall(ptr[0x26d0]:{0x26c8:nptr[0x20]:{0x18:nptr[0x60]:{0xc:nptr[0x60]:{0xc:nptr[0x60]:{0xc:u32{=0}}}}}}) -> i32")
