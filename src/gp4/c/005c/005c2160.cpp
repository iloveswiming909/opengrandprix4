#include <gp4/gp4.h>

#define DAT_00b47654 GP4_GLOBAL(uint32_t, 0x00b47654)
#define DAT_00b47650 GP4_GLOBAL(uint32_t, 0x00b47650)
#define g_apGuiControlById GP4_ARRAY(uint8_t*, 0x00b3d52c)

typedef uint8_t (__fastcall* QueryFn)(void*, void*, int);
typedef void (__fastcall* NotifyFn)(void*, void*, int);

// FUNCTION: GP4 0x005c2160
void __fastcall FUN_005c2160(uint8_t* self) {
    if (DAT_00b47654 != 0) {
        gp4::Regs c{};
        c.ecx = (uint32_t)(uintptr_t)self;
        const uint32_t args[1] = {1};
        gp4::call_regs_stdcall(0x005c1d00, c, args);
        return;
    }
    if (DAT_00b47650 != 0) {
        uint8_t* active = g_apGuiControlById[DAT_00b47650];
        if (active != 0) {
            gp4::thiscall_<0x005be1d0, int>(active);
            uint8_t* control = g_apGuiControlById[DAT_00b47650];
            gp4::thiscall_<0x005bb420, int>(GP4_ARRAY(uint8_t, 0x00b36aa0), *(int32_t*)(control + 0x5d4));
        }
        DAT_00b47650 = 0;
        return;
    }
    int32_t id = *(int32_t*)(self + 0x58);
    int32_t item = *(int32_t*)(self + 0x60);
    if (id != 0) {
        uint8_t* control = g_apGuiControlById[id];
        if (*(int32_t*)(control + 0x30) == 3) {
            if (item != -1) {
                gp4::thiscall_<0x005bfe00, int>(control, 0, item);
            }
        } else if (*(int32_t*)(control + 0x4c) != 0xa) {
            if ((*(QueryFn**)control)[0x4c / 4](control, 0, 0) == 0) {
                uint8_t* again = g_apGuiControlById[id];
                (*(NotifyFn**)again)[0x68 / 4](again, 0, 0);
            }
            gp4::thiscall_<0x005b7bf0, int>(GP4_ARRAY(uint8_t, 0x00b2ea18), 2, id, 0, 0, 0);
        }
    }
}
GP4_IMPL(0x005c2160, FUN_005c2160, "thiscall(ptr[0x100]:{0x1c:nptr[0x110]:{0x30:u32{=3,4}, 0xfc:u32[0..3], 0x28:u32[0..3]}, 0x58:i32{=0,1,2}, 0x60:i32{=0xffffffff,0,1}}) -> void; gfields={0x00b47654:u32{=0,0,0,1}, 0x00b47650:u32{=0,0,1,2,3}, 0x00b3d538:u32{=0}, 0x00b36aa4:u32{=0}, 0x00b471c4:ptr[0x100]:{0x10*57/4:ptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=4,4,5}, 0x20:i32[-1..4], 0x28:ptr[0x20]:u32{=0,1,2,3,4,5,6,7}}}, 0x00b35afc*4/4:ptr[0x40]:{0x1c:nptr[0x110]:{0x30:u32{=3}, 0xfc:u32[0..3], 0x28:u32[0..3]}}, 0x00b3d52c:ptr[0x900]:{0x78c:u32{=0xffffffff}}, 0x00b3d530*2/4:ptr[0x900]:{0:ptr[0x70]:{0x4c:u32{=0x005a82b0,0x005a8270}, 0x68:u32{=0x0046b3c0}}, 0x30:i32{=3,0}, 0x4c:i32{=0xa,1}, 0x5d4:i32[0..0x38], 0x78c:u32{=0xffffffff}}}")
