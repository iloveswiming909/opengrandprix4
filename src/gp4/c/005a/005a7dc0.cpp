#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005a7dc0;
struct Unknown_005a7dc0_Vtbl {
    void* unknown00[2];
    int(__thiscall* at)(Unknown_005a7dc0* self, uint32_t position, uint32_t value, uint16_t* key);
    void* unknown0c[5];
    int(__thiscall* find)(Unknown_005a7dc0* self, uint32_t key, uint16_t* position);
};
struct Unknown_005a7dc0 {
    const Unknown_005a7dc0_Vtbl* vtbl;
};
#pragma pack(pop)

// Looks a key up and fetches its value. Returns 0 with the position in *result, or an error number.
// FUNCTION: GP4 0x005a7dc0
int __fastcall FUN_005a7dc0(Unknown_005a7dc0* self, void* /*edx*/, uint32_t key, uint32_t value, uint16_t* result)
{
    uint16_t position[2];
    const int error = self->vtbl->find(self, key, position);
    if (error != 0) return error;
    uint16_t found;
    self->vtbl->at(self, position[0], value, &found);
    if (static_cast<uint16_t>(key) != found) return 1;
    *result = position[0];
    return 0;
}
GP4_IMPL(0x005a7dc0, FUN_005a7dc0, "thiscall(ptr[0x10]:{0:u32{=0x005f9a10}}, i32[0..3], u32{=0xa70100}, ptr[4]:bytes) -> i32; model=0x5a7e50+0x5a7c10")
