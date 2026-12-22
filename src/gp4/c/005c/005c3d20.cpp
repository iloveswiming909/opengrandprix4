#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005c3d20 {
    uint8_t Base00[0x40];      // base subobject, built by FUN_005cd290
    uint8_t Member40[0x5e0];   // member object at +0x40, built by FUN_005bd350
    int32_t Value620;
    int32_t Value624;
    int32_t Value628;
    uint8_t Flags62c;
    uint8_t Flags62d;
    uint8_t Pad62e[2];
    int32_t Value630;
};
#pragma pack(pop)

// Constructor: builds the base at +0 and a member at +0x40, then stores its four
// arguments at +0x620..+0x62d and clears +0x62c and +0x630. Returns this.
// FUNCTION: GP4 0x005c3d20
Unknown_005c3d20* __fastcall GadgetRecord_Construct(Unknown_005c3d20* self, void* /*edx*/,
                                        int32_t a, int32_t b, int32_t c, int32_t d) {
    gp4::thiscall_<0x005cd290, uint32_t>(self);
    gp4::thiscall_<0x005bd350, uint32_t>(self->Member40);
    self->Value620 = a;
    self->Value624 = b;
    self->Flags62d = static_cast<uint8_t>(d);
    self->Value628 = c;
    self->Value630 = 0;
    self->Flags62c = 0;
    return self;
}
GP4_IMPL(0x005c3d20, GadgetRecord_Construct, "thiscall(ptr[0x638]:bytes, i32, i32, i32, i32{=0,1}) -> u32")
