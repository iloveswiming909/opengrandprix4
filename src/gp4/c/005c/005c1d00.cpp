#include <gp4/gp4.h>

#define DAT_00b47654 GP4_GLOBAL(uint32_t, 0x00b47654)

// Follows the chain of kind-4 nodes (node at +0x1c of the object; +0xfc = index into the table at 0x00b35afc)
// to the first object whose node is not kind 4 (or has none), then runs 0x005d4040 on the control object
// 0x00b3d52c[DAT_00b47654]. When the node is not kind 4, the flag is 0 and the node's +0x28 already equals
// DAT_00b47654 nothing is run. Callers read ecx afterwards.
// FUNCTION: GP4 0x005c1d00
void __cdecl FUN_005c1d00(gp4::Regs* r, int32_t arg0) {
    uint32_t self = r->ecx;
    uint8_t flag = static_cast<uint8_t>(arg0);
    uint32_t node = *(uint32_t*)(self + 0x1c);
    uint32_t index = 0;
    bool run = true;
    if (node != 0) {
        for (;;) {
            if (*(int32_t*)(node + 0x30) != 4) {
                index = DAT_00b47654;
                if (flag == 0) {
                    self = *(uint32_t*)(self + 0x1c);
                    if (*(uint32_t*)(self + 0x28) == index) {
                        run = false;
                    }
                }
                break;
            }
            flag = 0;
            self = GP4_ARRAY(uint32_t, 0x00b35afc)[*(uint32_t*)(node + 0xfc)];
            node = *(uint32_t*)(self + 0x1c);
            if (node == 0) {
                index = DAT_00b47654;
                break;
            }
        }
    } else {
        index = DAT_00b47654;
    }
    if (run) {
        gp4::Regs c = *r;
        c.ecx = GP4_ARRAY(uint32_t, 0x00b3d52c)[index];
        gp4::call_regs(0x005d4040, c);
        self = c.ecx;
    }
    r->ecx = self;
}
GP4_IMPL(0x005c1d00, FUN_005c1d00, "regs(ecx:ptr[0x40]:{0x1c:nptr[0x110]:{0x30:u32{=3,4}, 0xfc:u32[0..3], 0x28:u32[0..3]}}, arg0:i32{=0,1}) -> (ecx); pop=4; gfields={0x00b47654:u32[0..3], 0x00b35afc*4/4:ptr[0x40]:{0x1c:nptr[0x110]:{0x30:u32{=3}, 0xfc:u32[0..3], 0x28:u32[0..3]}}, 0x00b3d52c*4/4:ptr[0x900]:{0x78c:u32{=0xffffffff}}}")
