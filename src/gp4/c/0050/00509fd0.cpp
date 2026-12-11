#include <gp4/gp4.h>

struct Object_00509fd0;
typedef void(__thiscall* Object_00509fd0_Slot)(Object_00509fd0* self, int32_t arg);

#pragma pack(push, 1)
struct Object_00509fd0 { Object_00509fd0_Slot* Vtable00; };
#pragma pack(pop)

// Shutdown: if the audio object at 0x00b1d3dc exists, runs three helpers on it (0x004cb030, 0x004caf10,
// virtual thunk 0x005d27b0), then deletes it through vtable slot 2 (argument 1); then deletes the object
// at 0x00b1d3d8 through its vtable slot 0 (argument 1).
// FUNCTION: GP4 0x00509fd0
void __cdecl FUN_00509fd0() {
    if (GP4_GLOBAL(Object_00509fd0*, 0x00b1d3dc) != nullptr) {
        gp4::thiscall_<0x004cb030, void>(GP4_GLOBAL(Object_00509fd0*, 0x00b1d3dc), 0x00b2dce8);
        gp4::thiscall_<0x004caf10, void>(GP4_GLOBAL(Object_00509fd0*, 0x00b1d3dc));
        gp4::Regs r = {};
        r.ecx = (uint32_t)GP4_GLOBAL(Object_00509fd0*, 0x00b1d3dc);
        gp4::call_regs(0x005d27b0, r);
        Object_00509fd0* obj = GP4_GLOBAL(Object_00509fd0*, 0x00b1d3dc);
        if (obj != nullptr) {
            obj->Vtable00[2](obj, 1);
        }
    }
    Object_00509fd0* other = GP4_GLOBAL(Object_00509fd0*, 0x00b1d3d8);
    if (other != nullptr) {
        other->Vtable00[0](other, 1);
    }
}
GP4_IMPL(0x00509fd0, FUN_00509fd0, "cdecl() -> void; globals=fuzz:i32; gfields={0x00b1d3dc:nptr[0x100]:{0:ptr[0x40]:{0x8:u32{=0x005a82b0}, 0x10:u32{=0x005cb680}, 0x1c:u32{=0x005cb680}, 0x30:u32{=0x005cb680}}}, 0x00b1d3d8:nptr[0x40]:{0:ptr[0x40]:{0:u32{=0x005a82b0}}}}")
