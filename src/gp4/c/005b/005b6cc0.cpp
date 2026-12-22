#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005b6cc0_Object { uint8_t Unknown00[0x30]; int32_t State30; uint8_t Unknown34[0x390]; int32_t Count3c4; int32_t* Items3c8; };
#pragma pack(pop)

// FUNCTION: GP4 0x005b6cc0
// When the object with the given index in the table at 0x00b3d52c is in state 0xf and `item` is below
// its item count, calls 0x005b7730 with the item's value and the two arguments, sets the object's flag
// byte at +0x3a5 and returns 1; otherwise returns 0. A regs routine: callers read eax, ecx and edx,
// which carry what the callee and the table lookups leave behind.
void __cdecl Menu_TriggerObjectItem(gp4::Regs* r, int32_t index, int32_t arg1, int32_t item, int32_t arg3) {
    Unknown_005b6cc0_Object* object = GP4_ARRAY(Unknown_005b6cc0_Object*, 0x00b3d52c)[index];
    if (object->State30 != 0xf || item >= object->Count3c4) {
        if (object->State30 == 0xf) {
            r->edx = static_cast<uint32_t>(item);
        }
        r->eax = reinterpret_cast<uint32_t>(object) & ~0xffu;
        return;
    }
    gp4::Regs c = {};
    c.edx = static_cast<uint32_t>(object->Items3c8[item]);
    const uint32_t args[3] = {static_cast<uint32_t>(object->Items3c8[item]), static_cast<uint32_t>(arg1), static_cast<uint32_t>(arg3)};
    gp4::call_regs_stdcall(0x005b7730, c, args);
    Unknown_005b6cc0_Object* again = GP4_ARRAY(Unknown_005b6cc0_Object*, 0x00b3d52c)[index];
    r->eax = (c.eax & ~0xffu) | 1u;
    r->ecx = reinterpret_cast<uint32_t>(again);
    r->edx = c.edx;
    *(reinterpret_cast<uint8_t*>(again) + 0x3a5) = 1;
}
GP4_IMPL(0x005b6cc0, Menu_TriggerObjectItem, "regs(ecx:u32, edx:u32, arg0:i32{=0,1,2}, arg1:i32[-1..8], arg2:i32[-1..3], arg3:i32) -> (eax, ecx, edx); pop=16; gfields={0x00b3d52c*3/4:ptr[0x400]:{0x30:i32{=0xf,0,1}, 0x3c4:i32[0..3], 0x3c8:ptr[0x10]:i32[0..0x38]}}")
