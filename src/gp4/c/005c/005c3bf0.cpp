#include <gp4/gp4.h>

#define g_nMenuGpm_FileVersion GP4_GLOBAL(int32_t, 0x00b2ec24)
#define DAT_00b47610 GP4_GLOBAL(int32_t, 0x00b47610)
#define DAT_00b47614 GP4_GLOBAL(uint32_t, 0x00b47614)

#pragma pack(push, 1)
struct Item_005c3bf0 {
    uint8_t Unknown00[0xe8];
    Item_005c3bf0* FieldE8;
    Item_005c3bf0* FieldEc;
};
struct Unknown_005c3bf0 {
    uint8_t Unknown00[0x10];
    Item_005c3bf0* Head10;
    uint8_t Unknown14[8];
    uint32_t Field1c;
    uint32_t Field20;
};
#pragma pack(pop)

// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_nMenuGpm_FileVersion.
// FUNCTION: GP4 0x005c3bf0
uint8_t __fastcall FUN_005c3bf0(Unknown_005c3bf0* self, void* /*edx*/, int32_t handle, int32_t count, int32_t value) {
    self->Field20 = static_cast<uint32_t>(value);
    if (count != 0 && g_nMenuGpm_FileVersion >= 0x40d) {
        gp4::cdecl_<0x005c2890, uint32_t>(reinterpret_cast<uint8_t*>(&self->Field1c), 4, 1, handle);
    }
    int32_t remaining = count;
    while (remaining > 0) {
        Item_005c3bf0* item;
        if (g_nMenuGpm_FileVersion < 0x443) {
            int32_t alloc = gp4::cdecl_<0x00446a40, int32_t>(0xf0);
            if (alloc == 0) {
                item = nullptr;
            } else {
                item = reinterpret_cast<Item_005c3bf0*>(
                    gp4::thiscall_<0x005c2a20, int32_t>(reinterpret_cast<Item_005c3bf0*>(alloc)));
            }
        } else {
            item = reinterpret_cast<Item_005c3bf0*>(DAT_00b47614 + static_cast<uint32_t>(DAT_00b47610) * 0xf0);
            DAT_00b47610 = DAT_00b47610 + 1;
        }
        gp4::cdecl_<0x005ae990, uint32_t>();
        gp4::thiscall_<0x005c3730, void>(item, handle);
        if (self->Head10 != nullptr) {
            self->Head10->FieldEc = item;
        }
        item->FieldE8 = self->Head10;
        self->Head10 = item;
        remaining = remaining - 1;
    }
    gp4::thiscall_<0x005c3cc0, void>(self);
    return count != 0 ? 1 : 0;
}
GP4_IMPL(0x005c3bf0, FUN_005c3bf0, "thiscall(ptr[0x100]:{0x10:nptr[0xf0]:{0xc:f32[-4..4],0x10:f32[-4..4],0xe8:nptr[0xf0]:{0xc:f32[-4..4],0x10:f32[-4..4],0xe8:nptr[0xf0]:{0xc:f32[-4..4],0x10:f32[-4..4]}}}},i32[0..3],i32[0..3],i32) -> u8; gfields={0x00b2ec24:i32{=0,1036,1037,1090,1091},0x00b47610:i32[0..2],0x00b47614:ptr[0x1000]:bytes,0x00b4771b*4/1:u8{=1}}")
