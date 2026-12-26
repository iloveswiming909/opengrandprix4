#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00507960_Obj;
struct Unknown_00507960_Vtbl {
    uint32_t Unknown00[0x7c / 4];
    int (__stdcall* Method7c)(Unknown_00507960_Obj* self, uint32_t* arg, int flag);
};
struct Unknown_00507960_Obj {
    Unknown_00507960_Vtbl* Vtbl00;
};
#pragma pack(pop)

// Clears bit 5 of the DirectPlay state word and, if the session object exists, notifies it
// through vtable slot +0x7c with (self, &state, 0).
// FUNCTION: GP4 0x00507960
void __cdecl DPlay_SetSessionJoinEnabled() {
    uint32_t state = GP4_GLOBAL(uint32_t, 0x00b1b874);
    GP4_GLOBAL(uint32_t, 0x00b1b874) = state & 0xffffffdfu;
    Unknown_00507960_Obj* obj = GP4_GLOBAL(Unknown_00507960_Obj*, 0x00b1bb4c);
    if (obj != nullptr) {
        obj->Vtbl00->Method7c(obj, &GP4_GLOBAL(uint32_t, 0x00b1b870), 0);
    }
}
GP4_IMPL(0x00507960, DPlay_SetSessionJoinEnabled,
         "cdecl() -> void; globals=fuzz:i32; gfields={0x00b1bb4c:nptr[4]:{0:ptr[0x80]:{0x7c:u32{=0x005a8350}}}}")
