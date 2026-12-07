#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005d7cd0 {
    uint8_t Unknown00[0x120];
    const uint32_t* Vptr120;
    uint8_t Unknown124[0x614];
    uint32_t Value738;
    uint8_t Unknown73c[0x100];
};
#pragma pack(pop)

typedef uint32_t(__fastcall* Slot5c)(void* self, void* /*edx*/, uint32_t* out);

// Stores the dword at +0x738 (when set) at the output pointer and advances it, lets the object at
// +0x120 (virtual +0x5c) continue from there, then runs 0x005ce2f0 on the result.
// FUNCTION: GP4 0x005d7cd0
uint32_t __fastcall FUN_005d7cd0(Unknown_005d7cd0* self, void* /*edx*/, uint32_t* out) {
    uint32_t v = self->Value738;
    if (v != 0) {
        *out = v;
        out++;
    }
    uint32_t r = ((Slot5c)self->Vptr120[0x5c / 4])((void*)&self->Vptr120, nullptr, out);
    return (uint32_t)(uintptr_t)gp4::thiscall_<0x005ce2f0, uint32_t*>(self, (uint32_t*)(uintptr_t)r);
}
// slot +0x5c of the +0x120 object is the accepted `ret 4` stub 0x0046b3c0
GP4_IMPL(0x005d7cd0, FUN_005d7cd0, "thiscall(ptr[0x800]:{0x120:ptr[0x80]:{0x5c:u32{=0x0046b3c0}}, 0x738:u32{=0,0x1234}}, ptr[0x20]:bytes) -> u32")
