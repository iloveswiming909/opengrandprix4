#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005a9e90 { uint8_t Unknown00[0xc]; void* Sink0c; };
struct Unknown_005a9e90_List { uint8_t Unknown00[4]; uint16_t Count04; };
struct Unknown_005a9e90_Entry { uint8_t Unknown00[0x7d]; uint8_t Flag7d; uint8_t Unknown7e[0x26]; uint32_t Value0a4; };
#pragma pack(pop)

// FUNCTION: GP4 0x005a9e90
int32_t __fastcall FUN_005a9e90(Unknown_005a9e90* self, void* /*edx*/, Unknown_005a9e90_List* list) {
    if (self->Sink0c == nullptr) {
        return 4;
    }
    if (list == nullptr) {
        return 4;
    }
    for (uint32_t i = 0; static_cast<uint16_t>(i) < list->Count04; ++i) {
        Unknown_005a9e90_Entry* entry = gp4::thiscall_<0x005b1b70, Unknown_005a9e90_Entry*>(list, i);
        if (entry != nullptr && entry->Flag7d == 0 && entry->Value0a4 != 0) {
            gp4::thiscall_<0x005ab120, int32_t>(entry, 0);
        }
    }
    return 0;
}
GP4_IMPL(0x005a9e90, FUN_005a9e90, "thiscall(ptr[0x20]:{0xc:nptr[0x10]:bytes}, nptr[0x20]:{4:u16[0..3], 8:ptr[0x20]:{0:u32{=0x005f9a10}, 4:u16[0..3], 6:u16[0..3], 8:ptr[0x10]:{0*4/4:nptr[0xb0]:{0x7d:u8{=0,1}, 0xa4:u32{=0,1}}}, 0xc:ptr[8]:bytes}}) -> i32")
