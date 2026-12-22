#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Object_005b7950 { const uint32_t* Vptr00; };
#pragma pack(pop)

typedef void(__fastcall* Method5c)(Object_005b7950* self, void* /*edx*/, void* buffer);

// Clears the 0x2000-byte buffer at +0x694, then, if the object g_apGuiControlById[index] exists, calls its
// thiscall virtual method +0x5c with the buffer. Returns the buffer.
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_apGuiControlById.
// FUNCTION: GP4 0x005b7950
void* __fastcall FUN_005b7950(uint8_t* self, void* /*edx*/, int32_t index) {
    uint32_t* buffer = reinterpret_cast<uint32_t*>(self + 0x694);
    for (int i = 0; i < 0x800; ++i) {
        buffer[i] = 0;
    }
    Object_005b7950* object = GP4_ARRAY(Object_005b7950*, 0x00b3d52c)[index];
    if (object != nullptr) {
        Method5c method = reinterpret_cast<Method5c>(object->Vptr00[0x5c / 4]);
        method(object, nullptr, buffer);
    }
    return buffer;
}
GP4_IMPL(0x005b7950, FUN_005b7950, "thiscall(ptr[0x26b0]:bytes, i32[0..3]) -> i32; gfields={0x00b3d52c*4/4:nptr[0x40]:{0:ptr[0x80]:{0x5c:u32{=0x0046b3c0}}}}")
