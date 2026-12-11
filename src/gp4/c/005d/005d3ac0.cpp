#include <gp4/gp4.h>
#include <gp4/types/Class_005fa7d4.h>

// Abstract view of the embedded member at +0x1a8: only virtual slot 14 (+0x38) is called.
struct Member_005d3ac0 {
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot0a() = 0;
    virtual void Slot0b() = 0;
    virtual void Slot0c() = 0;
    virtual void Slot0d() = 0;
    virtual void Slot0e(int32_t first, int32_t second) = 0;
};

// Before forwarding to the state-switch routine 0x005ce930, drives virtual slot 14 of the member at +0x1a8:
// events 4 and 5 (flag byte at +0xe0 clear) pass the global 0x00b47630, event 6 passes the value at +0x814;
// then, when the flag byte is set, the value at +0x814 is passed.
// FUNCTION: GP4 0x005d3ac0
int32_t __fastcall FUN_005d3ac0(Class_005fa7d4* self, void* /*edx*/, int32_t event, int32_t b, int32_t c, int32_t d) {
    Member_005d3ac0* member = reinterpret_cast<Member_005d3ac0*>(&self->member_1a8);
    const int32_t value = GP4_FIELD(int32_t, self, 0x814);
    const uint8_t flag = GP4_FIELD(uint8_t, self, 0xe0);
    if (event == 4 || event == 5) {
        if (flag == 0) {
            member->Slot0e(GP4_GLOBAL(int32_t, 0x00b47630), 0);
        }
    } else if (event == 6) {
        member->Slot0e(value, 0);
    }
    if (GP4_FIELD(uint8_t, self, 0xe0) != 0) {
        member->Slot0e(GP4_FIELD(int32_t, self, 0x814), 0);
    }
    return gp4::thiscall_<0x005ce930, int32_t>(self, event, b, c, d);
}
GP4_IMPL(0x005d3ac0, FUN_005d3ac0, "thiscall(ptr[0x820]:{0xe0:u8{=0,1}, 0x1a8:ptr[0x40]:{0x38:u32{=0x005c8c40,0x005da5c0}}, 0x3c:i32{=0,1}, 0x40:i32{=0,1}, 0x44:i32{=0,1}, 0x4c:i32[0..10], 0xdc:i32{=0}}, i32{=3,4,5,6}, i32, i32{=0,1}, i32{=0,5}) -> i32")
