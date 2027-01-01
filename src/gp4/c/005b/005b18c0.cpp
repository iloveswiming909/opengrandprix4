#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005b18c0 {
    const uint32_t* Vptr00;
    void* Driver04;
    void* Field08;
};
#pragma pack(pop)

// Constructor of the derived class (vtable 0x005f9e7c): runs the base constructor 0x005b4200 with the
// last argument, allocates the audio driver 0x005ac7a0 and the small object 0x005b42f0, and links the
// latter into the driver at +0xc.
// FUNCTION: GP4 0x005b18c0
uint32_t __fastcall FUN_005b18c0(Unknown_005b18c0* self, void* /*edx*/, uint32_t arg0, uint32_t arg1,
                                 uint32_t arg2, uint32_t arg3) {
    gp4::thiscall_<0x005b4200, int32_t>(self, static_cast<int32_t>(arg3));
    self->Vptr00 = GP4_ARRAY(const uint32_t, 0x005f9e7c);
    void* driver = gp4::cdecl_<0x00446a40, void*>(0x290u);
    if (driver != 0) {
        driver = reinterpret_cast<void*>(static_cast<uintptr_t>(
            gp4::thiscall_<0x005ac7a0, int32_t>(driver, arg0, static_cast<int32_t>(arg1),
                                                 static_cast<int32_t>(arg2))));
    }
    self->Driver04 = driver;
    void* helper = gp4::cdecl_<0x00446a40, void*>(0xcu);
    if (helper != 0) {
        helper = reinterpret_cast<void*>(static_cast<uintptr_t>(
            gp4::thiscall_<0x005b42f0, uint32_t>(helper)));
    }
    self->Field08 = helper;
    *reinterpret_cast<void**>(static_cast<uint8_t*>(driver) + 0xcu) = helper;
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}
GP4_IMPL(0x005b18c0, FUN_005b18c0, "thiscall(ptr[0x100]:bytes, u32{=32}, i32{=10}, i32[0..4], u32{=255}) -> i32; allocfail=0xc#2; wall=1800")
