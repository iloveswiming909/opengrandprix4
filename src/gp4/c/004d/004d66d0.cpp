#include <gp4/gp4.h>

typedef int32_t(__fastcall* QuerySlot_t)(void* obj, void* edx);
typedef int32_t(__fastcall* LoadSlot_t)(void* obj, void* edx, void* buffer, const char* path);

#define DAT_009fb2d4 GP4_ARRAY(uint8_t, 0x009fb2d4)

// Calls 0x005ae990, then, when the virtual query at slot 2 returns zero, loads the menu sound bank
// through slot 1, hands the result to the driver object at +0x238 and loads the menu mix through the
// loader at driver +0x10.
// FUNCTION: GP4 0x004d66d0
void __fastcall FUN_004d66d0(uint8_t* self, void* /*edx*/) {
    gp4::cdecl_<0x005ae990, int32_t>();
    uint8_t* vtbl = *reinterpret_cast<uint8_t**>(self);
    if ((*reinterpret_cast<QuerySlot_t*>(vtbl + 8))(self, nullptr) != 0) {
        return;
    }
    vtbl = *reinterpret_cast<uint8_t**>(self);
    const int32_t bank = (*reinterpret_cast<LoadSlot_t*>(vtbl + 4))(self, nullptr, DAT_009fb2d4, GP4_ARRAY(const char, 0x00660514));
    *reinterpret_cast<int32_t*>(self + 0x24c) = bank;
    uint8_t* driver = *reinterpret_cast<uint8_t**>(self + 0x238);
    *reinterpret_cast<int32_t*>(*reinterpret_cast<uint8_t**>(driver + 8) + 4) = bank;
    driver = *reinterpret_cast<uint8_t**>(self + 0x238);
    if (driver != nullptr) {
        void* loader = *reinterpret_cast<void**>(driver + 0x10);
        uint8_t* loaderVtbl = *reinterpret_cast<uint8_t**>(loader);
        (*reinterpret_cast<LoadSlot_t*>(loaderVtbl + 4))(loader, nullptr, DAT_009fb2d4, GP4_ARRAY(const char, 0x00660500));
    }
}
GP4_IMPL(0x004d66d0, FUN_004d66d0, "thiscall(ptr[0x280]:{0:ptr[0x40]:{4:u32{=0x005d8ff0},8:u32{=0x005b17a0}}, 4:u32{=0,0,1}, 0x238:ptr[0x20]:{8:ptr[0x10]:bytes, 0x10:ptr[0x20]:{0:ptr[0x10]:{4:u32{=0x005bc6e0}}}}}) -> void")
