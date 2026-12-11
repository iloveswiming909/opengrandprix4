#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004d1430 {
    uint8_t Unknown00[0x74];
    uint8_t* Sub74;
};
#pragma pack(pop)

// FUNCTION: GP4 0x004d1430
int __fastcall FUN_004d1430(Unknown_004d1430* self) {
    int16_t* entry = *(int16_t**)(self->Sub74 + 0x25c);
    if (entry == nullptr) {
        return 1;
    }
    for (int i = 8; i != 0; i--) {
        if (*entry != 0) {
            gp4::thiscall_<0x004d1470, int>(self, entry);
        }
        entry += 0xe;
    }
    return 0;
}
GP4_IMPL(0x004d1430, FUN_004d1430, "thiscall(ptr[0x80]:{0x74:ptr[0x270]:{0x25c:nptr[0x100]:bytes}}) -> i32")
