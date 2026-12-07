#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005b8c80 {
    uint32_t Value00;
    uint32_t Value04;
    uint32_t Value08;
    uint8_t Unknown0c[0x40];
    uint32_t Table4c[0x1000];
    uint32_t Value404c;
    uint32_t Value4050;
};
#pragma pack(pop)

// Constructor: clears +0, +4, +8, the 0x1000-dword table at +0x4c, +0x404c and +0x4050; returns this.
// FUNCTION: GP4 0x005b8c80
Unknown_005b8c80* __fastcall FUN_005b8c80(Unknown_005b8c80* self, void* /*edx*/) {
    self->Value00 = 0;
    self->Value04 = 0;
    self->Value08 = 0;
    self->Value404c = 0;
    for (int i = 0; i < 0x1000; i++) {
        self->Table4c[i] = 0;
    }
    self->Value4050 = 0;
    return self;
}
GP4_IMPL(0x005b8c80, FUN_005b8c80, "thiscall(ptr[0x4060]:bytes) -> i32")
