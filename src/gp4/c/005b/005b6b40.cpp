#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Control_005b6b40 {
    uint8_t Unknown00[0x2c];
    int32_t Screen2c;
    int32_t Kind30;
};
#pragma pack(pop)

// Makes the control named by the low word of `id` the current one of its screen. When the high word is set and the
// control is of type 3, also selects the list entry (high word - 1).
// FUNCTION: GP4 0x005b6b40
void __stdcall FUN_005b6b40(int32_t id) {
    Control_005b6b40** controls = GP4_ARRAY(Control_005b6b40*, 0x00b3d52c);
    void** screens = GP4_ARRAY(void*, 0x00b35afc);
    if (id & 0xffff0000) {
        const int32_t index = id & 0xffff;
        gp4::thiscall_<0x005c2060, void>(screens[controls[index]->Screen2c], index);
        Control_005b6b40* control = controls[index];
        if (control->Kind30 == 3) {
            gp4::thiscall_<0x005bf820, void>(control, (id >> 16) - 1);
        }
    } else {
        gp4::thiscall_<0x005c2060, void>(screens[controls[id]->Screen2c], id);
    }
}
GP4_IMPL(0x005b6b40, FUN_005b6b40, "stdcall(i32{=0,1,2,3,0x10000,0x10001,0x20002,0x30003,0x40001,0x20000}) -> void; globals=layout=gadgets_00b3d52c")
