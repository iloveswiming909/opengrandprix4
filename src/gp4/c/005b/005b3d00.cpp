#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005b3d00 {
    uint8_t Unknown00[0x4c];
    int32_t State4c;
    uint8_t Unknown50[0x180];
    void* Object1d0;
};
#pragma pack(pop)

typedef int32_t(__fastcall* Slot44_005b3d00)(const uint32_t* vtable, void* /*edx*/, void* object);

// NO MATCH v1: coverage - state 4 never reached: 0x005a9410 jumps through the object's own vtable
// (+0xe8/+0xec/+0xf0 by state), which the spec now fills with the plain-ret stub 0x005cb680.
// Runs 0x005a9410 on the object; then, when the state at +0x4c is 4, calls virtual slot 0x44 of the object at
// +0x1d0 (ecx = its vtable pointer, the object pushed) and returns 0, or returns 0xbbf when there is none.
// Returns 0 when the state is not 4.
// FUNCTION: GP4 0x005b3d00
int32_t __fastcall FUN_005b3d00(Unknown_005b3d00* self, void* /*edx*/) {
    gp4::thiscall_<0x005a9410, int32_t>(self);
    if (self->State4c == 4) {
        void* object = self->Object1d0;
        if (object == nullptr) {
            return 0xbbf;
        }
        const uint32_t* vtable = *reinterpret_cast<const uint32_t* const*>(object);
        Slot44_005b3d00 fn = reinterpret_cast<Slot44_005b3d00>(vtable[0x44 / 4]);
        fn(vtable, nullptr, object);
    }
    return 0;
}
GP4_IMPL(0x005b3d00, FUN_005b3d00, "thiscall(ptr[0x200]:{0:ptr[0x100]:{0xe8:u32{=0x005cb680}, 0xec:u32{=0x005cb680}, 0xf0:u32{=0x005cb680}}, 0x4c:i32{=0,1,2,4,5}, 0x1d0:nptr[0x20]:{0:ptr[0x100]:{0x44:u32{=0x0046b3c0}}}}) -> i32")
