#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005d9080 { uint8_t Unknown00[0x128]; int32_t Value128; int32_t Value12c; };
#pragma pack(pop)

// NO MATCH v1: thiscall_ returned the adapter's address; 0x005cd6f0 leaves eax (= the value) untouched on
// its short path, so the callee is called with call_regs_stdcall and its eax returned.
// Stores the value (second stack argument) at +0x12c, and also at +0x128 when the flag byte (third argument)
// is nonzero, then runs 0x005cd6f0 on the sub-object at +0xe0 with it. The first stack argument is unused.
// FUNCTION: GP4 0x005d9080
int32_t __fastcall FUN_005d9080(Unknown_005d9080* self, void* /*edx*/, int32_t /*unused*/, int32_t value, int32_t flag) {
    if (static_cast<uint8_t>(flag) != 0) {
        self->Value128 = value;
    }
    self->Value12c = value;
    gp4::Regs c = {};
    c.eax = static_cast<uint32_t>(value);
    c.ecx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0xe0u;
    const uint32_t args[1] = {static_cast<uint32_t>(value)};
    gp4::call_regs_stdcall(0x005cd6f0, c, args);
    return static_cast<int32_t>(c.eax);
}
GP4_IMPL(0x005d9080, FUN_005d9080, "thiscall(ptr[0x740]:{0xf0:i32{=0}}, i32, i32{=0}, i32) -> i32")
